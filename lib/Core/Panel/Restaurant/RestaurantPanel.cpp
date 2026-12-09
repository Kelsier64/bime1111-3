#include "Panel/Restaurant/RestaurantPanel.h"
#include "Panel/Component/StatusBar.h"
#include "Panel/Component/Title.h"
#include <memory>
#include <utility>

RestaurantPanel::RestaurantPanel(const RestaurantData& data, int pageSize) {
    auto table = std::make_unique<RestaurantList>(data, pageSize);
    auto commandBar = std::make_unique<CommandBar>("");
    table_ = table.get();
    commandBar_ = commandBar.get();
    addComponent(std::make_unique<Title>("FoodPanda Restaurant Browser"));
    addComponent(std::move(table));
    addComponent(std::make_unique<StatusBar>(data));
    addComponent(std::move(commandBar));
}
