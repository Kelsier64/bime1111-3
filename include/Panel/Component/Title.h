/**
 * @file Title.h
 * @brief The Title component.
 *
 * Source: the course HW5 skeleton (see docs/HW5-README.md), implemented in Panel/Component/Title.cpp.
 */
#ifndef FOODPANDA_PANEL_COMPONENT_TITLE_H
#define FOODPANDA_PANEL_COMPONENT_TITLE_H
#include "Panel/Panel.h"
#include <string>

/**
 * @brief The title box at the top of a panel.
 *
 * Three lines: exactly what Border(' '), CenteredText(text), and Border('|') print.
 */
class Title : public Renderable {
public:
    /// @param text The title; a copy is stored.
    explicit Title(const std::string& text);
    /// @param out The stream to write the three lines to.
    void render(std::ostream& out) const override;
private:
    std::string text_;   ///< The title.
};

#endif
