#ifndef FOODPANDA_DELIVERYAPP_H
#define FOODPANDA_DELIVERYAPP_H

#include "Panel/Menu/MenuPanel.h"
#include "Panel/Restaurant/RestaurantPanel.h"

#include <string>
#include <vector>

/// Owns the kiosk's data and the root panels that render it.
class DeliveryApp {
public:
    enum class Page { Restaurants, Menu, Receipt, Help, Qr };

    DeliveryApp(const std::vector<Restaurant>& restaurants, int pageSize = 5, bool color = false);
    DeliveryApp(const DeliveryApp&) = delete;
    DeliveryApp& operator=(const DeliveryApp&) = delete;

    RestaurantData& data() { return data_; }
    const RestaurantData& data() const { return data_; }
    RestaurantList& table() { return restaurantPanel_->table(); }
    const RestaurantList& table() const { return restaurantPanel_->table(); }
    OrderSession& session() { return session_; }
    const OrderSession& session() const { return session_; }
    MenuList& menuList() { return menuPanel_->list(); }

    void setMessage(std::string message, ui::Style style = ui::Style::Plain);
    const std::string& message() const { return feedback_.message; }
    bool colorEnabled() const { return color_; }
    void showPage(Page page) { page_ = page; }
    Page page() const { return page_; }
    const Panel& screen() const { return screen_; }
    void checkout();
    // Throws std::length_error if the menu cannot fit on the phone menu screen.
    void showPhoneMenu();
    void render(std::ostream& out) const;

private:
    void renderPhoneMenu(std::ostream& out) const;

    RestaurantData data_;
    OrderSession session_;
    Receipt receipt_;
    std::vector<std::string> qrLines_;
    Feedback feedback_;
    bool color_;
    Panel screen_;
    Panel menuScreen_;
    Panel receiptScreen_;
    Panel helpScreen_;
    RestaurantPanel* restaurantPanel_;
    MenuPanel* menuPanel_;
    Page page_ = Page::Restaurants;
};

#endif
