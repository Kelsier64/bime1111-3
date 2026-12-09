#include "Panel/Component/Title.h"
#include "Panel/Component/Border.h"
#include "Panel/Component/CenteredText.h"

// The placeholder (void) cast only makes this skeleton compile.

Title::Title(const std::string& text) : text_(text) {}

void Title::render(std::ostream& out) const {
    // TODO 7: Print the same text as Border(' '), CenteredText(text_), Border('|').
    // Hint: a component may create other components and call their render(out).
    (void)out;
}
