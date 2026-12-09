#include "Panel/Restaurant/RestaurantList.h"
#include "Panel/Component/Border.h"
#include "Panel/Component/CenteredText.h"
#include <algorithm>
#include <iomanip>
#include <memory>
#include <stdexcept>
#include <string>

// The README gives the exact text each component must print.
// The placeholder returns and (void) casts only make this skeleton compile.

void TableHeader::render(std::ostream& out) const {
    // TODO 10: Print the column titles ID, Restaurant, Fee, Rating.
    (void)out;
}

RestaurantRow::RestaurantRow(const Restaurant& restaurant) : restaurant_(restaurant) {}

void RestaurantRow::render(std::ostream& out) const {
    // TODO 11: Print the ID, the first 24 bytes of the name, the delivery fee, and
    // the rating as X.Y (45 -> 4.5). Do not change the stored name.
    (void)out;
}

// Provided.
RestaurantList::RestaurantList(const RestaurantData& data, int pageSize)
    : data_(data), pageSize_(pageSize) {
    if (pageSize < 1 || pageSize > 8) throw std::invalid_argument("Page size must be 1..8");
}
int RestaurantList::getTotalPages() const {
    // TODO 2: Count data_'s filtered restaurants, divide by pageSize_, and round
    // up. Return at least 1, even with no matches.
    return 1;
}
// Provided (the page handling from HW4).
int RestaurantList::getCurrentPage() const { return std::min(page_, getTotalPages()); }
void RestaurantList::nextPage() { page_ = std::min(getCurrentPage() + 1, getTotalPages()); }
void RestaurantList::prevPage() { page_ = std::max(1, getCurrentPage() - 1); }
void RestaurantList::firstPage() { page_ = 1; }
std::vector<Restaurant> RestaurantList::getCurrentItems() const {
    const auto all = data_.getFilteredAndSorted();
    const auto first = std::min(all.size(), static_cast<std::size_t>(getCurrentPage() - 1) * pageSize_);
    const auto last = std::min(all.size(), first + pageSize_);
    return {all.begin() + first, all.begin() + last};
}

void RestaurantList::render(std::ostream& out) const {
    // TODO 12: Draw the current page. Build a local Panel, fill it with
    // addComponent() in this order, then render it to out:
    //   TableHeader, Border('|'),
    //   one RestaurantRow per current item, or CenteredText("No matching restaurants") if none,
    //   Border('|'), CenteredText("Page <current> / <total>"), Border(' ')
    (void)out;
}
