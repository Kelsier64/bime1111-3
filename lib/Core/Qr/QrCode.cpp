#include "Qr/QrCode.h"

#include "QrMatrix.h"

#include <algorithm>
#include <array>
#include <cstdint>
#include <stdexcept>
#include <utility>

namespace {

// ISO/IEC 18004 error correction block characteristics. Rows are L, M, Q, H
// and columns are versions 1-40. Short and long blocks share a parity length.
constexpr int parityCodewords[4][40] = {
    { 7, 10, 15, 20, 26, 18, 20, 24, 30, 18, 20, 24, 26, 30, 22, 24, 28, 30, 28, 28,
     28, 28, 30, 30, 26, 28, 30, 30, 30, 30, 30, 30, 30, 30, 30, 30, 30, 30, 30, 30},
    {10, 16, 26, 18, 24, 16, 18, 22, 22, 26, 30, 22, 22, 24, 24, 28, 28, 26, 26, 26,
     26, 28, 28, 28, 28, 28, 28, 28, 28, 28, 28, 28, 28, 28, 28, 28, 28, 28, 28, 28},
    {13, 22, 18, 26, 18, 24, 18, 22, 20, 24, 28, 26, 24, 20, 30, 24, 28, 28, 26, 30,
     28, 30, 30, 30, 30, 28, 30, 30, 30, 30, 30, 30, 30, 30, 30, 30, 30, 30, 30, 30},
    {17, 28, 22, 16, 22, 28, 26, 26, 24, 28, 24, 28, 22, 24, 24, 30, 28, 28, 26, 28,
     30, 24, 30, 30, 30, 30, 30, 30, 30, 30, 30, 30, 30, 30, 30, 30, 30, 30, 30, 30}
};
constexpr int blockCounts[4][40] = {
    { 1,  1,  1,  1,  1,  2,  2,  2,  2,  4,  4,  4,  4,  4,  6,  6,  6,  6,  7,  8,
      8,  9,  9, 10, 12, 12, 12, 13, 14, 15, 16, 17, 18, 19, 19, 20, 21, 22, 24, 25},
    { 1,  1,  1,  2,  2,  4,  4,  4,  5,  5,  5,  8,  9,  9, 10, 10, 11, 13, 14, 16,
     17, 17, 18, 20, 21, 23, 25, 26, 28, 29, 31, 33, 35, 37, 38, 40, 43, 45, 47, 49},
    { 1,  1,  2,  2,  4,  4,  6,  6,  8,  8,  8, 10, 12, 16, 12, 17, 16, 18, 21, 20,
     23, 23, 25, 27, 29, 34, 34, 35, 38, 40, 43, 45, 48, 51, 53, 56, 59, 62, 65, 68},
    { 1,  1,  2,  4,  4,  4,  5,  6,  8,  8, 11, 11, 16, 16, 18, 16, 19, 21, 25, 25,
     25, 34, 30, 32, 35, 37, 40, 42, 45, 48, 51, 54, 57, 60, 63, 66, 70, 74, 77, 81}
};

int totalCodewords(int version) {
    const int size = 4 * version + 17;
    // Remove finder/separator regions, timing outside those regions, and format
    // information plus the fixed dark module.
    int modules = size * size - 3 * 8 * 8 - 2 * (size - 16) - 31;
    if (version >= 2) {
        const int centers = version / 7 + 2;
        // Three alignments coincide with finders. Internal centers on row/column
        // 6 each cover five modules already counted in the timing patterns.
        modules -= (centers * centers - 3) * 25 - 2 * (centers - 2) * 5;
    }
    if (version >= 7) modules -= 36;
    return modules / 8;
}

std::uint8_t fieldMultiply(std::uint8_t a, std::uint8_t b) {
    int product = 0;
    int term = a;
    for (; b != 0; b >>= 1) {
        if ((b & 1) != 0) product ^= term;
        term <<= 1;
        if ((term & 0x100) != 0) term ^= 0x11D;  // x^8 + x^4 + x^3 + x^2 + 1
    }
    return static_cast<std::uint8_t>(product);
}

std::vector<std::uint8_t> generatorPolynomial(int degree) {
    std::vector<std::uint8_t> coefficients(degree + 1);
    coefficients[0] = 1;  // Monic, highest degree first.
    std::uint8_t root = 1;
    for (int i = 0; i < degree; ++i) {
        // Multiply by (x + root), updating high-degree coefficients last.
        for (int j = i; j >= 0; --j) {
            coefficients[j + 1] ^= fieldMultiply(coefficients[j], root);
        }
        root = fieldMultiply(root, 2);
    }
    return coefficients;
}

std::vector<std::uint8_t> makeDataCodewords(std::string_view text, bool utf8Eci,
                                           int countBits, int capacity) {
    std::vector<std::uint8_t> data;
    int bitCount = 0;
    const auto append = [&](int value, int width) {
        for (int bit = width - 1; bit >= 0; --bit) {
            if (bitCount % 8 == 0) data.push_back(0);
            data.back() |= ((value >> bit) & 1) << (7 - bitCount % 8);
            ++bitCount;
        }
    };
    data.reserve(capacity);
    if (utf8Eci) {
        append(0b0111, 4);  // ECI mode.
        append(26, 8);      // UTF-8 assignment number.
    }
    append(0b0100, 4);      // Byte mode.
    append(static_cast<int>(text.size()), countBits);
    for (unsigned char byte : text) append(byte, 8);
    append(0, std::min(4, capacity * 8 - bitCount));
    append(0, (8 - bitCount % 8) % 8);
    for (std::uint8_t pad = 0xEC; data.size() < static_cast<std::size_t>(capacity);
         pad ^= 0xEC ^ 0x11) {
        data.push_back(pad);
    }
    return data;
}

std::vector<std::uint8_t> interleavedCodewords(const std::vector<std::uint8_t>& data,
                                               int blockCount, int parityLength) {
    struct Block {
        std::vector<std::uint8_t> data;
        std::vector<std::uint8_t> parity;
    };
    const auto generator = generatorPolynomial(parityLength);
    const std::size_t shortLength = data.size() / blockCount;
    const int shortBlocks = blockCount - static_cast<int>(data.size() % blockCount);
    std::vector<Block> blocks;
    auto first = data.begin();
    for (int i = 0; i < blockCount; ++i) {
        const std::size_t length = shortLength + (i >= shortBlocks);
        Block block;
        block.data.assign(first, first + length);
        first += length;

        // Divide the data polynomial times x^parityLength by the generator.
        auto dividend = block.data;
        dividend.resize(length + parityLength);
        for (std::size_t j = 0; j < length; ++j) {
            const std::uint8_t factor = dividend[j];
            for (int k = 1; k <= parityLength; ++k) {
                dividend[j + k] ^= fieldMultiply(generator[k], factor);
            }
        }
        block.parity.assign(dividend.begin() + length, dividend.end());
        blocks.push_back(std::move(block));
    }

    std::vector<std::uint8_t> result;
    result.reserve(data.size() + blockCount * parityLength);
    for (std::size_t i = 0; i < blocks.back().data.size(); ++i) {
        for (const Block& block : blocks) {
            if (i < block.data.size()) result.push_back(block.data[i]);
        }
    }
    for (int i = 0; i < parityLength; ++i) {
        for (const Block& block : blocks) result.push_back(block.parity[i]);
    }
    return result;
}

}  // namespace

QrCode encodeQr(std::string_view text, QrErrorCorrection level) {
    constexpr std::array<int, 4> formatLevels{1, 0, 3, 2};
    const auto row = static_cast<std::size_t>(level);
    const int formatLevel = formatLevels.at(row);
    const bool utf8Eci = std::any_of(text.begin(), text.end(),
                                      [](unsigned char byte) { return byte >= 0x80; });
    for (int version = 1; version <= 40; ++version) {
        const int countBits = version < 10 ? 8 : 16;
        const int headerBits = 4 + countBits + (utf8Eci ? 12 : 0);
        const int blocks = blockCounts[row][version - 1];
        const int parity = parityCodewords[row][version - 1];
        const int capacity = totalCodewords(version) - blocks * parity;
        if (text.size() <= static_cast<std::size_t>((capacity * 8 - headerBits) / 8)) {
            const auto data = makeDataCodewords(text, utf8Eci, countBits, capacity);
            return makeQrMatrix(version, formatLevel, interleavedCodewords(data, blocks, parity));
        }
    }
    throw std::length_error("Text does not fit in a version 40 QR code");
}
