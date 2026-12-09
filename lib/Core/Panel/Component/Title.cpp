#include "Panel/Component/Title.h"
#include "Panel/Component/Terminal.h"
#include "Util/TextWidth.h"

#include <utility>

Title::Title(std::string label, bool color, const std::string* detail)
    : label_(std::move(label)), color_(color), detail_(detail) {}

void Title::render(std::ostream& out) const {
    const std::string caption = " FoodPanda  /  " + label_ +
        (detail_ && !detail_->empty() ? ui::kDot + *detail_ : "");
    ui::rule(out, ui::Rule::Top);
    out << ui::kVertical
        << ui::styled(text::padRight(ui::clip(caption, ui::kWidth - 3), ui::kWidth - 2),
                      ui::Style::Title, color_)
        << ui::kVertical << '\n';
}
