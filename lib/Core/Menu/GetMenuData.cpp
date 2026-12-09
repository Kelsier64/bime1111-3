#include "Menu/GetMenuData.h"
#include "Util/Csv.h"

#include <fstream>
#include <stdexcept>
#include <unordered_set>

namespace {

bool parseSoldOut(const std::string& field) {
    if (field.empty() || field == "no" || field == "false" || field == "0") return false;
    if (field == "yes" || field == "true" || field == "1") return true;
    throw std::runtime_error("soldOut must be yes or no: '" + field + "'");
}

std::vector<std::string> parseTags(const std::string& field) {
    std::vector<std::string> tags;
    std::string tag;
    for (char c : field + ";") {
        if (c != ';') {
            tag += c;
        } else if (!tag.empty()) {
            tags.push_back(tag);
            tag.clear();
        }
    }
    return tags;
}

Menu readMenu(std::ifstream& file, const std::string& path) {
    std::vector<MenuItem> items;
    std::unordered_set<std::string> codes;
    std::string line;
    std::getline(file, line);  // header
    int lineNumber = 1;
    while (std::getline(file, line)) {
        ++lineNumber;
        if (!line.empty() && line.back() == '\r') line.pop_back();
        if (line.empty()) continue;
        try {
            const auto fields = csv::splitLine(line);
            if (fields.size() != 6) throw std::runtime_error("expected 6 fields, got " + std::to_string(fields.size()));
            // Use Menu's validation and code normalization for each row.
            const Menu row({{fields[0], fields[1], fields[2], csv::parseInt(fields[3], "price"),
                             parseSoldOut(fields[4]), parseTags(fields[5])}});
            const auto& item = row.items().front();
            if (!codes.insert(item.code).second) {
                throw std::invalid_argument("Duplicate menu code " + item.code);
            }
            items.push_back(item);
        } catch (const std::exception& e) {
            throw std::runtime_error(path + ":" + std::to_string(lineNumber) + ": " + e.what());
        }
    }
    return Menu(items);
}

}  // namespace

std::string menuPathFor(int restaurantId, const std::string& directory) {
    return directory + "/" + std::to_string(restaurantId) + ".csv";
}

Menu getMenuData(const std::string& path) {
    std::ifstream file(path);
    if (!file) throw std::runtime_error("Cannot open " + path);
    return readMenu(file, path);
}

Menu getMenuDataOrEmpty(const std::string& path) {
    std::ifstream file(path);
    if (!file) return Menu{};
    return readMenu(file, path);
}
