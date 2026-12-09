/**
 * @file RestaurantPanel.h
 * @brief The RestaurantPanel: defines what the restaurant panel contains.
 *
 * Source: the course HW5 skeleton (see docs/HW5-README.md), implemented in Panel/Restaurant/RestaurantPanel.cpp.
 */
#ifndef FOODPANDA_PANEL_RESTAURANT_RESTAURANTPANEL_H
#define FOODPANDA_PANEL_RESTAURANT_RESTAURANTPANEL_H
#include "Panel/Panel.h"
#include "Panel/Component/CommandBar.h"
#include "Panel/Restaurant/RestaurantList.h"
#include "Restaurant/RestaurantData.h"
#include <string>

/**
 * @brief The restaurant panel.
 *
 * Its four children, from top to bottom:
 * - title: Title("FoodPanda Restaurant Browser")
 * - table: RestaurantList(data, pageSize), the current page
 * - statusBar: StatusBar(data), the current filters and sort mode
 * - commandBar: CommandBar(""), the last message
 *
 * The panel owns all four. table_ and commandBar_ point to two of them, so the
 * app can change the page and the message later.
 */
class RestaurantPanel : public Panel {
public:
    /**
     * @brief Creates the four children and adds them to the panel.
     * @param data     The restaurants; must outlive the panel.
     * @param pageSize Rows per page, 1..8.
     * @throws std::invalid_argument if @p pageSize is outside 1..8.
     */
    RestaurantPanel(const RestaurantData& data, int pageSize);
    /// @return The table, to change pages.
    RestaurantList& table() { return *table_; }
    /// @return The table, read-only.
    const RestaurantList& table() const { return *table_; }
    /// @param message The new message for the command bar.
    void setMessage(const std::string& message) { commandBar_->setMessage(message); }
private:
    RestaurantList* table_ = nullptr;        ///< Points to a child; owned by this Panel.
    CommandBar* commandBar_ = nullptr;       ///< Points to a child; owned by this Panel.
};

#endif
