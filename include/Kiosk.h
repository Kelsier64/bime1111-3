/**
 * @file Kiosk.h
 * @brief Kiosk: reads commands and changes the App (new in the final project).
 *
 * HW5 kept the command loop in tools/cli/main.cpp. The final project moves it
 * here so the tests can drive a whole session through a std::istringstream.
 * Input is one line per command (the rules allow no raw keyboard mode).
 */
#ifndef FOODPANDA_KIOSK_H
#define FOODPANDA_KIOSK_H

#include "DeliveryApp.h"
#include "Menu/Menu.h"

#include <functional>
#include <istream>
#include <ostream>
#include <string>

/**
 * @brief The command loop of the kiosk.
 *
 * Restaurant page: the HW5 commands (`n`, `p`, `fee N`, `rating N`, `sort id|fee|rating`,
 * `clear`, `update ID FEE RATING`, `q`) and `open ID`.
 * Menu page: an order line (see Order/OrderCode.h), `u`, `pay`, `qr`, `b`, `q`.
 */
class Kiosk {
public:
    /// Gives the menu of a restaurant ID; may throw std::runtime_error.
    using MenuLoader = std::function<Menu(int restaurantId)>;

    /**
     * @param app        The App to change; it must outlive the kiosk.
     * @param loadMenu   Called by `open ID`.
     */
    Kiosk(DeliveryApp& app, MenuLoader loadMenu);

    /**
     * @brief Runs one command line and sets the message for the next screen.
     * @return false if the command was `q`.
     */
    bool handle(const std::string& line);
    /// @return The message of the last command.
    const std::string& message() const { return message_; }

    /**
     * @brief Draws the screen, reads a line, handles it, and repeats until `q`
     *        or the end of @p in.
     * @param clearScreen true to clear the terminal before each screen (ANSI escape).
     */
    void run(std::istream& in, std::ostream& out, bool clearScreen = true);

private:
    bool handleRestaurantCommand(const std::string& line);
    bool handleMenuCommand(const std::string& line);
    void addOrderLine(const std::string& line);

    DeliveryApp& app_;
    MenuLoader loadMenu_;
    std::string message_ = "Welcome! Ratings use 0..50 (45 means 4.5). Type open ID to order.";
};

#endif
