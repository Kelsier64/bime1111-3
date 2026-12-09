#include "DeliveryApp.h"
#include "Panel/Component/Title.h"

#include <memory>
#include <utility>

namespace {

class HelpView : public Renderable {
public:
    explicit HelpView(bool color) : color_(color) {}

    void render(std::ostream& out) const override {
        ui::rule(out, ui::Rule::Middle);
        heading(out, "Browse restaurants");
        ui::row(out, "ID / open ID       Open a menu by restaurant ID");
        ui::row(out, "n / p              Next / previous page");
        ui::row(out, "fee 30             Set the maximum delivery fee in dollars");
        ui::row(out, "rating 4.5         Set the minimum rating in stars (e.g. 45 also works)");
        ui::row(out, "sort id|fee|rating Change the sort order");
        ui::row(out, "clear              Clear the filters");
        ui::rule(out, ui::Rule::Middle);
        heading(out, "Order from a menu");
        ui::row(out, "A1x2 B1 #no ice   Add items (x2 or *2 for quantity, # for a note)");
        ui::row(out, "u / pay            Undo the last add / check out");
        ui::row(out, "qr / b             Phone menu / back to the restaurants");
        ui::row(out, "n / p              Next / previous menu page");
        ui::rule(out, ui::Rule::Middle);
        heading(out, "Owner command");
        ui::row(out, "update ID FEE RATING   Change a delivery fee and rating (0 to 50)");
        ui::rule(out, ui::Rule::Middle);
        ui::row(out, "help / ?  Show these commands    q  Quit");
        ui::rule(out, ui::Rule::Bottom);
    }

private:
    void heading(std::ostream& out, std::string_view text) const {
        ui::row(out, ui::styled(text, ui::Style::Bold, color_));
    }
    bool color_;
};

}  // namespace

DeliveryApp::DeliveryApp(const std::vector<Restaurant>& restaurants, int pageSize, bool color)
    : data_(restaurants), color_(color) {
    auto panel = std::make_unique<RestaurantPanel>(data_, pageSize, feedback_, color_);
    restaurantPanel_ = panel.get();
    screen_.addComponent(std::move(panel));

    auto menuPanel = std::make_unique<MenuPanel>(session_, feedback_, color_);
    menuPanel_ = menuPanel.get();
    menuScreen_.addComponent(std::move(menuPanel));

    receiptScreen_.addComponent(std::make_unique<Title>("Receipt", color_, &receipt_.restaurant));
    receiptScreen_.addComponent(std::make_unique<ReceiptView>(receipt_, color_));
    receiptScreen_.addComponent(std::make_unique<CommandBar>(feedback_, color_,
        std::initializer_list<std::string_view>{"Press Enter to return to restaurants."}, "Receipt > "));

    helpScreen_.addComponent(std::make_unique<Title>("Help", color_));
    helpScreen_.addComponent(std::make_unique<HelpView>(color_));
    helpScreen_.addComponent(std::make_unique<CommandBar>(feedback_, color_,
        std::initializer_list<std::string_view>{"Press Enter or type b to go back."}, "Help > "));
}

void DeliveryApp::setMessage(std::string message, ui::Style style) {
    feedback_ = {std::move(message), style};
}

void DeliveryApp::checkout() {
    Receipt receipt{session_.restaurant().name, session_.cart().lines(), session_.cart().total(), 0};
    receipt.number = session_.placeOrder();
    receipt_ = std::move(receipt);
    showPage(Page::Receipt);
}

void DeliveryApp::render(std::ostream& out) const {
    switch (page_) {
        case Page::Restaurants: screen_.render(out); break;
        case Page::Menu: menuScreen_.render(out); break;
        case Page::Receipt: receiptScreen_.render(out); break;
        case Page::Help: helpScreen_.render(out); break;
    }
}
