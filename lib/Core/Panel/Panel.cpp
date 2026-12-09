#include "Panel/Panel.h"
#include <stdexcept>
#include <utility>

// Panel owns its children and draws them in order.
// A child may be a component or another Panel; Panel must not care which.

void Panel::addComponent(std::unique_ptr<Renderable> child) {
    if (!child) throw std::invalid_argument("Panel child must not be null");
    children_.push_back(std::move(child));
}

std::size_t Panel::childCount() const {
    return children_.size();
}

void Panel::render(std::ostream& out) const {
    for (const auto& child : children_) child->render(out);
}
