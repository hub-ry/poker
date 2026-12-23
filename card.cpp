#include "card.hpp"

std::string to_string(Rank rank) {
    static const char* names[] = {
        "?", "?",
        "Two", "Three", "Four", "Five", "Six", "Seven",
        "Eight", "Nine", "Ten", "Jack", "Queen", "King", "Ace"
    };
    return names[static_cast<int>(rank)];
}

std::string to_string(Suit suit) {
}

std::string to_string(const Card& card) {
}

std::ostream& operator<<(std::ostream& os, const Card& card) {
}

bool operator<(const Card& lhs, const Card& rhs) {
}
