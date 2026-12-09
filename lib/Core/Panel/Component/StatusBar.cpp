#include "Panel/Component/StatusBar.h"

namespace {
const char* sortModeName(SortMode mode) {
    switch (mode) {
        case SortMode::IdAscending: return "ID ascending";
        case SortMode::DeliveryFeeAscending: return "Fee ascending";
        case SortMode::RatingDescending: return "Rating descending";
    }
    return "Unknown";
}
}  // namespace

StatusBar::StatusBar(const RestaurantData& data) : data_(data) {}

void StatusBar::render(std::ostream& out) const {
    out << "Max fee: " << data_.getMaxDeliveryFee()
        << " | Min rating: " << data_.getMinRating() << " (-1 = off)"
        << " | Sort: " << sortModeName(data_.getSortMode()) << '\n';
}
