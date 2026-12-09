#include "Menu/GetMenuData.h"
#include "Qr/MenuQrText.h"
#include "Qr/QrCode.h"
#include "Util/TextWidth.h"

#include <gtest/gtest.h>

#include <array>
#include <cstdint>
#include <stdexcept>
#include <string>
#include <vector>

namespace {

constexpr std::array<QrErrorCorrection, 4> levels{
    QrErrorCorrection::Low, QrErrorCorrection::Medium,
    QrErrorCorrection::Quartile, QrErrorCorrection::High
};

// ISO/IEC 18004 byte-mode capacities, ordered by version and level (L/M/Q/H).
constexpr int capacities[40][4] = {
    {  17,   14,   11,    7}, {  32,   26,   20,   14}, {  53,   42,   32,   24},
    {  78,   62,   46,   34}, { 106,   84,   60,   44}, { 134,  106,   74,   58},
    { 154,  122,   86,   64}, { 192,  152,  108,   84}, { 230,  180,  130,   98},
    { 271,  213,  151,  119}, { 321,  251,  177,  137}, { 367,  287,  203,  155},
    { 425,  331,  241,  177}, { 458,  362,  258,  194}, { 520,  412,  292,  220},
    { 586,  450,  322,  250}, { 644,  504,  364,  280}, { 718,  560,  394,  310},
    { 792,  624,  442,  338}, { 858,  666,  482,  382}, { 929,  711,  509,  403},
    {1003,  779,  565,  439}, {1091,  857,  611,  461}, {1171,  911,  661,  511},
    {1273,  997,  715,  535}, {1367, 1059,  751,  593}, {1465, 1125,  805,  625},
    {1528, 1190,  868,  658}, {1628, 1264,  908,  698}, {1732, 1370,  982,  742},
    {1840, 1452, 1030,  790}, {1952, 1538, 1112,  842}, {2068, 1628, 1168,  898},
    {2188, 1722, 1228,  958}, {2303, 1809, 1283,  983}, {2431, 1911, 1351, 1051},
    {2563, 1989, 1423, 1093}, {2699, 2099, 1499, 1139}, {2809, 2213, 1579, 1219},
    {2953, 2331, 1663, 1273}
};

constexpr int formatWords[4][8] = {
    {0x77C4, 0x72F3, 0x7DAA, 0x789D, 0x662F, 0x6318, 0x6C41, 0x6976},
    {0x5412, 0x5125, 0x5E7C, 0x5B4B, 0x45F9, 0x40CE, 0x4F97, 0x4AA0},
    {0x355F, 0x3068, 0x3F31, 0x3A06, 0x24B4, 0x2183, 0x2EDA, 0x2BED},
    {0x1689, 0x13BE, 0x1CE7, 0x19D0, 0x0762, 0x0255, 0x0D0C, 0x083B}
};

constexpr int versionWords[] = {
    0x07C94, 0x085BC, 0x09A99, 0x0A4D3, 0x0BBF6, 0x0C762, 0x0D847,
    0x0E60D, 0x0F928, 0x10B78, 0x1145D, 0x12A17, 0x13532, 0x149A6,
    0x15683, 0x168C9, 0x177EC, 0x18EC4, 0x191E1, 0x1AFAB, 0x1B08E,
    0x1CC1A, 0x1D33F, 0x1ED75, 0x1F250, 0x209D5, 0x216F0, 0x228BA,
    0x2379F, 0x24B0B, 0x2542E, 0x26A64, 0x27541, 0x28C69
};

int topLeftFormat(const QrCode& code) {
    int word = 0;
    for (int x = 0; x <= 8; ++x) {
        if (x != 6) word = (word << 1) | code.dark(x, 8);
    }
    for (int y = 7; y >= 0; --y) {
        if (y != 6) word = (word << 1) | code.dark(8, y);
    }
    return word;
}

int oppositeFormat(const QrCode& code) {
    int word = 0;
    for (int y = code.size - 1; y >= code.size - 7; --y) {
        word = (word << 1) | code.dark(8, y);
    }
    for (int x = code.size - 8; x < code.size; ++x) {
        word = (word << 1) | code.dark(x, 8);
    }
    return word;
}

std::vector<int> versionOneCodewords(const QrCode& code) {
    const int mask = ((topLeftFormat(code) ^ 0x5412) >> 10) & 7;
    std::vector<int> words;
    int word = 0;
    int wordBits = 0;
    int y = 20;
    int direction = -1;
    for (int right = 20; right > 0; right -= 2) {
        if (right == 6) --right;
        for (; y >= 0 && y <= 20; y += direction) {
            for (int x : {right, right - 1}) {
                if (x == 6 || y == 6 || (y <= 8 && (x <= 8 || x >= 13))
                    || (y >= 13 && x <= 8)) continue;
                const int xy = x * y;
                const bool flips[] = {
                    (x + y) % 2 == 0, y % 2 == 0, x % 3 == 0, (x + y) % 3 == 0,
                    (x / 3 + y / 2) % 2 == 0, xy % 6 == 0,
                    (xy + xy % 3) % 2 == 0, (x + y + xy % 3) % 2 == 0
                };
                word = (word << 1) | (code.dark(x, y) != flips[mask]);
                if (++wordBits == 8) {
                    words.push_back(word);
                    word = wordBits = 0;
                }
            }
        }
        y -= direction;
        direction = -direction;
    }
    return words;
}

TEST(QrTest, ByteModeAndReedSolomonMatchReferenceCodewords) {
    // The seven parity bytes were calculated from the standard's degree-7
    // generator [1,127,122,154,164,11,68,117] using GF exponent/log arithmetic.
    const std::vector<int> expected{
        0x40, 0xB4, 0x84, 0x54, 0xC4, 0xC4, 0xF2, 0x05, 0x74, 0xF5,
        0x24, 0xC4, 0x40, 0xEC, 0x11, 0xEC, 0x11, 0xEC, 0x11,
        0xC8, 0x46, 0x26, 0x41, 0xE8, 0xF8, 0xF6
    };
    const QrCode code = encodeQr("HELLO WORLD");
    ASSERT_EQ(code.size, 21);
    EXPECT_EQ(versionOneCodewords(code), expected);
}

TEST(QrTest, Utf8HasEciAndUsesAByteCount) {
    const std::string chinese = "\xE4\xB8\xAD";
    const QrCode code = encodeQr(chinese);
    ASSERT_EQ(code.size, 21);
    const auto words = versionOneCodewords(code);
    ASSERT_GE(words.size(), 7u);
    const std::vector<int> headerAndText{0x71, 0xA4, 0x03, 0xE4, 0xB8, 0xAD, 0x00};
    EXPECT_EQ(std::vector<int>(words.begin(), words.begin() + 7), headerAndText);
    EXPECT_EQ(encodeQr(chinese + std::string(13, 'a')).size, 21);
    EXPECT_EQ(encodeQr(chinese + std::string(14, 'a')).size, 25);
    EXPECT_EQ(encodeQr("").size, 21);
}

TEST(QrTest, FormatWordsMatchTheTableForEveryLevelAndMask) {
    for (std::size_t level = 0; level < levels.size(); ++level) {
        SCOPED_TRACE(level);
        unsigned seen = 0;
        std::uint32_t state = 0x12345678;
        for (int sample = 0; sample < 512 && seen != 0xFF; ++sample) {
            std::string bytes(1 + sample % 38, 'a');
            for (char& byte : bytes) {
                state = state * 1664525u + 1013904223u;
                byte = static_cast<char>(' ' + (state >> 16) % 95);
            }
            const QrCode code = encodeQr(bytes, levels[level]);
            const int word = topLeftFormat(code);
            const int mask = ((word ^ 0x5412) >> 10) & 7;
            EXPECT_EQ(word, formatWords[level][mask]);
            EXPECT_EQ(oppositeFormat(code), formatWords[level][mask]);
            seen |= 1u << mask;
        }
        EXPECT_EQ(seen, 0xFFu);
    }
}

TEST(QrTest, CapacityBoundariesAndBothVersionWordsMatchTheTables) {
    for (std::size_t level = 0; level < levels.size(); ++level) {
        SCOPED_TRACE(level);
        for (int version = 1; version <= 40; ++version) {
            SCOPED_TRACE(version);
            const int max = capacities[version - 1][level];
            const int min = version == 1 ? 0 : capacities[version - 2][level] + 1;
            EXPECT_EQ(encodeQr(std::string(min, 'x'), levels[level]).size, 17 + 4 * version);
            const QrCode code = encodeQr(std::string(max, 'x'), levels[level]);
            ASSERT_EQ(code.size, 17 + 4 * version);
            if (version < 7 || level != 0) continue;
            int upper = 0;
            int lower = 0;
            for (int row = 5; row >= 0; --row) {
                for (int col = code.size - 9; col >= code.size - 11; --col) {
                    upper = (upper << 1) | code.dark(col, row);
                    lower = (lower << 1) | code.dark(row, col);
                }
            }
            EXPECT_EQ(upper, versionWords[version - 7]);
            EXPECT_EQ(lower, versionWords[version - 7]);
        }
        EXPECT_THROW(encodeQr(std::string(capacities[39][level] + 1, 'x'), levels[level]),
                     std::length_error);
    }
}

TEST(QrTest, DrawsFinderSeparatorsTimingAlignmentAndDarkModule) {
    const QrCode code = encodeQr(std::string(135, 'a'));
    ASSERT_EQ(code.size, 45);
    const std::array<std::string_view, 7> finder{
        "1111111", "1000001", "1011101", "1011101", "1011101", "1000001", "1111111"
    };
    for (int i = 0; i < 7; ++i) {
        for (int j = 0; j < 7; ++j) {
            const bool dark = finder[i][j] == '1';
            EXPECT_EQ(code.dark(j, i), dark);
            EXPECT_EQ(code.dark(code.size - 7 + j, i), dark);
            EXPECT_EQ(code.dark(j, code.size - 7 + i), dark);
        }
    }
    for (int i = 0; i < 8; ++i) {
        EXPECT_FALSE(code.dark(i, 7));
        EXPECT_FALSE(code.dark(7, i));
        EXPECT_FALSE(code.dark(code.size - i - 1, 7));
        EXPECT_FALSE(code.dark(code.size - 8, i));
        EXPECT_FALSE(code.dark(i, code.size - 8));
        EXPECT_FALSE(code.dark(7, code.size - i - 1));
    }
    for (int i = 8; i < code.size - 8; ++i) {
        EXPECT_EQ(code.dark(i, 6), i % 2 == 0);
        EXPECT_EQ(code.dark(6, i), i % 2 == 0);
    }
    EXPECT_TRUE(code.dark(8, code.size - 8));
    const std::array<std::string_view, 5> alignment{"11111", "10001", "10101", "10001", "11111"};
    for (int y = 0; y < 5; ++y) {
        for (int x = 0; x < 5; ++x) {
            EXPECT_EQ(code.dark(x + 20, y + 20), alignment[y][x] == '1');
        }
    }
}

TEST(QrTest, RendererUsesHalfBlocksInBothPolarities) {
    const QrCode code{3, {true, false, true, false, true, true, false, false, false}};
    const std::vector<std::string> monochrome{
        "\xE2\x96\x84" "\xE2\x96\x80" " ", "\xE2\x96\x88\xE2\x96\x88\xE2\x96\x88"
    };
    const std::vector<std::string> ansi{
        "\x1B[30;107m\xE2\x96\x80\xE2\x96\x84\xE2\x96\x88\x1B[0m",
        "\x1B[30;107m   \x1B[0m"
    };
    EXPECT_EQ(renderQr(code, false, 0), monochrome);
    EXPECT_EQ(renderQr(code, true, 0), ansi);

    const auto lines = renderQr(code, false);
    ASSERT_EQ(lines.size(), 6u);
    for (const std::string& line : lines) {
        EXPECT_EQ(line.find('\x1B'), std::string::npos);
        EXPECT_EQ(text::displayWidth(line), 11);
    }
    std::string lightRow;
    for (int i = 0; i < 11; ++i) lightRow += "\xE2\x96\x88";
    EXPECT_EQ(lines.front(), lightRow);
    EXPECT_EQ(lines.back(), lightRow);
}

TEST(QrTest, MenuTextGroupsDishesAndMarksSoldOutItems) {
    const Menu menu({
        {"a1", "Rice", "Egg rice", 30, false, {"veg"}},
        {"b1", "Soup", "Miso soup", 25, true, {}},
        {"a2", "Rice", "Pork rice", 35, false, {}}
    });
    EXPECT_EQ(menuQrText("Cafe", menu),
              "Cafe\nRice\nA1 Egg rice $30\nA2 Pork rice $35\nSoup\nB1 Miso soup $25 (sold out)\n"
              "Order at the kiosk: type codes like A1x2 B1");
}

TEST(QrTest, Restaurant107MenuFitsTheTerminal) {
    const Menu menu = getMenuDataOrEmpty(menuPathFor(107));
    ASSERT_EQ(menu.items().size(), 7u);
    const std::string name = "Rice Kitchen \xE9\xA3\xAF\xE9\xBA\xB5\xE9\xA4\xA8";
    const QrCode code = encodeQr(menuQrText(name, menu), QrErrorCorrection::Low);
    EXPECT_LE(code.size, 65);
    for (const std::string& line : renderQr(code, false)) {
        EXPECT_EQ(text::displayWidth(line), code.size + 8);
    }
}

}  // namespace
