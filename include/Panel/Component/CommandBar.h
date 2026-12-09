#ifndef FOODPANDA_PANEL_COMPONENT_COMMANDBAR_H
#define FOODPANDA_PANEL_COMPONENT_COMMANDBAR_H

#include "Panel/Component/Terminal.h"
#include "Panel/Panel.h"

#include <initializer_list>

struct Feedback {
    std::string message;
    ui::Style style = ui::Style::Plain;
};

class CommandBar : public Renderable {
public:
    CommandBar(const Feedback& feedback, bool color, std::initializer_list<std::string_view> hints,
               std::string_view prompt);
    void render(std::ostream& out) const override;

private:
    const Feedback& feedback_;
    bool color_;
    std::vector<std::string_view> hints_;
    std::string_view prompt_;
};

#endif
