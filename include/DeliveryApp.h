/**
 * @file DeliveryApp.h
 * @brief DeliveryApp: the App, root of the screen.
 *
 * HW5 provided this interface with one page (the restaurant browser). The final
 * project adds a second page, the menu and ordering page, as the HW5 design
 * intended: "Adding a new page (for example a menu of items) means adding one
 * more panel." The HW5 member functions are unchanged.
 */
#ifndef FOODPANDA_DELIVERYAPP_H
#define FOODPANDA_DELIVERYAPP_H

#include "Order/OrderSession.h"
#include "Panel/Menu/MenuPanel.h"
#include "Panel/Panel.h"
#include "Panel/Restaurant/RestaurantList.h"
#include "Panel/Restaurant/RestaurantPanel.h"
#include "Restaurant/Restaurant.h"
#include "Restaurant/RestaurantData.h"
#include <ostream>
#include <string>
#include <vector>

/**
 * @brief The App: owns the data and the screen.
 *
 * The screen is a tree with three levels: App -> Panels -> components.
 * @verbatim
   screen_ (the App, a Panel)
   +-- RestaurantPanel   title, table, statusBar, commandBar
   menuScreen_ (a Panel)
   +-- MenuPanel         title, menu, cart, commandBar
   @endverbatim
 * Both pages are built once, in the constructor. Their components read data_
 * and session_ when they are drawn, so render() always shows the current state.
 * render() draws the current page only.
 */
class DeliveryApp {
public:
    /// @brief The page render() draws.
    enum class Page {
        Restaurants,  ///< The restaurant browser from HW5.
        Menu          ///< The open restaurant's menu and the cart.
    };

    /**
     * @brief Stores the data and builds the screen.
     * @param restaurants The records (see RestaurantData).
     * @param pageSize    Rows per page, 1..8.
     * @throws std::invalid_argument for invalid restaurants or page size.
     */
    DeliveryApp(const std::vector<Restaurant>& restaurants, int pageSize = 5);
    /// The screen refers to data_, so an app cannot be copied.
    DeliveryApp(const DeliveryApp&) = delete;
    /// The screen refers to data_, so an app cannot be copied.
    DeliveryApp& operator=(const DeliveryApp&) = delete;

    /// @return The data, to change filters, sorting, and restaurants.
    RestaurantData& data() { return data_; }
    /// @return The data, read-only.
    const RestaurantData& data() const { return data_; }
    /// @return The table, to change pages.
    RestaurantList& table() { return restaurantPanel_->table(); }
    /// @return The table, read-only.
    const RestaurantList& table() const { return restaurantPanel_->table(); }
    /// @return The open restaurant, its menu and the cart.
    OrderSession& session() { return session_; }
    /// @return The session, read-only.
    const OrderSession& session() const { return session_; }

    /// @param message The new message for the command bar of both pages.
    void setMessage(const std::string& message) {
        restaurantPanel_->setMessage(message);
        menuPanel_->setMessage(message);
    }
    /// @brief Makes render() draw @p page.
    void showPage(Page page) { page_ = page; }
    /// @return The page render() draws.
    Page page() const { return page_; }
    /// @return The root of the restaurant page (the HW5 screen).
    const Panel& screen() const { return screen_; }
    /// @param out The stream to draw the current page to.
    void render(std::ostream& out) const {
        if (page_ == Page::Menu) menuScreen_.render(out);
        else screen_.render(out);
    }
private:
    RestaurantData data_;                         ///< Declared first: the screen refers to it.
    OrderSession session_;                        ///< Declared before the menu page, which refers to it.
    Panel screen_;                                ///< The App: the root of the restaurant page.
    Panel menuScreen_;                            ///< The root of the menu page.
    RestaurantPanel* restaurantPanel_ = nullptr;  ///< Points to a child; owned by screen_.
    MenuPanel* menuPanel_ = nullptr;              ///< Points to a child; owned by menuScreen_.
    Page page_ = Page::Restaurants;               ///< The page render() draws.
};

#endif
