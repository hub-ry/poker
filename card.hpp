#pragma once

#include <string>

enum class Rank {
    Two = 2,
    Three,
    Four,
    Five,
    Six,
    Seven,
    Eight,
    Nine,
    Ten,
    Jack,
    Queen,
    King,
    Ace
};

enum class Suit {
    Clubs,
    Diamonds,
    Hearts,
    Spades
};

struct Card {
    Rank rank;
    Suit suit;
};

/* Functions to pass in rank and get the string back */
std::string to_string(Rank rank);
std::string to_string(Suit suit);
std::string to_string(const Card& card);

/* when someone puts a card in cout, we should print it nicely */
std::ostream& operator<<(std::ostream& os, const Card& card);

/* overleading, teach it how to compare cards */
bool operator<(const Card& lhs, const Card& rhs);
