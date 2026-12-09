#include "DeliveryApp.h"
#include "GetRestaurantData.h"
#include "Kiosk.h"
#include "Menu/GetMenuData.h"

#include <iostream>
#include <stdexcept>
#include <string>

// Run from the project folder so data/restaurants.csv and data/menus/ are found.
// --no-clear keeps every screen on the terminal (useful with piped input).
int main(int argc, char* argv[]) {
    bool clearScreen = true;
    for (int i = 1; i < argc; ++i) {
        const std::string arg = argv[i];
        if (arg == "--no-clear") {
            clearScreen = false;
        } else {
            std::cerr << "Usage: main [--no-clear]\n";
            return 2;
        }
    }
    try {
        DeliveryApp app(getRestaurantData(), 5);
        Kiosk kiosk(app, [](int id) { return getMenuDataOrEmpty(menuPathFor(id)); });
        kiosk.run(std::cin, std::cout, clearScreen);
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << '\n';
        return 1;
    }
    return 0;
}
