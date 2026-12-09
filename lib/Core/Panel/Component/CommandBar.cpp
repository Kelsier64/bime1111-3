#include "Panel/Component/CommandBar.h"

CommandBar::CommandBar(const Feedback& feedback, bool color,
                       std::initializer_list<std::string_view> hints, std::string_view prompt)
    : feedback_(feedback), color_(color), hints_(hints), prompt_(prompt) {}

void CommandBar::render(std::ostream& out) const {
    for (const auto hint : hints_) out << "  " << ui::styled(hint, ui::Style::Dim, color_) << '\n';
    for (const auto& line : ui::wrap(feedback_.message, ui::kWidth - 2))
        out << "  " << ui::styled(line, feedback_.style, color_) << '\n';
    out << prompt_;
}
