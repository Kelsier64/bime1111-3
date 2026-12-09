#include "Panel/Menu/MenuList.h"
#include "Panel/Component/Border.h"
#include "Panel/Component/CenteredText.h"
#include "Panel/Component/Title.h"
#include "Util/TextWidth.h"

namespace {

constexpr int kCodeWidth = 4;
constexpr int kPriceWidth = 8;
// "| " + code + " | " + item + " | " + price + " |" is kInnerWidth + 2 columns.
constexpr int kItemWidth = kInnerWidth - kCodeWidth - kPriceWidth - 8;
// "| " + left + right + " |" for full-width rows.
constexpr int kRowWidth = kInnerWidth - 2;
constexpr int kAmountWidth = 12;

void printRow(std::ostream& out, const std::string& code, const std::string& item, const std::string& price) {
    out << "| " << text::padRight(code, kCodeWidth) << " | " << text::padRight(item, kItemWidth) << " | "
        << text::padLeft(price, kPriceWidth) << " |\n";
}

void printWideRow(std::ostream& out, const std::string& left, const std::string& right = "") {
    out << "| " << text::padRight(left, kRowWidth - kAmountWidth) << text::padLeft(right, kAmountWidth) << " |\n";
}

std::string itemLabel(const MenuItem& item) {
    std::string label = item.name;
    if (!item.tags.empty()) {
        label += " (";
        for (std::size_t i = 0; i < item.tags.size(); ++i) label += (i == 0 ? "" : ", ") + item.tags[i];
        label += ")";
    }
    return label;
}

}  // namespace

std::string formatPrice(int amount) {
    return "$" + std::to_string(amount);
}

MenuTitle::MenuTitle(const OrderSession& session) : session_(session) {}

void MenuTitle::render(std::ostream& out) const {
    Title(session_.restaurant().name).render(out);
}

MenuList::MenuList(const OrderSession& session) : session_(session) {}

void MenuList::render(std::ostream& out) const {
    const Menu& menu = session_.menu();
    printRow(out, "Code", "Item", "Price");
    Border('|').render(out);
    if (menu.empty()) {
        CenteredText("This restaurant has no menu yet").render(out);
    }
    for (const std::string& category : menu.categories()) {
        printWideRow(out, "[" + category + "]");
        for (const MenuItem& item : menu.items()) {
            if (item.category != category) continue;
            printRow(out, item.code, itemLabel(item), item.soldOut ? "sold out" : formatPrice(item.price));
        }
    }
    Border('|').render(out);
}

CartView::CartView(const OrderSession& session) : session_(session) {}

void CartView::render(std::ostream& out) const {
    const Cart& cart = session_.cart();
    const int count = cart.itemCount();
    printWideRow(out, "Cart", std::to_string(count) + (count == 1 ? " item" : " items"));
    if (cart.empty()) printWideRow(out, "  (empty)");
    for (const CartLine& line : cart.lines()) {
        printWideRow(out, "  " + line.name + " x" + std::to_string(line.quantity), formatPrice(line.subtotal()));
        if (!line.note.empty()) printWideRow(out, "    note: " + line.note);
    }
    printWideRow(out, "  Total", formatPrice(cart.total()));
    Border(' ').render(out);
}

MenuCommandBar::MenuCommandBar(const std::string& message) : message_(message) {}

void MenuCommandBar::render(std::ostream& out) const {
    out << "\n[A1x2 B1 #note] order    [u] undo last    [pay] check out\n"
           "[qr] menu on phone    [b] back to restaurants    [q] quit\n"
        << ">> " << message_ << "\n\norder> ";
}
