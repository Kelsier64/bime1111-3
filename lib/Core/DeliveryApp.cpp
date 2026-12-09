#include "DeliveryApp.h"
#include <memory>
#include <utility>

DeliveryApp::DeliveryApp(const std::vector<Restaurant>& restaurants, int pageSize)
    : data_(restaurants) {
    auto panel = std::make_unique<RestaurantPanel>(data_, pageSize);
    restaurantPanel_ = panel.get();
    screen_.addComponent(std::move(panel));

    auto menuPanel = std::make_unique<MenuPanel>(session_);
    menuPanel_ = menuPanel.get();
    menuScreen_.addComponent(std::move(menuPanel));
}
