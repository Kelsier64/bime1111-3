/**
 * @file RestaurantData.h
 * @brief SortMode and RestaurantData: the data part of the app.
 *
 * Source: the course HW5 skeleton (see docs/HW5-README.md), implemented in Restaurant/RestaurantData.cpp.
 */
#ifndef FOODPANDA_RESTAURANT_RESTAURANTDATA_H
#define FOODPANDA_RESTAURANT_RESTAURANTDATA_H
#include "Restaurant/Restaurant.h"
#include <optional>
#include <vector>

/**
 * @brief The order of RestaurantData::getFilteredAndSorted().
 */
enum class SortMode {
    IdAscending,            ///< ID ascending.
    DeliveryFeeAscending,   ///< Delivery fee ascending; ties by ID ascending.
    RatingDescending        ///< Rating descending; ties by ID ascending.
};

/**
 * @brief All restaurants with the current filters and sort mode.
 *
 * This is the data part of HW4: filtering, sorting, and updates. It knows
 * nothing about pages or the screen.
 */
class RestaurantData {
public:
    /**
     * @brief Stores a copy of the restaurants.
     * @param restaurants The records; later changes to this vector do not affect the object.
     * @throws std::invalid_argument if an ID is not positive or appears twice, a fee
     *         is negative, or a rating is outside 0..50.
     * @note Starts with both filters disabled and SortMode::IdAscending.
     */
    explicit RestaurantData(const std::vector<Restaurant>& restaurants);

    /**
     * @brief Shows only restaurants whose delivery fee is at most @p fee.
     * @param fee The limit, >= 0 (inclusive).
     * @throws std::invalid_argument if @p fee is negative; nothing changes.
     */
    void setMaxDeliveryFee(int fee);
    /**
     * @brief Shows only restaurants whose rating is at least @p rating.
     * @param rating The limit, 0..50 (inclusive).
     * @throws std::invalid_argument if @p rating is outside 0..50; nothing changes.
     */
    void setMinRating(int rating);
    /**
     * @brief Disables both filters. The sort mode is unchanged.
     */
    void clearFilters();
    /**
     * @brief Changes the order of getFilteredAndSorted(). The filters are unchanged.
     * @param mode One of the three SortMode values.
     * @throws std::invalid_argument for any other value; nothing changes.
     */
    void setSortMode(SortMode mode);
    /**
     * @brief Changes the delivery fee and rating of one restaurant.
     * @param id          The restaurant to change; it may be hidden by a filter.
     * @param deliveryFee The new fee, >= 0.
     * @param rating      The new rating, 0..50.
     * @return true if the restaurant was found and changed; false if no restaurant
     *         has @p id (then nothing changes).
     * @throws std::invalid_argument if @p deliveryFee or @p rating is invalid, even
     *         when @p id does not exist; nothing changes.
     */
    bool updateRestaurant(int id, int deliveryFee, int rating);
    /// @return The fee limit, or -1 if the fee filter is disabled.
    int getMaxDeliveryFee() const { return maxDeliveryFee_; }
    /// @return The rating limit, or -1 if the rating filter is disabled.
    int getMinRating() const { return minRating_; }
    /// @return The current sort mode.
    SortMode getSortMode() const { return sortMode_; }
    /**
     * @brief The restaurants that meet both filters, in the current sort order.
     * @return Copies of the matching records; changing them does not affect the object.
     */
    std::vector<Restaurant> getFilteredAndSorted() const;
    /**
     * @brief Finds one restaurant by ID, whether or not the filters hide it.
     *
     * Added for the final project: `open ID` uses it to show a menu.
     * @return A copy of the restaurant, or std::nullopt if no restaurant has @p id.
     */
    std::optional<Restaurant> findById(int id) const;
private:
    std::vector<Restaurant> restaurants_;          ///< All records, sorted by ID.
    int maxDeliveryFee_ = -1;                      ///< -1: fee filter disabled.
    int minRating_ = -1;                           ///< -1: rating filter disabled.
    SortMode sortMode_ = SortMode::IdAscending;    ///< Order of getFilteredAndSorted().
};

#endif
