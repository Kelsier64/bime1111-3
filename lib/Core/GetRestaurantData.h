/**
 * @file GetRestaurantData.h
 * @brief Reads the restaurant data file.
 *
 * Source: the course HW5 skeleton (see docs/HW5-README.md), implemented in GetRestaurantData.cpp.
 */
#ifndef FOODPANDA_GETRESTAURANTDATA_H
#define FOODPANDA_GETRESTAURANTDATA_H
#include "Restaurant/Restaurant.h"
#include <string>
#include <vector>

/**
 * @brief Reads restaurants from a CSV file.
 *
 * The first line is a header ("id,name,deliveryFee,rating") and is skipped.
 * The values are not range-checked here; the RestaurantData constructor does that.
 * @param path The file; the default is relative to the FoodPanda/ folder (run the
 *             program from there).
 * @return The restaurants, in file order.
 * @throws std::runtime_error if the file cannot be opened or a line is malformed.
 */
std::vector<Restaurant> getRestaurantData(const std::string& path = "data/restaurants.csv");

#endif
