#include "Qr/QrCode.h"

#include <algorithm>
#include <array>
#include <cstdint>
#include <utility>

std::vector<std::string> renderQr(const QrCode& code, bool color, int quietZone) {
    constexpr std::array<std::string_view, 4> blocks = {
        " ", "\xE2\x96\x84", "\xE2\x96\x80", "\xE2\x96\x88"
    };
    const std::int64_t border = std::max(quietZone, 0);
    const std::int64_t end = code.size + border;
    const auto foreground = [&](std::int64_t x, std::int64_t y) {
        const bool dark = x >= 0 && y >= 0 && x < code.size && y < code.size
            && code.dark(static_cast<int>(x), static_cast<int>(y));
        return color ? dark : !dark;
    };

    std::vector<std::string> lines;
    for (std::int64_t y = -border; y < end; y += 2) {
        std::string line = color ? "\x1B[30;107m" : "";
        for (std::int64_t x = -border; x < end; ++x) {
            const int index = 2 * foreground(x, y) + foreground(x, y + 1);
            line += blocks[index];
        }
        if (color) line += "\x1B[0m";
        lines.push_back(std::move(line));
    }
    return lines;
}
