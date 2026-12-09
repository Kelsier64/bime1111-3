/**
 * @file CommandBar.h
 * @brief The CommandBar component.
 *
 * Source: the course HW5 skeleton (see docs/HW5-README.md), implemented in Panel/Component/CommandBar.cpp.
 */
#ifndef FOODPANDA_PANEL_COMPONENT_COMMANDBAR_H
#define FOODPANDA_PANEL_COMPONENT_COMMANDBAR_H
#include "Panel/Panel.h"
#include <string>

/**
 * @brief The command help, the last message, and the input prompt.
 *
 * Unlike the other components, its text does not end with '\n'.
 */
class CommandBar : public Renderable {
public:
    /// @param message The message to show after ">> "; a copy is stored.
    explicit CommandBar(const std::string& message);
    /// @param message The new message; a copy is stored.
    void setMessage(const std::string& message) { message_ = message; }
    /// @param out The stream to write the help, the message, and the prompt to.
    void render(std::ostream& out) const override;
private:
    std::string message_;   ///< The message to show.
};

#endif
