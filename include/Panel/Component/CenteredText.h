/**
 * @file CenteredText.h
 * @brief The CenteredText component.
 *
 * Source: the course HW5 skeleton (see docs/HW5-README.md), implemented in Panel/Component/CenteredText.cpp.
 */
#ifndef FOODPANDA_PANEL_COMPONENT_CENTEREDTEXT_H
#define FOODPANDA_PANEL_COMPONENT_CENTEREDTEXT_H
#include "Panel/Panel.h"
#include <string>

/**
 * @brief One line of text centered between two edges: '|', text, '|', '\n'.
 *
 * The text is centered in kInnerWidth columns. Extra space goes to the right;
 * text that is too long gets no padding.
 */
class CenteredText : public Renderable {
public:
    /// @param text The text to show; a copy is stored.
    explicit CenteredText(const std::string& text);
    /// @param out The stream to write the line to.
    void render(std::ostream& out) const override;
private:
    std::string text_;   ///< The text to show.
};

#endif
