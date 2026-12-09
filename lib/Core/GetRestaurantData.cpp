#include "GetRestaurantData.h"
#include <fstream>
#include <stdexcept>

// The placeholder return and (void) cast only make this skeleton compile.

std::vector<Restaurant> getRestaurantData(const std::string& path) {
    // TODO 15: Read the CSV file at path (see the README for the exact rules):
    // - Throw std::runtime_error if the file cannot be opened.
    // - Skip the first (header) line. Remove a trailing '\r'; skip empty lines.
    // - Each line is id,name,deliveryFee,rating. The name is everything between
    //   the first comma and the second-to-last comma, so it may contain commas.
    //   If the name starts and ends with '"', remove those two quotes.
    // - id, deliveryFee, and rating must be whole integers; otherwise, or if a
    //   line has fewer than four fields, throw std::runtime_error.
    // - Return the restaurants in file order. Do not range-check the values.
    (void)path;
    return {};
}
