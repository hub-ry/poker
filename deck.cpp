#include "deck.hpp"

#include <algorithm>
#include <random>

Deck::Deck() {
    for (int suit = static_cast<int>(Suit::Clubs); suit <= static_cast<int>(Suit::Spades); ++suit) {
        for (int rank = static_cast<int>(Rank::Two); rank <= static_cast<int>(Rank::Ace); ++rank) {
            cards_.push_back(Card{static_cast<Rank>(rank), static_cast<Suit>(suit)});
        }
    }
}

void Deck::shuffle() {
    std::mt19937 rng(std::random_device{}());
    std::shuffle(std::begin(cards_), std::end(cards_), rng);
}

std::optional<Card> Deck::draw() {
    if (cards_.empty()) {
        return std::optional<Card>{};
    }
    Card card = cards_.back();
    cards_.pop_back();
    return card;
}

std::size_t Deck::size() const {
    return cards_.size();
}

bool Deck::empty() const {
    return cards_.empty();
}

void Deck::reset() {
    cards_.clear();
}
