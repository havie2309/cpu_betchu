#include "utils.h"
#include <stdio.h>
#include <time.h>
#include <stdbool.h>
#include <stdlib.h>


card_t* shuffle_cards() {
    srand(time(NULL));
    card_t* cards_deck = malloc(sizeof(card_t)*52);
    for (int i=0; i<52; i++) {
        suit_t random_suit = rand() % SUITS_COUNT;
        rank_t random_rank = rand() % RANKS_COUNT;
        cards_deck[i].suit = random_suit;
        cards_deck[i].rank = random_rank;
    }
    return cards_deck;
}

void clear_cards(card_t* cards_deck) {
    free(cards_deck);
}