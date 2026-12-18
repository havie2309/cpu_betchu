#pragma once
#include "utils.h"

// Hand categories, weakest to strongest
enum {
    HIGH_CARD, ONE_PAIR, TWO_PAIR, THREE_KIND, STRAIGHT,
    FLUSH, FULL_HOUSE, FOUR_KIND, STRAIGHT_FLUSH
};

// Take 5 hands, calculate the total score
int calculate5(card_t* hands5);

// Take 7 hands, return the largest score it can get
int calculate7(card_t* hands5);