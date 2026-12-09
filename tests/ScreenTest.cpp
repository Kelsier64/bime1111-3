#include "DeliveryApp.h"
#include "Panel/Panel.h"
#include "Util/TextWidth.h"

#include <gtest/gtest.h>

#include <memory>
#include <regex>
#include <sstream>
#include <stdexcept>
#include <string>
#include <utility>

namespace {

constexpr char kVertical[] = "\xE2\x94\x82";
constexpr char kChinese[] = "\xE6\xBB\xB7" "\xE8\x82\x89" "\xE9\xA3\xAF";

class Literal : public Renderable {
public:
    explicit Literal(char value) : value_(value) {}
    void render(std::ostream& out) const override { out << value_; }
private:
    char value_;
};

std::string render(const DeliveryApp& app) {
    std::ostringstream out;
    app.render(out);
    return out.str();
}

std::string withoutCsi(const std::string& value) {
    const std::regex csi("\x1B\\[[0-?]*[ -/]*[@-~]");
    return std::regex_replace(value, csi, "");
}

void expectWidths(const std::string& screen) {
    std::istringstream rows(withoutCsi(screen));
    for (std::string row; std::getline(rows, row);) {
        SCOPED_TRACE(row);
        const auto width = text::displayWidth(row);
        EXPECT_LE(width, 80);
        if (row.compare(0, 2, "\xE2\x94") == 0) {
            EXPECT_EQ(width, 80);
        }
    }
}

TEST(ScreenTest, PanelRendersChildrenInOrderAndCountsOnlyDirectChildren) {
    Panel panel;
    std::ostringstream out;
    panel.render(out);
    EXPECT_TRUE(out.str().empty());
    EXPECT_EQ(panel.childCount(), 0u);
    panel.addComponent(std::make_unique<Literal>('a'));

    auto nested = std::make_unique<Panel>();
    nested->addComponent(std::make_unique<Literal>('b'));
    nested->addComponent(std::make_unique<Literal>('c'));
    EXPECT_EQ(nested->childCount(), 2u);
    panel.addComponent(std::move(nested));
    panel.addComponent(std::make_unique<Literal>('d'));

    EXPECT_EQ(panel.childCount(), 3u);
    EXPECT_THROW(panel.addComponent(nullptr), std::invalid_argument);
    EXPECT_EQ(panel.childCount(), 3u);
    panel.render(out);
    EXPECT_EQ(out.str(), "abcd");
}

TEST(ScreenTest, RestaurantPageReadsLiveFiltersAndOmitsTheOwnerCommand) {
    DeliveryApp app({{101, "Cafe", 20, 42}, {102, "Noodles", 0, 45}}, 2);
    EXPECT_EQ(app.screen().childCount(), 1u);
    const auto initial = render(app);
    EXPECT_NE(initial.find("FoodPanda  /  Restaurants"), std::string::npos);
    EXPECT_NE(initial.find("Filters: none"), std::string::npos);
    EXPECT_NE(initial.find("Free"), std::string::npos);
    EXPECT_NE(initial.find("\xE2\x98\x85 4.5"), std::string::npos);
    EXPECT_EQ(initial.find("update"), std::string::npos);
    EXPECT_EQ(initial.find('\x1B'), std::string::npos);

    app.data().setMaxDeliveryFee(30);
    app.data().setMinRating(40);
    app.data().setSortMode(SortMode::DeliveryFeeAscending);
    const auto sorted = render(app);
    EXPECT_NE(sorted.find("Max fee $30 \xC2\xB7 Rating \xE2\x89\xA5 4.0 \xC2\xB7 Sorted by fee"),
              std::string::npos);
    EXPECT_LT(sorted.find("Noodles"), sorted.find("Cafe"));
    app.data().setSortMode(SortMode::RatingDescending);
    EXPECT_NE(render(app).find("Sorted by rating"), std::string::npos);
    app.data().setMinRating(50);
    const auto empty = render(app);
    EXPECT_NE(empty.find("No matching restaurants."), std::string::npos);
    EXPECT_NE(empty.find("Page 1 / 1"), std::string::npos);
}

TEST(ScreenTest, ColoredScreensKeepExactWidthsWithChineseText) {
    std::string longName;
    for (int i = 0; i < 25; ++i) longName += kChinese;
    const Restaurant restaurant{107, longName, 20, 45};
    const MenuItem rice{"A1", kChinese, kChinese, 35, false, {"hot"}};
    const MenuItem soup{"B1", kChinese, "Soup", 25, true, {"veg"}};
    DeliveryApp app({restaurant}, 5, true);
    app.setMessage("Added " + longName, ui::Style::Success);

    const auto restaurants = render(app);
    EXPECT_NE(restaurants.find("\x1B[1;97;48;5;198m"), std::string::npos);
    EXPECT_NE(restaurants.find("\x1B[32m"), std::string::npos);
    expectWidths(restaurants);

    app.session().open(restaurant, Menu({rice, soup}));
    app.session().cart().add(rice, 2, longName);
    app.showPage(DeliveryApp::Page::Menu);
    app.setMessage("This dish is sold out.", ui::Style::Error);
    const auto menu = render(app);
    EXPECT_NE(menu.find("\x1B[2msold out"), std::string::npos);
    EXPECT_NE(menu.find("\x1B[33m [hot]"), std::string::npos);
    EXPECT_NE(menu.find("\x1B[31m"), std::string::npos);
    expectWidths(menu);

    std::istringstream rows(withoutCsi(menu));
    bool sawSideBySide = false;
    for (std::string row; std::getline(rows, row);) {
        if (row.find("A1") == std::string::npos || row.find("Note:") != std::string::npos) continue;
        const auto divider = row.find(kVertical, sizeof(kVertical) - 1);
        if (divider == std::string::npos) continue;
        EXPECT_EQ(text::displayWidth(row.substr(0, divider)), 48);
        sawSideBySide = row.find("2 \xC3\x97", divider) != std::string::npos;
    }
    EXPECT_TRUE(sawSideBySide);

    app.checkout();
    expectWidths(render(app));
    app.showPage(DeliveryApp::Page::Help);
    expectWidths(render(app));
}

}  // namespace
