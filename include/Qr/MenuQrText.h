#ifndef FOODPANDA_QR_MENUQRTEXT_H
#define FOODPANDA_QR_MENUQRTEXT_H

#include "Menu/Menu.h"

#include <string>

/// @brief Builds a compact plain-text menu for a phone to show after scanning.
std::string menuQrText(const std::string& restaurantName, const Menu& menu);

#endif
