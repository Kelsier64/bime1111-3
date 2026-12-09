/**
 * @file QrCode.h
 * @brief Offline QR code encoder and terminal renderer.
 *
 * The phone menu works without a network: the menu text itself is stored in the
 * QR code, and a phone camera shows the text when it scans the code.
 */
#ifndef FOODPANDA_QR_QRCODE_H
#define FOODPANDA_QR_QRCODE_H

#include <cstddef>
#include <string>
#include <string_view>
#include <vector>

/// @brief How much of the code may be damaged and still scan.
enum class QrErrorCorrection {
    Low,       ///< About 7%; holds the most data.
    Medium,    ///< About 15%.
    Quartile,  ///< About 25%.
    High       ///< About 30%.
};

/// @brief A square grid of dark and light modules.
struct QrCode {
    int size = 0;               ///< Modules per side: 21 for version 1, +4 per version.
    std::vector<bool> modules;  ///< size * size entries, row by row; true is dark.
    /// @return true if the module at column @p x, row @p y is dark.
    bool dark(int x, int y) const { return modules[static_cast<std::size_t>(y * size + x)]; }
};

/**
 * @brief Encodes UTF-8 text in byte mode using the smallest fitting version (1-40).
 * @throws std::length_error if the text is too long for version 40.
 */
QrCode encodeQr(std::string_view text, QrErrorCorrection level = QrErrorCorrection::Low);

/**
 * @brief Renders two module rows per terminal line, surrounded by light modules.
 * With color, each line uses black foreground on bright white. Otherwise,
 * blocks represent light modules on a dark terminal. Negative quiet zones are zero.
 */
std::vector<std::string> renderQr(const QrCode& code, bool color, int quietZone = 4);

#endif
