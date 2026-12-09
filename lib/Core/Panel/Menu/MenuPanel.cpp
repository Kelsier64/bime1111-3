#include "Panel/Menu/MenuPanel.h"

#include <memory>
#include <utility>

MenuPanel::MenuPanel(const OrderSession& session) {
    auto commandBar = std::make_unique<MenuCommandBar>("");
    commandBar_ = commandBar.get();
    addComponent(std::make_unique<MenuTitle>(session));
    addComponent(std::make_unique<MenuList>(session));
    addComponent(std::make_unique<CartView>(session));
    addComponent(std::move(commandBar));
}
