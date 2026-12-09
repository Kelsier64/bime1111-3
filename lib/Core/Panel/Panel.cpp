#include "Panel/Panel.h"
#include <stdexcept>
#include <utility>

// Panel owns its children and draws them in order.
// A child may be a component or another Panel; Panel must not care which.
// The placeholder returns and (void) casts only make this skeleton compile.

void Panel::addComponent(std::unique_ptr<Renderable> child) {
    // TODO 3: Throw std::invalid_argument if child is null (nothing changes).
    // Otherwise move child to the end of children_ (std::unique_ptr cannot be copied).
    (void)child;
}

std::size_t Panel::childCount() const {
    // TODO 4: Return the number of direct children.
    return 0;
}

void Panel::render(std::ostream& out) const {
    // TODO 5: Call render(out) on every child, in the order they were added.
    // Do not check the child's type: the virtual call handles components and panels.
    (void)out;
}
