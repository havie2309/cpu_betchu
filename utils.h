#pragma once

#define SUITS_COUNT 4
#define RANKS_COUNT 13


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
    CALL
} decision_t;

// Return a deck of shuffled cards
card_t* shuffle_cards();

// Clear card deck
void clear_cards(card_t* cards_deck);