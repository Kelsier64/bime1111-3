/**
 * @file StatusBar.h
 * @brief The StatusBar component.
 *
 * Source: the course HW5 skeleton (see docs/HW5-README.md), implemented in Panel/Component/StatusBar.cpp.
 */
#ifndef FOODPANDA_PANEL_COMPONENT_STATUSBAR_H
#define FOODPANDA_PANEL_COMPONENT_STATUSBAR_H
#include "Panel/Panel.h"
#include "Restaurant/RestaurantData.h"

/**
 * @brief One line with the current filters and sort mode of a RestaurantData.
 *
 * The values are read each time it is drawn, so it always shows the current state.
 * @warning It keeps a reference to the data, so the data must outlive the status bar.
 */
class StatusBar : public Renderable {
public:
    /// @param data The data whose filters and sort mode are shown.
    explicit StatusBar(const RestaurantData& data);
    /// @param out The stream to write the line to.
    void render(std::ostream& out) const override;
private:
    const RestaurantData& data_;   ///< Read on every render().
};

#endif
