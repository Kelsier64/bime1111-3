#ifndef FOODPANDA_PANEL_MENU_MENULIST_H
#define FOODPANDA_PANEL_MENU_MENULIST_H

#include "Order/OrderSession.h"
#include "Panel/Component/Terminal.h"
#include "Panel/Panel.h"

#include <cstddef>

inline constexpr int kMenuCellWidth = 47;
inline constexpr int kMenuContentWidth = kMenuCellWidth - 2;
inline constexpr int kCartContentWidth = ui::kWidth - kMenuCellWidth - 5;

/// Renders the rows of one menu page. The surrounding panel adds the frame.
class MenuList : public Renderable {
public:
    MenuList(const Menu& menu, bool color) : menu_(menu), color_(color) {}
    void firstPage() { page_ = 0; }
    bool turnPage(bool forward);
    void render(std::ostream& out) const override;

private:
    std::vector<std::vector<std::string>> pages() const;

    const Menu& menu_;
    bool color_;
    std::size_t page_ = 0;
};

class CartView : public Renderable {
public:
    CartView(const Cart& cart, bool color) : cart_(cart), color_(color) {}
    void render(std::ostream& out) const override;

private:
    const Cart& cart_;
    bool color_;
};

struct Receipt {
    std::string restaurant;
    std::vector<CartLine> lines;
    int total = 0;
    int number = 0;
};

class ReceiptView : public Renderable {
public:
    ReceiptView(const Receipt& receipt, bool color) : receipt_(receipt), color_(color) {}
    void render(std::ostream& out) const override;

private:
    const Receipt& receipt_;
    bool color_;
};

#endif
