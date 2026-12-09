/**
 * @file Border.h
 * @brief The Border component.
 *
 * Source: the course HW5 skeleton (see docs/HW5-README.md), implemented in Panel/Component/Border.cpp.
 */
#ifndef FOODPANDA_PANEL_COMPONENT_BORDER_H
#define FOODPANDA_PANEL_COMPONENT_BORDER_H
#include "Panel/Panel.h"

/**
 * @brief A horizontal line: edge, kInnerWidth '-' characters, edge, '\n'.
 */
class Border : public Renderable {
public:
    /// @param edge The character at both ends, for example ' ' or '|'.
    explicit Border(char edge);
    /// @param out The stream to write the line to.
    void render(std::ostream& out) const override;
private:
    char edge_;   ///< The character at both ends.
};

#endif
