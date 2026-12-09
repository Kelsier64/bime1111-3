#include "Panel/Component/CenteredText.h"
#include <string>

// The README gives the exact text each component must print.
// The placeholder (void) cast only makes this skeleton compile.

CenteredText::CenteredText(const std::string& text) : text_(text) {}

void CenteredText::render(std::ostream& out) const {
    // TODO 6: Print '|', text_ centered in kInnerWidth columns, "|\n".
    // Extra space goes to the right. If text_ is too long, use no padding.
    (void)out;
}
