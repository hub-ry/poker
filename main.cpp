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
    int curr_bet;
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
    players[player_idx].curr_bet += bet;
    std::cout << "Player " << player_idx << " bets " << bet << "\n";
    pot += bet;
    std::cout << "pot: " << pot << "\n";
}

int blinds(std::vector<Player>&players, int& button_idx,
            int&pot, const int&sb_val, const int&bb_val) {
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

void show_cards(std::vector<Player>& players) {

    constexpr const char* ranks[] = {
        "2", "3", "4", "5", "6", "7", "8", "9", "10", "J", "Q", "K", "A"
    };
    constexpr const char* suits[] = {"♣", "♦", "♥", "♠"};
    for (size_t i = 0; i < players.size(); ++i) {
        std::cout << "Player " << i << ": ";
        for (const Card& card : players[i].hand) {
            std::cout << ranks[static_cast<int>(card.rank) - 2] << '/'
            << suits[static_cast<int>(card.suit)] << ' ';
        }
    }
}


int betting_prompt(int player_idx,
                    int to_call) {
    std::cout << "Player " << player_idx << "choose your play\n";
    std::string bet_var;
    bet_var = (to_call == 0) ? "check" : "call";
    int choice;
    while (true) {
        std::cout << "1. Fold\n2. " << bet_var << " for " << to_call << "\n" << "3. Raise\nChoice: \n";
        std::cin >> choice;
        if (choice == 1 || choice == 2 || choice == 3) {
            break;
        }
    }
    return choice;
    /*
    if (choice == 1) {
        players[player_idx].folded = true;
        return;
    }
    else if (choice == 2) {
        bet(players, player_idx, to_call, pot);
    }
    else {
        int player_bet;
        int min_bet = to_call + min_raise_size;
        while (true) {
            std::cout << "You have to bet at least: " << min_bet << "\n";
            std::cin >> player_bet;
            if (player_bet >= min_bet) {
                bet(players, player_idx, player_bet, pot);
                break;
            }
            else {
                std::cout << "try again\n";
            }
        }
    }
    */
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
        int curr_bet = bb_val;
        int min_raise_size = bb_val;
        int starter_idx = (bb_idx + 1) % players.size();
        while (true) {
            if (players[starter_idx].folded) {
                starter_idx = (starter_idx + 1) % players.size();
                continue;
            }
            int to_call = curr_bet - players[starter_idx].curr_bet;
            show_cards(players);
            int choice = betting_prompt(starter_idx, to_call);
            /* 1==fold, 2==check/call 3==raise */
            switch (choice) {
                case 1:
                    players[starter_idx].folded = true;
                    break;

                case 2:
                    bet(players, starter_idx, to_call, pot);
                    break;


                case 3:
                    while (true) {
                        int min_raise = to_call + min_raise_size;
                        std::cout << "min raise is " << min_raise << " \n";
                        std::cout << "What would you like to raise? ";
                        int player_bet;
                        std::cin >> player_bet;
                        if (player_bet >= min_raise && player_bet <= players[starter_idx].chips) {
                            bet(players, starter_idx, player_bet, pot);
                            min_raise_size = players[starter_idx].curr_bet - curr_bet;
                            curr_bet = players[starter_idx].curr_bet;
                            break;
                        }
                        else {
                            std::cout << "Not Valid\n";
                        }
                    }
                    break;
                default:
                    break;
            }
            starter_idx = (starter_idx + 1) % players.size();
        }
    }


}
int main() {
   std::cout << "right now we are only offering classic mode\n";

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
