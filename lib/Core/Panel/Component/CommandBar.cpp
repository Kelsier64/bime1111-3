#include "Panel/Component/CommandBar.h"

CommandBar::CommandBar(const std::string& message) : message_(message) {}

void CommandBar::render(std::ostream& out) const {
    // The first three lines are the HW5 help; the fourth line is new in the final project.
    out << "\n[n] next page    [p] previous page    [q] quit\n"
           "[fee N] max fee    [rating N] min rating    [clear] reset filters\n"
           "[sort id/fee/rating] sort    [update ID FEE RATING] update restaurant\n"
           "[open ID] see the menu and order\n"
        << ">> " << message_ << "\n\ncommand> ";
}
