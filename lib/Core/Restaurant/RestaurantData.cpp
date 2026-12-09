#include "Restaurant/RestaurantData.h"
#include <algorithm>
#include <stdexcept>

// Source: the course HW5 skeleton (see docs/HW5-README.md). The course provided
// everything here except getFilteredAndSorted() (HW5 TODO 1) and findById()
// (added for the final project).

namespace {
    void validateValues(int fee, int rating) {
        if (fee < 0 || rating < 0 || rating > 50)
            throw std::invalid_argument("Invalid fee or rating");
    }
}

// Provided.
RestaurantData::RestaurantData(const std::vector<Restaurant>& restaurants)
    : restaurants_(restaurants) {
    for (const auto& r : restaurants_) {
        if (r.id <= 0) throw std::invalid_argument("ID must be positive");
        validateValues(r.deliveryFee, r.rating);
    }
    // Sorted by ID, so updateRestaurant() can use binary search.
    std::sort(restaurants_.begin(), restaurants_.end(),
              [](const Restaurant& a, const Restaurant& b) { return a.id < b.id; });
    for (std::size_t i = 1; i < restaurants_.size(); ++i)
        if (restaurants_[i-1].id == restaurants_[i].id)
            throw std::invalid_argument("Duplicate ID");
}
void RestaurantData::setMaxDeliveryFee(int fee) {
    if (fee < 0) throw std::invalid_argument("Fee must be nonnegative");
    maxDeliveryFee_ = fee;
}
void RestaurantData::setMinRating(int rating) {
    if (rating < 0 || rating > 50) throw std::invalid_argument("Rating must be 0..50");
    minRating_ = rating;
}
void RestaurantData::clearFilters() {
    maxDeliveryFee_ = minRating_ = -1;
}
void RestaurantData::setSortMode(SortMode mode) {
    if (mode != SortMode::IdAscending && mode != SortMode::DeliveryFeeAscending &&
        mode != SortMode::RatingDescending) throw std::invalid_argument("Invalid sort mode");
    sortMode_ = mode;
}
bool RestaurantData::updateRestaurant(int id, int deliveryFee, int rating) {
    validateValues(deliveryFee, rating);
    auto it = std::lower_bound(restaurants_.begin(), restaurants_.end(), id,
                              [](const Restaurant& r, int key) { return r.id < key; });
    if (it == restaurants_.end() || it->id != id) return false;
    it->deliveryFee = deliveryFee;
    it->rating = rating;
    return true;
}
std::vector<Restaurant> RestaurantData::getFilteredAndSorted() const {
    std::vector<Restaurant> result;
    for (const auto& r : restaurants_) {
        if (maxDeliveryFee_ != -1 && r.deliveryFee > maxDeliveryFee_) continue;
        if (minRating_ != -1 && r.rating < minRating_) continue;
        result.push_back(r);
    }
    // restaurants_ is sorted by ID, so a stable sort keeps ties in ID order.
    if (sortMode_ == SortMode::DeliveryFeeAscending) {
        std::stable_sort(result.begin(), result.end(), [](const Restaurant& a, const Restaurant& b) {
            return a.deliveryFee < b.deliveryFee;
        });
    } else if (sortMode_ == SortMode::RatingDescending) {
        std::stable_sort(result.begin(), result.end(), [](const Restaurant& a, const Restaurant& b) {
            return a.rating > b.rating;
        });
    }
    return result;
}
std::optional<Restaurant> RestaurantData::findById(int id) const {
    auto it = std::lower_bound(restaurants_.begin(), restaurants_.end(), id,
                               [](const Restaurant& r, int key) { return r.id < key; });
    if (it == restaurants_.end() || it->id != id) return std::nullopt;
    return *it;
}
