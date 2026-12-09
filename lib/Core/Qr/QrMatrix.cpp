#include "QrMatrix.h"

#include <algorithm>
#include <array>
#include <cstdlib>
#include <limits>

namespace {

bool bitAt(int value, int bit) {
    return ((value >> bit) & 1) != 0;
}

bool inMask(int mask, int x, int y) {
    switch (mask) {
        case 0: return (x + y) % 2 == 0;
        case 1: return y % 2 == 0;
        case 2: return x % 3 == 0;
        case 3: return (x + y) % 3 == 0;
        case 4: return (y / 2 + x / 3) % 2 == 0;
        case 5: return (x * y) % 2 + (x * y) % 3 == 0;
        case 6: return ((x * y) % 2 + (x * y) % 3) % 2 == 0;
        default: return ((x + y) % 2 + (x * y) % 3) % 2 == 0;
    }
}

class Matrix {
public:
    Matrix(int version, int formatLevel);
    void drawData(const std::vector<std::uint8_t>& codewords);
    QrCode bestMask();

private:
    int index(int x, int y) const { return y * code.size + x; }
    void setFunction(int x, int y, bool dark);
    void drawFinder(int centerX, int centerY);
    void drawAlignments(int version);
    void drawFormat(int mask);
    void drawVersion(int version);
    void maskData(int mask);
    int penalty() const;
    int linePenalty(int line, bool row) const;

    QrCode code;
    std::vector<bool> function;
    int formatLevel;
};

Matrix::Matrix(int version, int formatLevel)
    : code{4 * version + 17, {}}, formatLevel(formatLevel) {
    const int size = code.size;
    code.modules.resize(size * size);
    function.resize(code.modules.size());
    for (int i = 0; i < size; ++i) {
        setFunction(i, 6, i % 2 == 0);
        setFunction(6, i, i % 2 == 0);
    }
    drawFinder(3, 3);
    drawFinder(size - 4, 3);
    drawFinder(3, size - 4);
    if (version >= 2) drawAlignments(version);
    drawFormat(0);  // Reserve the format modules before data placement.
    if (version >= 7) drawVersion(version);
}

void Matrix::setFunction(int x, int y, bool dark) {
    code.modules[index(x, y)] = dark;
    function[index(x, y)] = true;
}

void Matrix::drawFinder(int centerX, int centerY) {
    for (int y = std::max(0, centerY - 4); y <= std::min(code.size - 1, centerY + 4); ++y) {
        for (int x = std::max(0, centerX - 4); x <= std::min(code.size - 1, centerX + 4); ++x) {
            const int distance = std::max(std::abs(x - centerX), std::abs(y - centerY));
            setFunction(x, y, distance != 2 && distance != 4);
        }
    }
}

void Matrix::drawAlignments(int version) {
    const int count = version / 7 + 2;
    const int last = code.size - 7;
    // Center 6 is fixed. Work back from the last center in even steps, with
    // the spacing for version 32 specified separately in the alignment table.
    const int gaps = count - 1;
    const int step = version == 32 ? 26 : 2 * ((last - 6 + 2 * gaps - 1) / (2 * gaps));
    std::vector<int> centers(count, 6);
    for (int i = 1; i < count; ++i) centers[i] = last - (count - 1 - i) * step;
    for (int y : centers) {
        for (int x : centers) {
            if ((x == 6 && (y == 6 || y == last)) || (x == last && y == 6)) continue;
            for (int dy = -2; dy <= 2; ++dy) {
                for (int dx = -2; dx <= 2; ++dx) {
                    setFunction(x + dx, y + dy, std::max(std::abs(dx), std::abs(dy)) != 1);
                }
            }
        }
    }
}

void Matrix::drawFormat(int mask) {
    const int data = (formatLevel << 3) | mask;
    int remainder = data << 10;
    for (int bit = 14; bit >= 10; --bit) {
        if (bitAt(remainder, bit)) remainder ^= 0x537 << (bit - 10);
    }
    const int bits = ((data << 10) | remainder) ^ 0x5412;

    for (int i = 0; i < 6; ++i) setFunction(8, i, bitAt(bits, i));
    setFunction(8, 7, bitAt(bits, 6));
    setFunction(8, 8, bitAt(bits, 7));
    setFunction(7, 8, bitAt(bits, 8));
    for (int i = 9; i < 15; ++i) setFunction(14 - i, 8, bitAt(bits, i));

    for (int i = 0; i < 8; ++i) setFunction(code.size - 1 - i, 8, bitAt(bits, i));
    for (int i = 8; i < 15; ++i) setFunction(8, code.size - 15 + i, bitAt(bits, i));
    setFunction(8, code.size - 8, true);
}

void Matrix::drawVersion(int version) {
    int remainder = version << 12;
    for (int bit = 17; bit >= 12; --bit) {
        if (bitAt(remainder, bit)) remainder ^= 0x1F25 << (bit - 12);
    }
    const int bits = (version << 12) | remainder;
    for (int i = 0; i < 18; ++i) {
        const int x = code.size - 11 + i % 3;
        const int y = i / 3;
        setFunction(x, y, bitAt(bits, i));
        setFunction(y, x, bitAt(bits, i));
    }
}

void Matrix::drawData(const std::vector<std::uint8_t>& codewords) {
    std::size_t bit = 0;
    bool upward = true;
    for (int right = code.size - 1; right > 0; right -= 2) {
        if (right == 6) --right;
        for (int row = 0; row < code.size; ++row) {
            const int y = upward ? code.size - 1 - row : row;
            for (int x = right; x >= right - 1; --x) {
                const int cell = index(x, y);
                if (!function[cell] && bit < codewords.size() * 8) {
                    code.modules[cell] = bitAt(codewords[bit / 8], 7 - static_cast<int>(bit % 8));
                    ++bit;
                }
            }
        }
        upward = !upward;
    }
    // Unfilled data cells are the zero-valued remainder modules.
}

void Matrix::maskData(int mask) {
    for (int y = 0; y < code.size; ++y) {
        for (int x = 0; x < code.size; ++x) {
            const int cell = index(x, y);
            if (!function[cell] && inMask(mask, x, y)) code.modules[cell].flip();
        }
    }
}

int Matrix::linePenalty(int line, bool row) const {
    // Even indices are light runs, odd indices are dark runs. Leave room for
    // the light border at each end, including lines that start and end dark.
    std::array<int, 4 * 40 + 17 + 2> runs{};
    int lastRun = 0;
    for (int i = 0; i < code.size; ++i) {
        const bool dark = row ? code.dark(i, line) : code.dark(line, i);
        if (dark != (lastRun % 2 != 0)) ++lastRun;
        ++runs[lastRun];
    }
    if (lastRun % 2 != 0) ++lastRun;

    int score = 0;
    for (int i = 0; i <= lastRun; ++i) {
        if (runs[i] >= 5) score += 3 + runs[i] - 5;
    }

    // For finder-like patterns the quiet zone extends the light runs at the
    // edges. Test 1:1:3:1:1 ratios at any scale and both light flanks.
    runs[0] += code.size;
    runs[lastRun] += code.size;
    for (int i = 1; i + 5 <= lastRun; i += 2) {
        const int unit = runs[i];
        if (runs[i + 1] == unit && runs[i + 2] == 3 * unit
            && runs[i + 3] == unit && runs[i + 4] == unit) {
            if (runs[i - 1] >= 4 * unit && runs[i + 5] >= unit) score += 40;
            if (runs[i + 5] >= 4 * unit && runs[i - 1] >= unit) score += 40;
        }
    }
    return score;
}

int Matrix::penalty() const {
    const int size = code.size;
    int score = 0;
    int darkCount = 0;
    for (int y = 0; y < size; ++y) {
        score += linePenalty(y, true) + linePenalty(y, false);
        for (int x = 0; x < size; ++x) {
            const bool dark = code.dark(x, y);
            darkCount += dark;
            if (x > 0 && y > 0 && dark == code.dark(x - 1, y)
                && dark == code.dark(x, y - 1) && dark == code.dark(x - 1, y - 1)) {
                score += 3;
            }
        }
    }
    const int area = size * size;
    return score + 10 * (std::abs(20 * darkCount - 10 * area) / area);
}

QrCode Matrix::bestMask() {
    QrCode best;
    int lowest = std::numeric_limits<int>::max();
    for (int mask = 0; mask < 8; ++mask) {
        drawFormat(mask);
        maskData(mask);
        const int score = penalty();
        if (score < lowest) {
            best = code;
            lowest = score;
        }
        maskData(mask);
    }
    return best;
}

}  // namespace

QrCode makeQrMatrix(int version, int formatLevel, const std::vector<std::uint8_t>& codewords) {
    Matrix matrix(version, formatLevel);
    matrix.drawData(codewords);
    return matrix.bestMask();
}
