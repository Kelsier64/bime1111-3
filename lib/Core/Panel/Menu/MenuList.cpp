#include "Panel/Menu/MenuList.h"
#include "Util/TextWidth.h"

#include <algorithm>
#include <string>
#include <utility>

namespace {

constexpr std::size_t kMenuRows = 10;

std::string tagsFor(const MenuItem& item) {
    std::string tags;
    for (const auto& tag : item.tags) tags += " [" + text::singleLine(tag) + "]";
    return tags;
}

std::vector<std::string> itemRows(const MenuItem& item, bool color) {
    const int codeWidth = std::max(4, text::displayWidth(item.code));
    const std::string price = item.soldOut ? "sold out" : ui::formatPrice(item.price);
    const int priceWidth = std::max(8, text::displayWidth(price));
    const int nameWidth = kMenuContentWidth - codeWidth - priceWidth - 2;
    const std::string tags = tagsFor(item);
    const std::string name = text::singleLine(item.name);
    const bool tagsFit = text::displayWidth(name + tags) <= nameWidth;
    auto itemLabel = ui::styled(ui::clip(name, nameWidth),
                                item.soldOut ? ui::Style::Dim : ui::Style::Plain, color);
    if (tagsFit) itemLabel += ui::styled(tags, ui::Style::Warning, color);
    const int gap = nameWidth - text::displayWidth(itemLabel);
    const auto code = ui::styled(text::padRight(item.code, codeWidth),
                                 item.soldOut ? ui::Style::Dim : ui::Style::Bold, color);
    const auto amount = ui::styled(text::padLeft(price, priceWidth),
                                   item.soldOut ? ui::Style::Dim : ui::Style::Bold, color);
    std::vector<std::string> rows{code + " " + itemLabel +
                                 std::string(static_cast<std::size_t>(gap + 1), ' ') + amount};
    if (!tagsFit && !tags.empty()) {
        rows.push_back(std::string(static_cast<std::size_t>(codeWidth), ' ') +
                       ui::styled(ui::clip(tags, kMenuContentWidth - codeWidth),
                                  ui::Style::Warning, color));
    }
    return rows;
}

std::string amountRow(std::string_view label, std::string_view amount, int width, bool color) {
    const int gap = width - text::displayWidth(label) - text::displayWidth(amount);
    return std::string(label) + std::string(static_cast<std::size_t>(gap), ' ') +
           ui::styled(amount, ui::Style::Bold, color);
}

std::vector<std::string> orderRows(const std::vector<CartLine>& lines, int width, bool color) {
    std::vector<std::string> rows;
    for (const auto& line : lines) {
        const std::string prefix = std::to_string(line.quantity) + ui::kTimes;
        const std::string amount = ui::formatPrice(line.subtotal());
        const int nameWidth = width - text::displayWidth(prefix) - text::displayWidth(amount) - 2;
        const auto name = ui::wrap(line.name, nameWidth);
        const std::string indent(static_cast<std::size_t>(text::displayWidth(prefix)), ' ');
        rows.push_back(amountRow(prefix + name.front(), amount, width, color));
        for (std::size_t i = 1; i < name.size(); ++i) rows.push_back(indent + name[i]);
        if (!line.note.empty()) {
            for (const auto& note : ui::wrap("Note: " + line.note, width - 2))
                rows.push_back("  " + ui::styled(note, ui::Style::Dim, color));
        }
    }
    return rows;
}

}  // namespace

std::vector<std::vector<std::string>> MenuList::pages() const {
    std::vector<std::vector<std::string>> result(1);
    if (menu_.empty()) result.back().push_back("This restaurant has no menu yet.");
    for (const auto& category : menu_.categories()) {
        const auto heading = ui::styled(ui::clip(category.empty() ? "Items" : category,
                                                 kMenuContentWidth), ui::Style::Bold, color_);
        bool needsHeading = true;
        for (const auto& item : menu_.items()) {
            if (item.category != category) continue;
            auto rows = itemRows(item, color_);
            if (result.back().size() + rows.size() + (needsHeading ? 1 : 0) > kMenuRows) {
                result.emplace_back();
                needsHeading = true;
            }
            auto& page = result.back();
            if (needsHeading) page.push_back(heading);
            for (auto& row : rows) page.push_back(std::move(row));
            needsHeading = false;
        }
    }
    return result;
}

bool MenuList::turnPage(bool forward) {
    const auto last = pages().size() - 1;
    page_ = std::min(page_, last);
    if (forward && page_ < last) {
        ++page_;
    } else if (!forward && page_ > 0) {
        --page_;
    } else {
        return false;
    }
    return true;
}

void MenuList::render(std::ostream& out) const {
    const auto all = pages();
    const auto current = std::min(page_, all.size() - 1);
    std::string heading = "Menu";
    if (all.size() > 1)
        heading += "  " + std::to_string(current + 1) + " / " + std::to_string(all.size());
    out << ui::styled(heading, ui::Style::Bold, color_) << "\n\n";
    for (const auto& row : all[current]) out << row << '\n';
}

void CartView::render(std::ostream& out) const {
    const int count = cart_.itemCount();
    out << amountRow(ui::styled("Your cart", ui::Style::Bold, color_),
                     std::to_string(count) + (count == 1 ? " item" : " items"), kCartContentWidth, color_)
        << '\n';
    out << amountRow("Total", ui::formatPrice(cart_.total()), kCartContentWidth, color_) << "\n\n";
    if (cart_.empty()) out << ui::styled("Your cart is empty.", ui::Style::Dim, color_) << '\n';
    for (const auto& row : orderRows(cart_.lines(), kCartContentWidth, color_)) out << row << '\n';
}

void ReceiptView::render(std::ostream& out) const {
    std::string order = std::to_string(receipt_.number);
    if (order.size() < 3) order.insert(0, 3 - order.size(), '0');
    ui::rule(out, ui::Rule::Middle);
    ui::row(out, ui::styled("Order #" + order, ui::Style::Bold, color_));
    ui::row(out, "Thank you for ordering!");
    ui::rule(out, ui::Rule::Middle);
    for (const auto& row : orderRows(receipt_.lines, ui::kContentWidth, color_)) ui::row(out, row);
    ui::rule(out, ui::Rule::Middle);
    ui::row(out, amountRow("Total paid", ui::formatPrice(receipt_.total), ui::kContentWidth, color_));
    ui::rule(out, ui::Rule::Bottom);
}
