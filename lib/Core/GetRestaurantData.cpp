#include "GetRestaurantData.h"
#include <fstream>
#include <stdexcept>

namespace {
// std::stoi must use the whole field: "4.5", "3abc" and "" are errors.
int parseWholeInt(const std::string& field) {
    std::size_t used = 0;
    int value = 0;
    try {
        value = std::stoi(field, &used);
    } catch (const std::exception&) {
        throw std::runtime_error("Not an integer: '" + field + "'");
    }
    if (used != field.size()) throw std::runtime_error("Not an integer: '" + field + "'");
    return value;
}
}  // namespace

std::vector<Restaurant> getRestaurantData(const std::string& path) {
    std::ifstream file(path);
    if (!file) throw std::runtime_error("Cannot open " + path);

    std::vector<Restaurant> restaurants;
    std::string line;
    if (!std::getline(file, line)) return restaurants;  // empty file; otherwise skip the header
    while (std::getline(file, line)) {
        if (!line.empty() && line.back() == '\r') line.pop_back();
        if (line.empty()) continue;
        // id,name,deliveryFee,rating: the name is everything between the first
        // comma and the second-to-last comma, so it may contain commas.
        const auto first = line.find(',');
        const auto last = line.rfind(',');
        if (first == std::string::npos || last == first)
            throw std::runtime_error("Fewer than four fields: " + line);
        const auto secondLast = line.rfind(',', last - 1);
        if (secondLast == first) throw std::runtime_error("Fewer than four fields: " + line);

        std::string name = line.substr(first + 1, secondLast - first - 1);
        if (name.size() >= 2 && name.front() == '"' && name.back() == '"')
            name = name.substr(1, name.size() - 2);
        restaurants.push_back(Restaurant{
            parseWholeInt(line.substr(0, first)),
            name,
            parseWholeInt(line.substr(secondLast + 1, last - secondLast - 1)),
            parseWholeInt(line.substr(last + 1)),
        });
    }
    return restaurants;
}
