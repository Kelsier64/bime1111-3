#include "Panel/Restaurant/RestaurantPanel.h"
#include "Panel/Component/StatusBar.h"
#include "Panel/Component/Title.h"
#include <memory>
#include <utility>

// The placeholder (void) casts only make this skeleton compile.

RestaurantPanel::RestaurantPanel(const RestaurantData& data, int pageSize) {
    // TODO 13: Create the four children with std::make_unique and add them with
    // addComponent(), from top to bottom:
    //   title       Title("FoodPanda Restaurant Browser")
    //   table       RestaurantList(data, pageSize)
    //   statusBar   StatusBar(data)
    //   commandBar  CommandBar("")
    // Before moving table and commandBar into the panel, store their addresses
    // (unique_ptr::get()) in table_ and commandBar_.
    (void)data; (void)pageSize;
}
