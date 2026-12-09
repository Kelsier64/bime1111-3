/**
 * @file OrderCode.h
 * @brief The order-code language typed at the kiosk (new in the final project).
 *
 * One line can order several dishes:
 * @verbatim
   A1x2 B1 #no cilantro C2*3
   @endverbatim
 * - An item is a menu code (letters then digits), optionally followed by `x`, `X`
 *   or `*` and a quantity 1..99: `A1`, `a1x2`, `B12*3`. Without a quantity it is 1.
 * - `#` starts a note for the item before it. The note runs until the next item
 *   code, so it may contain spaces: `#no cilantro`.
 * - Spaces and commas separate items: `A1,B1` is the same as `A1 B1`.
 * Codes are matched ignoring case.
 */
#ifndef FOODPANDA_ORDER_ORDERCODE_H
#define FOODPANDA_ORDER_ORDERCODE_H

#include "Menu/Menu.h"

#include <optional>
#include <string>
#include <string_view>
#include <vector>

/// @brief One item asked for on an order line; not yet checked against a menu.
struct OrderRequest {
    std::string code;   ///< In upper case.
    int quantity = 1;   ///< 1..99.
    std::string note;   ///< Empty if none.
};

/// @brief A part of the line that could not be read.
struct OrderParseError {
    std::string token;    ///< The text that caused the error.
    std::string message;  ///< For the customer, in English.
};

/// @brief Everything read from one order line.
struct OrderParseResult {
    std::vector<OrderRequest> requests;  ///< In the order typed.
    std::vector<OrderParseError> errors; ///< In the order found.
};

/**
 * @brief Reads one order line. Never throws: problems are returned as errors,
 *        and the readable items are still returned.
 */
OrderParseResult parseOrderCode(std::string_view line);

/**
 * @brief Suggests the menu code the customer probably meant (for "Did you mean A2?").
 *
 * TODO(order owner): fuzzy matching, for example one typo in the letters or
 * digits, or a code that is sold out. Until then it never suggests anything.
 * @return A code on @p menu, or std::nullopt.
 */
std::optional<std::string> suggestItemCode(const Menu& menu, std::string_view unknownCode);

#endif
