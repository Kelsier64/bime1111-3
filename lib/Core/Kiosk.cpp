#include "Kiosk.h"
#include "Order/OrderCode.h"

#include <algorithm>
#include <cmath>
#include <optional>
#include <sstream>
#include <stdexcept>
#include <utility>
#include <vector>

namespace {

using ui::Style;

bool isInteger(const std::string& token) {
    const std::size_t start = !token.empty() && (token.front() == '+' || token.front() == '-') ? 1 : 0;
    return start < token.size() && token.find_first_not_of("0123456789", start) == std::string::npos;
}

int integer(const std::string& token, const char* hint) {
    if (isInteger(token)) {
        try {
            return std::stoi(token);
        } catch (const std::out_of_range&) {
            // Treat an out-of-range integer as invalid command input.
        }
    }
    throw std::invalid_argument(hint);
}

int minimumRating(const std::string& token) {
    constexpr auto hint = "Enter a rating from 0 to 5 stars, like rating 4.5.";
    if (isInteger(token)) {
        const int value = integer(token, hint);
        if (value >= 0 && value <= 50) return value <= 5 ? value * 10 : value;
    } else {
        const std::size_t start = !token.empty() && token.front() == '+' ? 1 : 0;
        if (token.find('.') != std::string::npos &&
            token.find_first_not_of("0123456789.", start) == std::string::npos) {
            try {
                std::size_t used = 0;
                const double stars = std::stod(token, &used);
                if (used == token.size() && stars >= 0 && stars <= 5)
                    return static_cast<int>(std::lround(stars * 10));
            } catch (const std::invalid_argument&) {
                // The token did not contain a number.
            } catch (const std::out_of_range&) {
                // The token did not fit a double.
            }
        }
    }
    throw std::invalid_argument(hint);
}

std::string join(const std::vector<std::string>& parts, const char* separator) {
    std::string result;
    for (const auto& part : parts) result += (result.empty() ? "" : separator) + part;
    return result;
}

bool oneEditApart(std::string_view shorter, std::string_view longer) {
    if (longer.size() - shorter.size() > 1) return false;
    const auto diff = std::mismatch(shorter.begin(), shorter.end(), longer.begin());
    if (diff.first == shorter.end()) return longer.size() != shorter.size();
    const bool sameLength = shorter.size() == longer.size();
    return std::equal(diff.first + (sameLength ? 1 : 0), shorter.end(), diff.second + 1);
}

std::optional<std::string> nearbyCode(const Menu& menu, std::string_view code) {
    if (const auto suggestion = suggestItemCode(menu, code)) return suggestion;
    // The Order module's suggestion hook is a stub in the current build.
    std::optional<std::string> match;
    for (const auto& item : menu.items()) {
        const std::string_view candidate = item.code;
        if (code.size() <= candidate.size() ? !oneEditApart(code, candidate)
                                            : !oneEditApart(candidate, code)) continue;
        if (match) return std::nullopt;
        match = item.code;
    }
    return match;
}

}  // namespace

Kiosk::Kiosk(DeliveryApp& app, MenuLoader loadMenu) : app_(app), loadMenu_(std::move(loadMenu)) {
    app_.setMessage("Welcome! Enter a restaurant ID to see its menu.");
}

bool Kiosk::handle(const std::string& line) {
    std::istringstream input(line);
    std::string command, extra;
    input >> command;
    const bool single = !(input >> extra);
    if (single && command == "q") return false;

    if (app_.page() == DeliveryApp::Page::Receipt) {
        if (command.empty()) {
            app_.session().close();
            app_.showPage(DeliveryApp::Page::Restaurants);
            app_.setMessage("Ready for a new order.");
        } else {
            app_.setMessage("Press Enter to return to restaurants.", Style::Warning);
        }
    } else if (app_.page() == DeliveryApp::Page::Help) {
        if (command.empty() || (single && command == "b")) {
            app_.showPage(beforeHelp_);
            app_.setMessage("");
        }
    } else if (app_.page() == DeliveryApp::Page::Qr) {
        if (command.empty() || (single && command == "b")) {
            app_.showPage(DeliveryApp::Page::Menu);
        }
    } else if (single && (command == "help" || command == "?")) {
        beforeHelp_ = app_.page();
        app_.showPage(DeliveryApp::Page::Help);
        app_.setMessage("");
    } else if (!command.empty()) {
        if (app_.page() == DeliveryApp::Page::Menu) {
            handleMenuCommand(line, command, single);
        } else {
            handleRestaurantCommand(line);
        }
    }
    return true;
}

void Kiosk::run(std::istream& in, std::ostream& out, bool clearScreen) {
    while (true) {
        if (clearScreen) out << "\x1B[2J\x1B[H";
        app_.render(out);
        out << std::flush;
        std::string line;
        if (!std::getline(in, line)) {
            out << '\n';
            return;
        }
        if (!clearScreen) out << '\n';
        if (!handle(line)) {
            out << "Bye!\n";
            return;
        }
    }
}

void Kiosk::handleRestaurantCommand(const std::string& line) {
    RestaurantData& data = app_.data();
    RestaurantList& table = app_.table();
    std::istringstream input(line);
    std::string command, arg, extra;
    input >> command;
    auto end = [&] {
        if (input >> extra) throw std::invalid_argument("Use help to see how to enter this command.");
    };
    try {
        if (command == "n" || command == "p") {
            end();
            const auto page = table.getCurrentPage();
            if (command == "n") table.nextPage();
            else table.prevPage();
            app_.setMessage(page != table.getCurrentPage() ? "" :
                command == "n" ? "You're on the last page." : "You're on the first page.");
        } else if (command == "clear") {
            end();
            data.clearFilters();
            table.firstPage();
            app_.setMessage("Filters cleared.", Style::Success);
        } else if (command == "fee") {
            input >> arg;
            end();
            const int fee = integer(arg, "Enter a whole-dollar delivery fee, like fee 30.");
            if (fee < 0) throw std::invalid_argument("Enter a delivery fee of $0 or more.");
            data.setMaxDeliveryFee(fee);
            table.firstPage();
            app_.setMessage("Showing delivery fees up to " + ui::formatPrice(fee) + ".", Style::Success);
        } else if (command == "rating") {
            input >> arg;
            end();
            const int rating = minimumRating(arg);
            data.setMinRating(rating);
            table.firstPage();
            app_.setMessage("Showing ratings of " + ui::formatRating(rating) + " stars and above.",
                            Style::Success);
        } else if (command == "sort") {
            input >> arg;
            end();
            if (arg == "id") data.setSortMode(SortMode::IdAscending);
            else if (arg == "fee") data.setSortMode(SortMode::DeliveryFeeAscending);
            else if (arg == "rating") data.setSortMode(SortMode::RatingDescending);
            else throw std::invalid_argument("Choose sort id, sort fee, or sort rating.");
            table.firstPage();
            app_.setMessage("Sorted by " + std::string(arg == "id" ? "restaurant ID" : arg) + ".",
                            Style::Success);
        } else if (command == "update") {
            constexpr auto hint = "Enter update ID FEE RATING, using a whole-number fee and rating.";
            std::string feeArg, ratingArg;
            input >> arg >> feeArg >> ratingArg;
            end();
            const int id = integer(arg, hint);
            const int fee = integer(feeArg, hint);
            const int rating = integer(ratingArg, hint);
            if (fee < 0 || rating < 0 || rating > 50)
                throw std::invalid_argument("Use a fee of $0 or more and a rating from 0 to 50.");
            if (data.updateRestaurant(id, fee, rating)) {
                table.firstPage();
                app_.setMessage("Updated restaurant " + std::to_string(id) + ".", Style::Success);
            } else {
                app_.setMessage("Restaurant " + std::to_string(id) + " was not found.", Style::Error);
            }
        } else if (command == "open" || isInteger(command)) {
            if (command == "open") input >> arg;
            else arg = command;
            end();
            openRestaurant(integer(arg, "Enter a restaurant ID, like open 107."));
        } else {
            throw std::invalid_argument("Unknown command. Type help to see the available commands.");
        }
    } catch (const std::exception& e) {
        app_.setMessage(e.what(), Style::Error);
    }
}

void Kiosk::openRestaurant(int id) {
    const auto restaurant = app_.data().findById(id);
    if (!restaurant) {
        app_.setMessage("Restaurant " + std::to_string(id) + " was not found.", Style::Error);
        return;
    }
    const Menu menu = loadMenu_(id);
    app_.session().open(*restaurant, menu);
    app_.menuList().firstPage();
    app_.showPage(DeliveryApp::Page::Menu);
    if (menu.empty()) {
        app_.setMessage("This restaurant has no menu yet. Type b to go back.", Style::Warning);
    } else {
        app_.setMessage("Choose an item by typing its code.");
    }
}

void Kiosk::handleMenuCommand(const std::string& line, const std::string& command, bool single) {
    OrderSession& session = app_.session();
    if (single && command == "b") {
        const bool hadItems = !session.cart().empty();
        session.close();
        app_.showPage(DeliveryApp::Page::Restaurants);
        app_.setMessage(hadItems ? "Cart cleared. Back to restaurants." : "Back to restaurants.");
    } else if (single && (command == "n" || command == "p")) {
        const bool forward = command == "n";
        app_.setMessage(app_.menuList().turnPage(forward) ? "" :
                        forward ? "You're on the last menu page." : "You're on the first menu page.");
    } else if (single && command == "u") {
        if (session.cart().undo()) app_.setMessage("Undid the last add.", Style::Success);
        else app_.setMessage("There is nothing to undo.", Style::Error);
    } else if (single && command == "pay") {
        if (session.cart().empty()) {
            app_.setMessage("Add an item before checking out.", Style::Error);
        } else {
            app_.checkout();
            app_.setMessage("Your order is confirmed.", Style::Success);
        }
    } else if (single && command == "qr") {
        if (session.menu().empty()) {
            app_.setMessage("There is no menu to show on your phone yet.");
            return;
        }
        try {
            app_.showPhoneMenu();
        } catch (const std::length_error&) {
            app_.setMessage("This menu is too large to show as a QR code on this screen.", Style::Error);
        }
    } else {
        addOrderLine(line);
    }
}

void Kiosk::addOrderLine(const std::string& line) {
    OrderSession& session = app_.session();
    const OrderParseResult parsed = parseOrderCode(line);
    std::vector<std::string> added;
    std::vector<std::string> problems;
    for (const auto& request : parsed.requests) {
        const MenuItem* item = session.menu().find(request.code);
        if (!item) {
            std::string problem = "No item " + request.code + ".";
            if (const auto suggestion = nearbyCode(session.menu(), request.code))
                problem += " Did you mean " + *suggestion + "?";
            problems.push_back(std::move(problem));
            continue;
        }
        try {
            session.cart().add(*item, request.quantity, request.note);
            added.push_back(std::to_string(request.quantity) + ui::kTimes + item->name);
        } catch (const std::invalid_argument& e) {
            problems.push_back(std::string(e.what()) + ".");
        }
    }
    for (const auto& error : parsed.errors)
        problems.push_back(error.message + ": '" + error.token + "'.");

    const std::string additions = added.empty() ? "" : "Added " + join(added, ", ") + ".";
    if (problems.empty() && !added.empty()) {
        app_.setMessage(additions, Style::Success);
    } else if (!problems.empty()) {
        app_.setMessage(added.empty() ? join(problems, " ") : additions + " " + join(problems, " "),
                        added.empty() ? Style::Error : Style::Warning);
    } else {
        app_.setMessage("Type item codes to order, like A1x2 B1.", Style::Error);
    }
}
