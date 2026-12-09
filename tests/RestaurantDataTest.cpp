#include "Panel/Restaurant/RestaurantList.h"
#include "Restaurant/RestaurantData.h"

#include <gtest/gtest.h>

#include <stdexcept>
#include <vector>

namespace {

std::vector<int> ids(const std::vector<Restaurant>& restaurants) {
    std::vector<int> result;
    for (const auto& restaurant : restaurants) {
        result.push_back(restaurant.id);
    }
    return result;
}

TEST(RestaurantDataTest, AppliesInclusiveFiltersTogether) {
    RestaurantData data({{104, "D", 20, 45}, {102, "B", 20, 44},
                         {103, "C", 21, 45}, {101, "A", 10, 48}});

    data.setMaxDeliveryFee(20);
    EXPECT_EQ(ids(data.getFilteredAndSorted()), (std::vector<int>{101, 102, 104}));
    data.setMinRating(45);
    EXPECT_EQ(ids(data.getFilteredAndSorted()), (std::vector<int>{101, 104}));

    data.setSortMode(SortMode::RatingDescending);
    data.clearFilters();
    EXPECT_EQ(data.getMaxDeliveryFee(), -1);
    EXPECT_EQ(data.getMinRating(), -1);
    EXPECT_EQ(data.getSortMode(), SortMode::RatingDescending);
    EXPECT_EQ(ids(data.getFilteredAndSorted()), (std::vector<int>{101, 103, 104, 102}));
}

TEST(RestaurantDataTest, RejectsInvalidFilterValuesWithoutChangingThem) {
    RestaurantData data({{101, "A", 20, 45}});
    data.setMaxDeliveryFee(20);
    data.setMinRating(45);

    EXPECT_THROW(data.setMaxDeliveryFee(-1), std::invalid_argument);
    EXPECT_THROW(data.setMinRating(-1), std::invalid_argument);
    EXPECT_THROW(data.setMinRating(51), std::invalid_argument);
    EXPECT_EQ(data.getMaxDeliveryFee(), 20);
    EXPECT_EQ(data.getMinRating(), 45);
}

TEST(RestaurantDataTest, SortsInAllThreeModesWithIdAsTieBreaker) {
    RestaurantData data({{104, "D", 10, 40}, {103, "C", 30, 48},
                         {102, "B", 10, 48}, {101, "A", 20, 45}});

    EXPECT_EQ(ids(data.getFilteredAndSorted()), (std::vector<int>{101, 102, 103, 104}));
    data.setSortMode(SortMode::DeliveryFeeAscending);
    EXPECT_EQ(ids(data.getFilteredAndSorted()), (std::vector<int>{102, 104, 101, 103}));
    data.setSortMode(SortMode::RatingDescending);
    EXPECT_EQ(ids(data.getFilteredAndSorted()), (std::vector<int>{102, 103, 101, 104}));
    data.setSortMode(SortMode::IdAscending);
    EXPECT_EQ(ids(data.getFilteredAndSorted()), (std::vector<int>{101, 102, 103, 104}));
}

TEST(RestaurantDataTest, ValidatesUpdatesBeforeLookingUpId) {
    RestaurantData data({{101, "A", 20, 42}});

    EXPECT_FALSE(data.updateRestaurant(999, 10, 45));
    EXPECT_THROW(data.updateRestaurant(999, -1, 45), std::invalid_argument);
    EXPECT_THROW(data.updateRestaurant(999, 10, 51), std::invalid_argument);
    EXPECT_THROW(data.updateRestaurant(101, 10, -1), std::invalid_argument);

    const auto record = data.findById(101);
    ASSERT_TRUE(record.has_value());
    EXPECT_EQ(record->deliveryFee, 20);
    EXPECT_EQ(record->rating, 42);
}

TEST(RestaurantDataTest, FindsAndUpdatesRestaurantsHiddenByFilters) {
    RestaurantData data({{101, "A", 50, 40}});
    data.setMaxDeliveryFee(20);
    data.setMinRating(45);
    ASSERT_TRUE(data.getFilteredAndSorted().empty());

    const auto hidden = data.findById(101);
    ASSERT_TRUE(hidden.has_value());
    EXPECT_EQ(hidden->id, 101);
    EXPECT_EQ(hidden->name, "A");
    EXPECT_EQ(hidden->deliveryFee, 50);
    EXPECT_EQ(hidden->rating, 40);
    EXPECT_FALSE(data.findById(999).has_value());

    ASSERT_TRUE(data.updateRestaurant(101, 20, 45));
    const auto visible = data.getFilteredAndSorted();
    ASSERT_EQ(visible.size(), 1u);
    EXPECT_EQ(visible.front().id, 101);
    EXPECT_EQ(visible.front().name, "A");
    EXPECT_EQ(visible.front().deliveryFee, 20);
    EXPECT_EQ(visible.front().rating, 45);
}

TEST(RestaurantDataTest, PagesTrackTheHw5WorkedExample) {
    RestaurantData data({{101, "A", 20, 42}, {102, "B", 50, 48},
                         {103, "C", 30, 45}, {104, "D", 10, 45}});
    RestaurantList table(data, 2);

    data.setMaxDeliveryFee(20);
    data.setSortMode(SortMode::DeliveryFeeAscending);
    EXPECT_EQ(table.getCurrentPage(), 1);
    EXPECT_EQ(table.getTotalPages(), 1);
    EXPECT_EQ(ids(table.getCurrentItems()), (std::vector<int>{104, 101}));

    ASSERT_TRUE(data.updateRestaurant(102, 15, 48));
    EXPECT_EQ(table.getTotalPages(), 2);
    EXPECT_EQ(ids(table.getCurrentItems()), (std::vector<int>{104, 102}));
    table.nextPage();
    EXPECT_EQ(table.getCurrentPage(), 2);
    EXPECT_EQ(ids(table.getCurrentItems()), (std::vector<int>{101}));

    ASSERT_TRUE(data.updateRestaurant(104, 50, 45));
    EXPECT_EQ(table.getTotalPages(), 1);
    EXPECT_EQ(table.getCurrentPage(), 1);
    EXPECT_EQ(ids(table.getCurrentItems()), (std::vector<int>{102, 101}));
}

}  // namespace
