#ifndef FOODPANDA_PANEL_RESTAURANT_RESTAURANTPANEL_H
#define FOODPANDA_PANEL_RESTAURANT_RESTAURANTPANEL_H

#include "Panel/Component/CommandBar.h"
#include "Panel/Restaurant/RestaurantList.h"

class RestaurantPanel : public Panel {
public:
    RestaurantPanel(const RestaurantData& data, int pageSize, const Feedback& feedback, bool color);
    RestaurantList& table() { return *table_; }
    const RestaurantList& table() const { return *table_; }

private:
    RestaurantList* table_;  // Owned by this Panel.
};

#endif
