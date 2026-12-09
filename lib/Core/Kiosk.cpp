#include "Kiosk.h"
#include "Order/OrderCode.h"
#include "Panel/Menu/MenuList.h"
#include "Qr/QrCode.h"

#include <sstream>
#include <stdexcept>
#include <utility>
#include <vector>

namespace {

std::string firstWord(const std::string& line) {
    std::istringstream input(line);
    std::string word;
    input >> word;
    return word;
}

std::string joinMessages(const std::vector<std::string>& parts) {
    std::string result;
    for (const std::string& part : parts) result += (result.empty() ? "" : " ") + part;
    return result;
}

}  // namespace

Kiosk::Kiosk(DeliveryApp& app, MenuLoader loadMenu) : app_(app), loadMenu_(std::move(loadMenu)) {}

bool Kiosk::handle(const std::string& rawLine) {
    std::string line = rawLine;
    if (!line.empty() && line.back() == '\r') line.pop_back();
    if (firstWord(line).empty()) return true;  // an empty line just redraws
    if (app_.page() == DeliveryApp::Page::Menu) return handleMenuCommand(line);
    return handleRestaurantCommand(line);
}

void Kiosk::run(std::istream& in, std::ostream& out, bool clearScreen) {
    while (true) {
        if (clearScreen) out << "\033[2J\033[H";
        app_.setMessage(message_);
        app_.render(out);
        out << std::flush;
        std::string line;
        if (!std::getline(in, line)) {
            out << '\n';
            return;
        }
        if (!handle(line)) {
            out << "Bye!\n";
            return;
        }
    }
}

// The HW5 commands, as in the HW5 main.cpp, plus `open ID`.
bool Kiosk::handleRestaurantCommand(const std::string& line) {
    RestaurantData& data = app_.data();
    RestaurantList& table = app_.table();
    std::istringstream input(line);
    std::string command, arg, extra;
    input >> command;
    auto end = [&] {
        if (input >> extra) throw std::invalid_argument("Unexpected argument");
    };
    try {
        if (command == "q") {
            end();
            return false;
        }
        if (command == "n") {
            end();
            table.nextPage();
        } else if (command == "p") {
            end();
            table.prevPage();
        } else if (command == "clear") {
            end();
            data.clearFilters();
            table.firstPage();
        } else if (command == "fee" || command == "rating") {
            int value = 0;
            if (!(input >> value)) throw std::invalid_argument("Expected integer");
            end();
            if (command == "fee") data.setMaxDeliveryFee(value);
            else data.setMinRating(value);
            table.firstPage();
        } else if (command == "sort") {
            input >> arg;
            end();
            if (arg == "id") data.setSortMode(SortMode::IdAscending);
            else if (arg == "fee") data.setSortMode(SortMode::DeliveryFeeAscending);
            else if (arg == "rating") data.setSortMode(SortMode::RatingDescending);
            else throw std::invalid_argument("Use id, fee, or rating");
            table.firstPage();
        } else if (command == "update") {
            int id = 0, fee = 0, rating = 0;
            if (!(input >> id >> fee >> rating)) throw std::invalid_argument("Expected ID FEE RATING");
            end();
            if (data.updateRestaurant(id, fee, rating)) {
                table.firstPage();
                message_ = "Updated.";
            } else {
                message_ = "ID not found.";
            }
            return true;
        } else if (command == "open") {
            int id = 0;
            if (!(input >> id)) throw std::invalid_argument("Expected ID");
            end();
            const auto restaurant = data.findById(id);
            if (!restaurant) {
                message_ = "ID not found.";
                return true;
            }
            const Menu menu = loadMenu_(id);
            app_.session().open(*restaurant, menu);
            app_.showPage(DeliveryApp::Page::Menu);
            message_ = menu.empty() ? "This restaurant has no menu yet. Type b to go back."
                                    : "Type item codes to order, like A1x2 B1 #no ice";
            return true;
        } else {
            throw std::invalid_argument("Unknown command");
        }
        message_ = "OK";
    } catch (const std::exception& e) {
        message_ = std::string("Error: ") + e.what();
    }
    return true;
}

bool Kiosk::handleMenuCommand(const std::string& line) {
    OrderSession& session = app_.session();
    const std::string command = firstWord(line);
    std::istringstream input(line);
    std::string word, extra;
    input >> word;
    const bool single = !(input >> extra);
    if (single && command == "q") return false;
    if (single && command == "b") {
        const bool hadItems = !session.cart().empty();
        session.close();
        app_.showPage(DeliveryApp::Page::Restaurants);
        message_ = hadItems ? "Cart cleared. Back to restaurants." : "Back to restaurants.";
    } else if (single && command == "u") {
        message_ = session.cart().undo() ? "Removed the last item." : "Error: Nothing to undo";
    } else if (single && command == "pay") {
        if (session.cart().empty()) {
            message_ = "Error: The cart is empty";
        } else {
            const int items = session.cart().itemCount();
            const int total = session.cart().total();
            const int number = session.placeOrder();
            std::string padded = std::to_string(number);
            while (padded.size() < 3) padded = "0" + padded;
            message_ = "Order #" + padded + " placed: " + std::to_string(items) +
                       (items == 1 ? " item, " : " items, ") + formatPrice(total) + ".";
        }
    } else if (single && command == "qr") {
        try {
            encodeQr(session.restaurant().name);
            message_ = "QR code ready.";
        } catch (const std::logic_error&) {
            message_ = "The phone menu (QR code) is not built yet.";
        }
    } else {
        addOrderLine(line);
    }
    return true;
}

void Kiosk::addOrderLine(const std::string& line) {
    OrderSession& session = app_.session();
    const OrderParseResult parsed = parseOrderCode(line);
    std::vector<std::string> added;
    std::vector<std::string> problems;
    for (const OrderRequest& request : parsed.requests) {
        const MenuItem* item = session.menu().find(request.code);
        if (!item) {
            std::string problem = "No item " + request.code + ".";
            if (const auto suggestion = suggestItemCode(session.menu(), request.code))
                problem += " Did you mean " + *suggestion + "?";
            problems.push_back(problem);
            continue;
        }
        try {
            session.cart().add(*item, request.quantity, request.note);
            added.push_back(item->name + " x" + std::to_string(request.quantity));
        } catch (const std::invalid_argument& e) {
            problems.push_back(std::string(e.what()) + ".");
        }
    }
    for (const OrderParseError& error : parsed.errors)
        problems.push_back(error.message + ": '" + error.token + "'.");

    std::string message;
    if (!added.empty()) {
        message = "Added:";
        for (std::size_t i = 0; i < added.size(); ++i) message += (i == 0 ? " " : ", ") + added[i];
        message += ".";
    }
    if (!problems.empty()) message += (message.empty() ? "Error: " : " Error: ") + joinMessages(problems);
    message_ = message.empty() ? "Error: Type item codes, like A1x2 B1" : message;
}
