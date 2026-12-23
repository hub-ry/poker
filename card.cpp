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
    static const char* names[] = {
        "Clubs", "Diamonds", "Hearts", "Spades"
    };
    return names[static_cast<int>(suit)];
}

std::string to_string(const Card& card) {
    to_string(card.rank) + " of " + to_string(card.suit);
}

std::ostream& operator<<(std::ostream& os, const Card& card) {
    os << to_string(card);
    return os;
}

bool operator<(const Card& lhs, const Card& rhs) {
    return lhs.rank < rhs.rank;
}
