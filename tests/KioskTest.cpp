#include "DeliveryApp.h"
#include "Kiosk.h"
#include "Menu/Menu.h"

#include <gtest/gtest.h>

#include <sstream>
#include <string>
#include <vector>

namespace {

class KioskTest : public testing::Test {
protected:
    DeliveryApp app{{{101, "A", 20, 42}, {102, "B", 30, 45}, {103, "C", 10, 48}}, 1};
    std::vector<int> loadedIds;
    Kiosk kiosk{app, [this](int id) {
                    loadedIds.push_back(id);
                    if (id != 101) {
                        return Menu{};
                    }
                    return Menu({{"A1", "Rice", "Rice", 35, false, {}},
                                 {"A3", "Rice", "Pork Chop", 50, true, {}},
                                 {"B1", "Soup", "Soup", 25, false, {}}});
                }};
};

TEST_F(KioskTest, NavigatesFiltersAndOpensARestaurantHiddenByTheFilter) {
    EXPECT_EQ(app.page(), DeliveryApp::Page::Restaurants);
    EXPECT_EQ(app.table().getCurrentPage(), 1);
    ASSERT_TRUE(kiosk.handle("n"));
    EXPECT_EQ(kiosk.message(), "OK");
    EXPECT_EQ(app.table().getCurrentPage(), 2);
    ASSERT_TRUE(kiosk.handle("p"));
    EXPECT_EQ(app.table().getCurrentPage(), 1);
    ASSERT_TRUE(kiosk.handle("n"));
    ASSERT_TRUE(kiosk.handle("fee 10"));
    EXPECT_EQ(kiosk.message(), "OK");
    EXPECT_EQ(app.table().getCurrentPage(), 1);
    EXPECT_EQ(app.table().getTotalPages(), 1);

    ASSERT_TRUE(kiosk.handle("open 101"));
    EXPECT_EQ(kiosk.message(), "Type item codes to order, like A1x2 B1 #no ice");
    EXPECT_EQ(app.page(), DeliveryApp::Page::Menu);
    EXPECT_TRUE(app.session().isOpen());
    EXPECT_EQ(app.session().restaurant().id, 101);
    EXPECT_TRUE(app.session().cart().empty());
    EXPECT_EQ(loadedIds, (std::vector<int>{101}));
}

TEST_F(KioskTest, AddsUndoesAndPaysForItemsBeforeReturningToRestaurants) {
    ASSERT_TRUE(kiosk.handle("open 101"));
    ASSERT_TRUE(kiosk.handle("A1x2 B1 #no cilantro"));
    EXPECT_EQ(kiosk.message(), "Added: Rice x2, Soup x1.");
    EXPECT_EQ(app.page(), DeliveryApp::Page::Menu);
    const auto& cart = app.session().cart();
    ASSERT_EQ(cart.lines().size(), 2u);
    EXPECT_EQ(cart.lines()[1].note, "no cilantro");
    EXPECT_EQ(cart.itemCount(), 3);
    EXPECT_EQ(cart.total(), 95);

    ASSERT_TRUE(kiosk.handle("u"));
    EXPECT_EQ(kiosk.message(), "Removed the last item.");
    ASSERT_EQ(cart.lines().size(), 1u);
    EXPECT_EQ(cart.lines()[0].code, "A1");
    EXPECT_EQ(cart.itemCount(), 2);

    ASSERT_TRUE(kiosk.handle("pay"));
    EXPECT_EQ(kiosk.message(), "Order #001 placed: 2 items, $70.");
    EXPECT_EQ(app.page(), DeliveryApp::Page::Menu);
    EXPECT_TRUE(cart.empty());

    ASSERT_TRUE(kiosk.handle("b"));
    EXPECT_EQ(kiosk.message(), "Back to restaurants.");
    EXPECT_EQ(app.page(), DeliveryApp::Page::Restaurants);
    EXPECT_FALSE(app.session().isOpen());
}

TEST_F(KioskTest, ReportsUnavailableItemsAndClearsCartWhenGoingBack) {
    ASSERT_TRUE(kiosk.handle("open 101"));
    ASSERT_TRUE(kiosk.handle("A1"));
    const auto& cart = app.session().cart();

    ASSERT_TRUE(kiosk.handle("A9"));
    EXPECT_EQ(kiosk.message(), "Error: No item A9.");
    EXPECT_EQ(cart.itemCount(), 1);
    ASSERT_TRUE(kiosk.handle("A3"));
    EXPECT_EQ(kiosk.message(), "Error: A3 Pork Chop is sold out.");
    ASSERT_EQ(cart.lines().size(), 1u);
    EXPECT_EQ(cart.lines()[0].code, "A1");
    EXPECT_EQ(cart.itemCount(), 1);
    EXPECT_EQ(cart.total(), 35);

    ASSERT_TRUE(kiosk.handle("b"));
    EXPECT_EQ(kiosk.message(), "Cart cleared. Back to restaurants.");
    EXPECT_EQ(app.page(), DeliveryApp::Page::Restaurants);
    EXPECT_TRUE(cart.empty());
    EXPECT_FALSE(app.session().isOpen());
}

TEST_F(KioskTest, KeepsTheRestaurantPageWhenTheIdIsMissing) {
    ASSERT_TRUE(kiosk.handle("open 999"));
    EXPECT_EQ(kiosk.message(), "ID not found.");
    EXPECT_EQ(app.page(), DeliveryApp::Page::Restaurants);
    EXPECT_FALSE(app.session().isOpen());
    EXPECT_TRUE(app.session().cart().empty());
    EXPECT_TRUE(loadedIds.empty());
}

TEST_F(KioskTest, OpensAnEmptyMenuAndReturnsToRestaurants) {
    ASSERT_TRUE(kiosk.handle("open 102"));
    EXPECT_EQ(kiosk.message(), "This restaurant has no menu yet. Type b to go back.");
    EXPECT_EQ(app.page(), DeliveryApp::Page::Menu);
    EXPECT_TRUE(app.session().isOpen());
    EXPECT_EQ(app.session().restaurant().id, 102);
    EXPECT_TRUE(app.session().menu().empty());
    EXPECT_TRUE(app.session().cart().empty());
    EXPECT_EQ(loadedIds, (std::vector<int>{102}));

    ASSERT_TRUE(kiosk.handle("b"));
    EXPECT_EQ(kiosk.message(), "Back to restaurants.");
    EXPECT_EQ(app.page(), DeliveryApp::Page::Restaurants);
}

TEST_F(KioskTest, ScriptedRunShowsTheOrderAndEndsWithByeWithoutClearingScreen) {
    std::istringstream in("open 101\nA1x2\npay\nq\n");
    std::ostringstream out;
    kiosk.run(in, out, false);

    const std::string transcript = out.str();
    EXPECT_NE(transcript.find("FoodPanda Restaurant Browser"), std::string::npos);
    EXPECT_NE(transcript.find(">> Added: Rice x2.\n"), std::string::npos);
    EXPECT_NE(transcript.find(">> Order #001 placed: 2 items, $70.\n"), std::string::npos);
    EXPECT_EQ(transcript.find('\x1B'), std::string::npos);
    const std::string farewell = "order> Bye!\n";
    ASSERT_GE(transcript.size(), farewell.size());
    EXPECT_EQ(transcript.substr(transcript.size() - farewell.size()), farewell);
    EXPECT_TRUE(app.session().cart().empty());
}

}  // namespace
