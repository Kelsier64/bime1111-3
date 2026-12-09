#include "Panel/Restaurant/RestaurantList.h"
#include "Panel/Component/Border.h"
#include "Panel/Component/CenteredText.h"
#include <algorithm>
#include <iomanip>
#include <memory>
#include <stdexcept>
#include <string>

#include "Util/TextWidth.h"

// docs/HW5-README.md gives the exact text each component prints.

void TableHeader::render(std::ostream& out) const {
    out << "| " << text::padRight("ID", 10) << " | " << text::padRight("Restaurant", 24)
        << " | " << text::padLeft("Fee", 9) << " | " << text::padLeft("Rating", 6) << " |\n";
}

RestaurantRow::RestaurantRow(const Restaurant& restaurant) : restaurant_(restaurant) {}

void RestaurantRow::render(std::ostream& out) const {
    // HW5 printed the first 24 bytes of the name. The final project cuts at 24
    // terminal columns instead, so a Chinese name is never cut inside a character
    // and the row stays aligned. ASCII names print exactly as in HW5.
    const std::string rating =
        std::to_string(restaurant_.rating / 10) + "." + std::to_string(restaurant_.rating % 10);
    out << "| " << text::padLeft(std::to_string(restaurant_.id), 10) << " | "
        << text::padRight(restaurant_.name, 24) << " | "
        << text::padLeft(std::to_string(restaurant_.deliveryFee), 9) << " | "
        << text::padLeft(rating, 6) << " |\n";
}

// Provided.
RestaurantList::RestaurantList(const RestaurantData& data, int pageSize)
    : data_(data), pageSize_(pageSize) {
    if (pageSize < 1 || pageSize > 8) throw std::invalid_argument("Page size must be 1..8");
}
int RestaurantList::getTotalPages() const {
    const std::size_t count = data_.getFilteredAndSorted().size();
    const std::size_t size = static_cast<std::size_t>(pageSize_);
    const std::size_t pages = (count + size - 1) / size;
    return pages == 0 ? 1 : static_cast<int>(pages);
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
    Panel page;
    page.addComponent(std::make_unique<TableHeader>());
    page.addComponent(std::make_unique<Border>('|'));
    const auto items = getCurrentItems();
    if (items.empty()) {
        page.addComponent(std::make_unique<CenteredText>("No matching restaurants"));
    } else {
        for (const auto& r : items) page.addComponent(std::make_unique<RestaurantRow>(r));
    }
    page.addComponent(std::make_unique<Border>('|'));
    page.addComponent(std::make_unique<CenteredText>(
        "Page " + std::to_string(getCurrentPage()) + " / " + std::to_string(getTotalPages())));
    page.addComponent(std::make_unique<Border>(' '));
    page.render(out);
}
