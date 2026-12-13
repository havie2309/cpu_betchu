#pragma once

#define SUITS_COUNT 4
#define RANKS_COUNT 13
#define RANK_BASE 15 // Ranks run from 2 - 14, so the base is 15
#include <stdbool.h>

typedef enum {
    CLUBS,
    DIAMONDS,
    HEARTS,
    SPADES
} suit_t;

typedef enum {
    TWO = 2,
    THREE,
    FOUR,
    FIVE,
    SIX,
    SEVEN,
    EIGHT,
    NINE,
    TEN,
    JACK,
    QUEEN,
    KING,
    ACE
} rank_t;

typedef struct {
    rank_t rank;
    suit_t suit;
} card_t;

typedef enum {
    FOLD,
    RAISE,
    CHECK,
    CALL,
    INVALID
} decision_t;

typedef struct turn {
    int chip; 
    int pot;
    int to_call;
    double win_prob;
    bool check;
    bool call;
    bool fold;
    bool raise;
} turn_t;
// Return a deck of shuffled cards
card_t* shuffle_cards();

// Clear card deck
void clear_cards(card_t* cards_deck);
