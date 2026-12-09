#include "Order/OrderCode.h"

#include <cctype>

namespace {

struct Token {
    std::string text;
    bool commaAfter = false;  // so a note keeps its commas: "#no ice, less sugar"
};

std::vector<Token> tokenize(std::string_view line) {
    std::vector<Token> tokens;
    std::string text;
    for (char c : line) {
        if (c == ',' || std::isspace(static_cast<unsigned char>(c))) {
            if (!text.empty()) tokens.push_back(Token{text, false});
            text.clear();
            if (c == ',' && !tokens.empty()) tokens.back().commaAfter = true;
        } else {
            text += c;
        }
    }
    if (!text.empty()) tokens.push_back(Token{text, false});
    return tokens;
}

enum class ItemParse { NotItem, Ok, Bad };

// Reads "A1", "A1x2" or "A1*2". On Bad, error says why.
ItemParse parseItem(const std::string& token, OrderRequest& request, std::string& error) {
    std::size_t i = 0;
    while (i < token.size() && std::isalpha(static_cast<unsigned char>(token[i]))) ++i;
    const std::size_t letters = i;
    while (i < token.size() && std::isdigit(static_cast<unsigned char>(token[i]))) ++i;
    if (letters == 0 || i == letters) return ItemParse::NotItem;

    const std::string code = token.substr(0, i);
    if (!isItemCode(code)) {
        error = "Item code is too long";
        return ItemParse::Bad;
    }
    int quantity = 1;
    if (i < token.size()) {
        const char mark = token[i];
        if (mark != 'x' && mark != 'X' && mark != '*') return ItemParse::NotItem;
        const std::string digits = token.substr(i + 1);
        bool allDigits = !digits.empty() && digits.size() <= 2;
        for (char c : digits) allDigits = allDigits && std::isdigit(static_cast<unsigned char>(c));
        if (!allDigits) {
            error = "Quantity must be a number 1-99";
            return ItemParse::Bad;
        }
        quantity = std::stoi(digits);
        if (quantity < 1) {
            error = "Quantity must be a number 1-99";
            return ItemParse::Bad;
        }
    }
    request = OrderRequest{normalizeItemCode(code), quantity, ""};
    return ItemParse::Ok;
}

void addNote(OrderParseResult& result, const std::string& token, const std::string& note) {
    if (note.empty()) {
        result.errors.push_back({token, "Write the note after #, like #no ice"});
    } else if (result.requests.empty()) {
        result.errors.push_back({token, "A note must come after an item, like A1 #no ice"});
    } else {
        std::string& existing = result.requests.back().note;
        existing = existing.empty() ? note : existing + "; " + note;
    }
}

}  // namespace

OrderParseResult parseOrderCode(std::string_view line) {
    OrderParseResult result;
    const auto tokens = tokenize(line);
    for (std::size_t i = 0; i < tokens.size(); ++i) {
        const std::string& token = tokens[i].text;
        if (token.front() == '#') {
            // A note ends at the next item or note marker. Keep commas between
            // its words.
            std::string note = token.substr(1);
            bool comma = tokens[i].commaAfter;
            while (i + 1 < tokens.size()) {
                const auto& next = tokens[i + 1];
                if (next.text.front() == '#') break;
                OrderRequest ignored;
                std::string ignoredError;
                if (parseItem(next.text, ignored, ignoredError) == ItemParse::Ok) break;
                if (!note.empty()) note += comma ? ", " : " ";
                note += next.text;
                comma = next.commaAfter;
                ++i;
            }
            addNote(result, token, note);
            continue;
        }
        OrderRequest request;
        std::string error;
        switch (parseItem(token, request, error)) {
            case ItemParse::Ok: result.requests.push_back(request); break;
            case ItemParse::Bad: result.errors.push_back({token, error}); break;
            case ItemParse::NotItem: result.errors.push_back({token, "Not an item code"}); break;
        }
    }
    return result;
}

std::optional<std::string> suggestItemCode(const Menu& menu, std::string_view unknownCode) {
    (void)menu;
    (void)unknownCode;
    return std::nullopt;
}
