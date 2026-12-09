/**
 * @file MenuList.h
 * @brief Components of the menu page (new in the final project).
 *
 * Like StatusBar and RestaurantList, they keep a reference to the data
 * (an OrderSession) and read it every time they are drawn, so the menu page is
 * built once and always shows the open restaurant and the current cart.
 * Widths follow kInnerWidth, and text is padded by terminal columns
 * (Util/TextWidth.h), so Chinese names stay aligned.
 */
#ifndef FOODPANDA_PANEL_MENU_MENULIST_H
#define FOODPANDA_PANEL_MENU_MENULIST_H

#include "Order/OrderSession.h"
#include "Panel/Panel.h"

#include <string>

/**
 * @brief The menu page title: the open restaurant's name, drawn like Title.
 */
class MenuTitle : public Renderable {
public:
    /// @param session The session whose restaurant name is shown.
    explicit MenuTitle(const OrderSession& session);
    /// @param out The stream to write the three title lines to.
    void render(std::ostream& out) const override;
private:
    const OrderSession& session_;
};

/**
 * @brief The menu table: dishes grouped by category, with codes and prices.
 *
 * @verbatim
   | Code | Item                                     |    Price |
   |------------------------------------------------------------|
   | [Rice]                                                     |
   | A1   | Braised pork rice                        |      $35 |
   | A3   | Pork chop rice                           | sold out |
   |------------------------------------------------------------|
   @endverbatim
 */
class MenuList : public Renderable {
public:
    /// @param session The session whose menu is shown.
    explicit MenuList(const OrderSession& session);
    /// @param out The stream to write the table to.
    void render(std::ostream& out) const override;
private:
    const OrderSession& session_;
};

/**
 * @brief The cart: one row per line, notes, and the total.
 */
class CartView : public Renderable {
public:
    /// @param session The session whose cart is shown.
    explicit CartView(const OrderSession& session);
    /// @param out The stream to write the cart to.
    void render(std::ostream& out) const override;
private:
    const OrderSession& session_;
};

/**
 * @brief The menu page's help, message and prompt; ends with "order> " and no newline.
 */
class MenuCommandBar : public Renderable {
public:
    /// @param message The message to show after ">> ".
    explicit MenuCommandBar(const std::string& message);
    /// @param message The new message.
    void setMessage(const std::string& message) { message_ = message; }
    /// @param out The stream to write the help, the message and the prompt to.
    void render(std::ostream& out) const override;
private:
    std::string message_;
};

/// @return @p amount as a price, like "$35".
std::string formatPrice(int amount);

#endif
