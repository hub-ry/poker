#pragma once

#include "card.hpp"

#include <cstddef>
#include <optional>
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
    std::vector<Card> cards_;
};
