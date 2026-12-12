#pragma once
#include "utils.h"

// Hand categories, weakest to strongest
enum {
    HIGH_CARD, ONE_PAIR, TWO_PAIR, THREE_KIND, STRAIGHT,
    FLUSH, FULL_HOUSE, FOUR_KIND, STRAIGHT_FLUSH
};

// Function calculate score of 5 hands. Take 5 hands, calculate the total score
int calculate5(card_t* hands5);

// Function calculate score from 7 cards: 2 cards + 5 cards >
// Take 7 hangs, generate combinations of 5 hands and calculate the score of each one
// Return the largest score.
int calculate7(card_t* hands5);