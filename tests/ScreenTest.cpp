#include "DeliveryApp.h"
#include "Panel/Component/Border.h"
#include "Panel/Component/CenteredText.h"
#include "Panel/Component/CommandBar.h"
#include "Panel/Component/StatusBar.h"
#include "Panel/Component/Title.h"
#include "Panel/Menu/MenuList.h"
#include "Panel/Panel.h"
#include "Panel/Restaurant/RestaurantList.h"
#include "Util/TextWidth.h"

#include <gtest/gtest.h>

#include <memory>
#include <sstream>
#include <stdexcept>
#include <string>
#include <utility>

namespace {

constexpr char kSpaceBorder[] = " ------------------------------------------------------------ \n";
constexpr char kPipeBorder[] = "|------------------------------------------------------------|\n";
constexpr char kTableHeader[] = "| ID         | Restaurant               |       Fee | Rating |\n";
constexpr char kCommandHelp[] =
    "\n[n] next page    [p] previous page    [q] quit\n"
    "[fee N] max fee    [rating N] min rating    [clear] reset filters\n"
    "[sort id/fee/rating] sort    [update ID FEE RATING] update restaurant\n"
    "[open ID] see the menu and order\n";

std::string render(const Renderable& component) {
    std::ostringstream out;
    component.render(out);
    return out.str();
}

TEST(ScreenTest, BorderUsesTheRequestedEdgeAndSixtyDashes) {
    EXPECT_EQ(render(Border(' ')), kSpaceBorder);
    EXPECT_EQ(render(Border('|')), kPipeBorder);
    EXPECT_EQ(render(Border('+')), "+" + std::string(60, '-') + "+\n");
}

TEST(ScreenTest, CenteredTextPadsOddAndEvenGapsByTerminalColumn) {
    const std::string left(29, ' ');
    EXPECT_EQ(render(CenteredText("X")), "|" + left + "X" + std::string(30, ' ') + "|\n");
    EXPECT_EQ(render(CenteredText("AB")), "|" + left + "AB" + left + "|\n");
    EXPECT_EQ(render(CenteredText("\xE4\xB8\xAD")),
              "|" + left + "\xE4\xB8\xAD" + left + "|\n");
}

TEST(ScreenTest, CenteredTextPreservesOverlongText) {
    const std::string longText(61, 'x');
    EXPECT_EQ(render(CenteredText(longText)), "|" + longText + "|\n");
}

TEST(ScreenTest, TitleRendersThreeExactLines) {
    EXPECT_EQ(render(Title("Food")),
              std::string(kSpaceBorder) +
                  "|                            Food                            |\n" +
                  kPipeBorder);
}

TEST(ScreenTest, StatusBarReadsCurrentFiltersAndNamesEachSortMode) {
    RestaurantData data({{101, "A", 20, 42}});
    const StatusBar status(data);
    EXPECT_EQ(render(status), "Max fee: -1 | Min rating: -1 (-1 = off) | Sort: ID ascending\n");

    data.setMaxDeliveryFee(20);
    data.setMinRating(45);
    data.setSortMode(SortMode::DeliveryFeeAscending);
    EXPECT_EQ(render(status), "Max fee: 20 | Min rating: 45 (-1 = off) | Sort: Fee ascending\n");

    data.setSortMode(SortMode::RatingDescending);
    EXPECT_EQ(render(status), "Max fee: 20 | Min rating: 45 (-1 = off) | Sort: Rating descending\n");
}

TEST(ScreenTest, CommandBarRendersHelpMessageAndPromptWithoutFinalNewline) {
    CommandBar commands("Welcome");
    EXPECT_EQ(render(commands), std::string(kCommandHelp) + ">> Welcome\n\ncommand> ");
    commands.setMessage("OK");
    EXPECT_EQ(render(commands), std::string(kCommandHelp) + ">> OK\n\ncommand> ");
}

TEST(ScreenTest, TableHeaderAlignsItsColumnLabels) {
    EXPECT_EQ(render(TableHeader()), kTableHeader);
}

TEST(ScreenTest, RestaurantRowFormatsRatingAndTruncatesLongAsciiNames) {
    EXPECT_EQ(render(RestaurantRow({104, "D", 10, 45})),
              "|        104 | D                        |        10 |    4.5 |\n");
    EXPECT_EQ(render(RestaurantRow({7, "ABCDEFGHIJKLMNOPQRSTUVWXYZ", 30, 40})),
              "|          7 | ABCDEFGHIJKLMNOPQRSTUVWX |        30 |    4.0 |\n");
}

TEST(ScreenTest, RestaurantRowCutsAChineseNameAtAWholeCharacter) {
    const std::string name = std::string(21, 'a') + "\xE6\xBB\xB7" "\xE8\x82\x89";
    const std::string row = render(RestaurantRow({7, name, 30, 45}));
    EXPECT_EQ(row,
              "|          7 | aaaaaaaaaaaaaaaaaaaaa" "\xE6\xBB\xB7"
              "  |        30 |    4.5 |\n");
    EXPECT_EQ(text::displayWidth(row), 62);
}

TEST(ScreenTest, RestaurantListRendersAnEmptyResultOnPageOne) {
    RestaurantData data({{101, "A", 20, 42}});
    data.setMaxDeliveryFee(0);
    const RestaurantList table(data, 2);

    EXPECT_TRUE(table.getCurrentItems().empty());
    EXPECT_EQ(table.getCurrentPage(), 1);
    EXPECT_EQ(table.getTotalPages(), 1);
    EXPECT_EQ(render(table),
              std::string(kTableHeader) + kPipeBorder +
                  "|                  No matching restaurants                   |\n" +
                  kPipeBorder + "|                         Page 1 / 1                         |\n" +
                  kSpaceBorder);
}

TEST(ScreenTest, PanelRendersChildrenInOrderAndCountsOnlyDirectChildren) {
    Panel panel;
    EXPECT_EQ(panel.childCount(), 0u);
    EXPECT_EQ(render(panel), "");
    panel.addComponent(std::make_unique<Border>(' '));

    auto nested = std::make_unique<Panel>();
    nested->addComponent(std::make_unique<Border>('|'));
    nested->addComponent(std::make_unique<Border>(' '));
    EXPECT_EQ(nested->childCount(), 2u);
    panel.addComponent(std::move(nested));
    panel.addComponent(std::make_unique<Border>('|'));

    EXPECT_EQ(panel.childCount(), 3u);
    EXPECT_THROW(panel.addComponent(nullptr), std::invalid_argument);
    EXPECT_EQ(panel.childCount(), 3u);
    EXPECT_EQ(render(panel), std::string(kSpaceBorder) + kPipeBorder + kSpaceBorder + kPipeBorder);
}

TEST(ScreenTest, DeliveryAppMatchesTheFullHw5ExampleWithOpenHelp) {
    DeliveryApp app({{101, "A", 20, 42}, {102, "B", 50, 48},
                     {103, "C", 30, 45}, {104, "D", 10, 45}}, 2);
    app.data().setMaxDeliveryFee(20);
    app.data().setSortMode(SortMode::DeliveryFeeAscending);
    app.setMessage("OK");

    std::ostringstream out;
    app.render(out);
    EXPECT_EQ(out.str(),
              " ------------------------------------------------------------ \n"
              "|                FoodPanda Restaurant Browser                |\n"
              "|------------------------------------------------------------|\n"
              "| ID         | Restaurant               |       Fee | Rating |\n"
              "|------------------------------------------------------------|\n"
              "|        104 | D                        |        10 |    4.5 |\n"
              "|        101 | A                        |        20 |    4.2 |\n"
              "|------------------------------------------------------------|\n"
              "|                         Page 1 / 1                         |\n"
              " ------------------------------------------------------------ \n"
              "Max fee: 20 | Min rating: -1 (-1 = off) | Sort: Fee ascending\n"
              "\n[n] next page    [p] previous page    [q] quit\n"
              "[fee N] max fee    [rating N] min rating    [clear] reset filters\n"
              "[sort id/fee/rating] sort    [update ID FEE RATING] update restaurant\n"
              "[open ID] see the menu and order\n"
              ">> OK\n\ncommand> ");
}

TEST(ScreenTest, MenuAndCartRowsAreSixtyTwoColumnsWithChineseText) {
    const MenuItem rice{"A1", "Rice", "\xE6\xBB\xB7" "\xE8\x82\x89" "\xE9\xA3\xAF",
                        35, false, {"hot"}};
    OrderSession session;
    session.open({101, "A", 20, 42}, Menu({rice}));
    session.cart().add(rice, 2, "no cilantro");

    const std::string menu = render(MenuList(session));
    const std::string cart = render(CartView(session));
    EXPECT_NE(menu.find(rice.name + " (hot)"), std::string::npos);
    EXPECT_NE(cart.find(rice.name + " x2"), std::string::npos);
    EXPECT_NE(cart.find("note: no cilantro"), std::string::npos);
    std::istringstream rows(menu + cart);
    for (std::string row; std::getline(rows, row);) {
        SCOPED_TRACE(row);
        EXPECT_EQ(text::displayWidth(row), 62);
    }
}

}  // namespace
