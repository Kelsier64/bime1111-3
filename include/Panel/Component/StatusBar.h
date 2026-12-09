#ifndef FOODPANDA_PANEL_COMPONENT_STATUSBAR_H
#define FOODPANDA_PANEL_COMPONENT_STATUSBAR_H

#include "Panel/Panel.h"
#include "Restaurant/RestaurantData.h"

class StatusBar : public Renderable {
public:
    explicit StatusBar(const RestaurantData& data) : data_(data) {}
    void render(std::ostream& out) const override;

private:
    const RestaurantData& data_;
};

#endif
