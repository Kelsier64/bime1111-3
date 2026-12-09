/**
 * @file QrCode.h
 * @brief QR code encoder interface (new in the final project; not built yet).
 *
 * The phone menu works without a network: the menu text itself is stored in the
 * QR code, and a phone camera shows the text when it scans the code.
 *
 * TODO(qr owners): implement encodeQr() in lib/Core/Qr/QrCode.cpp from the QR
 * code standard (ISO/IEC 18004): byte mode, Reed-Solomon error correction,
 * mask selection, versions 1 to 20 at least. Test it against known codes.
 */
#ifndef FOODPANDA_QR_QRCODE_H
#define FOODPANDA_QR_QRCODE_H

#include <cstddef>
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
 * @brief Encodes UTF-8 text in the smallest QR code version that holds it.
 * @throws std::length_error if the text is too long for any supported version.
 * @throws std::logic_error until the encoder is written.
 */
QrCode encodeQr(std::string_view text, QrErrorCorrection level = QrErrorCorrection::Low);

#endif
