/**
 * @file MenuPanel.h
 * @brief MenuPanel: the menu and ordering page (new in the final project).
 */
#ifndef FOODPANDA_PANEL_MENU_MENUPANEL_H
#define FOODPANDA_PANEL_MENU_MENUPANEL_H

#include "Order/OrderSession.h"
#include "Panel/Menu/MenuList.h"
#include "Panel/Panel.h"

#include <string>

/**
 * @brief The menu page, built once like RestaurantPanel.
 *
 * @verbatim
   MenuPanel (Panel)
   +-- title        MenuTitle       (the open restaurant's name)
   +-- menu         MenuList        (dishes by category)
   +-- cart         CartView        (cart lines and total)
   +-- commandBar   MenuCommandBar  (the last message)
   @endverbatim
 */
class MenuPanel : public Panel {
public:
    /// @param session The session the page shows; it must outlive the panel.
    explicit MenuPanel(const OrderSession& session);
    /// @param message The new message for the command bar.
    void setMessage(const std::string& message) { commandBar_->setMessage(message); }
private:
    MenuCommandBar* commandBar_ = nullptr;  ///< Points to a child; owned by this Panel.
};

#endif
