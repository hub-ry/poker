#include <algorithm>
#include <iostream>
#include <vector>
#include <random>

enum class Suit {
  Clubs, Diamonds, Hearts, Spades
};

enum class Rank {
  Two = 2, Three, Four, Five, Six, Seven,
  Eight, Nine, Ten, Jack, Queen, King, Ace
};

struct Card {
  Rank rank;
  Suit suit;
};

struct Player {
    std::vector<Card> hand;
    int chips;
    bool folded = false;
};

std::vector<Card> init_deck() {
  std::vector<Card> deck;
  for (int suit = 0; suit < 4; ++suit) {
    for (int rank = 2; rank <= 14; ++rank) {
      deck.push_back(Card{static_cast<Rank>(rank),static_cast<Suit>(suit)});
    }
  }
  return deck;
}

void bet(std::vector<Player>&players, int&player_idx, int bet, int&pot) {

    bet = std::min(bet, (players[player_idx].chips));
    players[player_idx].chips -= bet;
    std::cout << "Player " << player_idx << " bets " << bet << "\n";
    pot += bet;
    std::cout << "pot: " << pot << "\n";
}

int blinds(std::vector<Player>&players, int& button_idx, int&pot, const int&sb_val, const int&bb_val) {
   int sb_idx = (button_idx + 1) % players.size();
   while (players[sb_idx].chips <= 0) {
       sb_idx = (sb_idx + 1) % players.size();
   }
   int bb_idx = (sb_idx + 1) % players.size();
   while (players[bb_idx].chips <= 0) {
       bb_idx = (bb_idx + 1) % players.size();
   }

   bet(players, sb_idx, sb_val, pot);
   bet(players, bb_idx, bb_val, pot);

   return bb_idx;
}

void shuffle_cards(std::vector<Card>&deck) {
    /* pseudorandom number generator named rng, init with a seed from random_device */
    std::mt19937 rng(std::random_device{}());
    std::shuffle(deck.begin(), deck.end(), rng);
}

void distribute(std::vector<Card>&deck, std::vector<Player>&players, int cards_per_player) {
    size_t player_count = players.size();
    for (int i = 0; i < cards_per_player; ++i) {
        for (size_t player = 0; player < player_count; ++player) {
            if (players[player].chips > 0) {
                players[player].hand.push_back(deck.back());
                deck.pop_back();
            }
        }
    }
}

int betting_prompt(std::vector<Player>&player, int player_idx) {
    std::cout << "Player " << player_idx << "choose your play\n";
    std::cout << "1. Fold\n2.Check"
}
void play_classic(int player_count) {

    /* define variables associated with a classic gamemode */
    const int cards_per_player = 2;
    const int starting_chips = 1000;
    const int sb_val = 10;
    const int bb_val = 20;
    int pot = 0;

    /* create players, init deck, shuffle and */

    std::vector<Player> players(player_count);
    for (auto& player : players) {
        player.chips = starting_chips;
    }
    std::vector<Card> deck = init_deck();
    int button_idx = players.size() - 1;
    while (true) {
        shuffle_cards(deck);
        int bb_idx = blinds(players, button_idx, pot, sb_val, bb_val);
        distribute(deck, players, cards_per_player);
        /* betting rounds loop */
        while (true) {
            int starter_idx = (bb_idx + 1) % players.size();
            if (players[starter_idx].folded) {
                starter_idx = (starter_idx + 1) % players.size();
                continue;
            }
            int choice = betting_prompt(players, starter_idx);
        }
    }


}
int main() {
   std::cout << "right now we are only offering classic moden\n";

   /* pregame choice selector */
   int player_count;
   while (true) {
       player_count = 0;
       std::cout << "Enter in the number of players that you have: ";
       std::cin >> player_count;

       if (player_count <= 10 && player_count >= 2) {
           break;
       }
       else {
           std::cout << "Invalid Player Count, Try Again";
       }
   }


   /* gamemode switcher and call */

   std::cout << "Starting a classic game with " << player_count << " players\n";
   play_classic(player_count);

   return 0;
}
