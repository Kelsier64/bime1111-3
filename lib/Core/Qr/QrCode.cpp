#include "Qr/QrCode.h"

#include <stdexcept>

QrCode encodeQr(std::string_view text, QrErrorCorrection level) {
    // TODO(qr owners): see Qr/QrCode.h.
    (void)text;
    (void)level;
    throw std::logic_error("QR encoder is not built yet");
}
