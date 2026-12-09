#include "Panel/Component/CenteredText.h"
#include "Util/TextWidth.h"
#include <string>

CenteredText::CenteredText(const std::string& text) : text_(text) {}

void CenteredText::render(std::ostream& out) const {
    // HW5 used text_.size(); the final project counts terminal columns instead,
    // so Chinese names are centered too. ASCII text gives the same result.
    const int pad = kInnerWidth - text::displayWidth(text_);
    out << '|';
    if (pad > 0) {
        out << std::string(static_cast<std::size_t>(pad / 2), ' ') << text_
            << std::string(static_cast<std::size_t>(pad - pad / 2), ' ');
    } else {
        out << text_;
    }
    out << "|\n";
}
