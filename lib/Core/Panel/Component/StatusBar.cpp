#include "Panel/Component/StatusBar.h"
#include "Panel/Component/Terminal.h"

#include <string>

void StatusBar::render(std::ostream& out) const {
    std::string filters;
    const int maxFee = data_.getMaxDeliveryFee();
    const int minRating = data_.getMinRating();
    if (maxFee >= 0) filters += "Max fee " + ui::formatPrice(maxFee);
    if (minRating >= 0) {
        if (!filters.empty()) filters += ui::kDot;
        filters += "Rating \xE2\x89\xA5 " + ui::formatRating(minRating);
    }
    if (filters.empty()) filters = "none";
    if (data_.getSortMode() == SortMode::DeliveryFeeAscending)
        filters += std::string(ui::kDot) + "Sorted by fee";
    if (data_.getSortMode() == SortMode::RatingDescending)
        filters += std::string(ui::kDot) + "Sorted by rating";

    ui::rule(out, ui::Rule::Middle);
    ui::row(out, "Filters: " + filters);
}
