#include "DeliveryApp.h"
#include <memory>
#include <utility>

// The placeholder (void) cast only makes this skeleton compile.

DeliveryApp::DeliveryApp(const std::vector<Restaurant>& restaurants, int pageSize)
    : data_(restaurants) {
    // TODO 14: Build the screen. Create a RestaurantPanel for (data_, pageSize)
    // with std::make_unique, store its address (unique_ptr::get()) in
    // restaurantPanel_, then move it into screen_ (the App) with addComponent().
    // The App holds only this panel.
    (void)pageSize;
}
