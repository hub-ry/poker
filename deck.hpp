#pragma once

#include "card.hpp"


#include <cstddef> // to get size_t
#include <optional> // if the input is optional, we can use std::optional
#include <vector>

class Deck {
public:
    Deck();

    void shuffle();
    std::optional<Card> draw();
    std::size_t size() const;
    bool empty() const;
    void reset();

private:
    /* we want the deck to stay in control of it's own state */
    std::vector<Card> cards_;
};
