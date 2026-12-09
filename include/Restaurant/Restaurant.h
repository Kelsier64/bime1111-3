/**
 * @file Restaurant.h
 * @brief The Restaurant record.
 *
 * Source: the course HW5 skeleton (see docs/HW5-README.md). Plain data, so no .cpp file.
 */
#ifndef FOODPANDA_RESTAURANT_RESTAURANT_H
#define FOODPANDA_RESTAURANT_RESTAURANT_H
#include <string>

/**
 * @brief One restaurant.
 */
struct Restaurant {
    int id;                     ///< Positive, unique ID.
    std::string name;           ///< Preserved exactly; no length restriction.
    int deliveryFee;            ///< Delivery fee, >= 0.
    int rating;                 ///< 0..50, representing 0.0..5.0 stars.
};

#endif
