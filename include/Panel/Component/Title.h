#ifndef FOODPANDA_PANEL_COMPONENT_TITLE_H
#define FOODPANDA_PANEL_COMPONENT_TITLE_H

#include "Panel/Panel.h"

#include <string>

class Title : public Renderable {
public:
    Title(std::string label, bool color, const std::string* detail = nullptr);
    void render(std::ostream& out) const override;

private:
    std::string label_;
    bool color_;
    const std::string* detail_;
};

#endif
