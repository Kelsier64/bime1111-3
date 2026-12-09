#ifndef FOODPANDA_QR_QRMATRIX_H
#define FOODPANDA_QR_QRMATRIX_H

#include "Qr/QrCode.h"

#include <cstdint>

QrCode makeQrMatrix(int version, int formatLevel, const std::vector<std::uint8_t>& codewords);

#endif
