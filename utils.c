#include "utils.h"
#include <stdio.h>
#include <time.h>
#include <stdbool.h>
#include <stdlib.h>


card_t* shuffle_cards() {
    srand(time(NULL));
    card_t* cards_deck = malloc(sizeof(card_t)*52);
    bool used[SUITS_COUNT][ACE + 1] = {false};
    // Generate 52 random cards one by one
    for (int i=0; i<52; i++) {
        suit_t random_suit;
        rank_t random_rank;
        do {
            // Repeat until it generates a new card
            random_suit = rand() % SUITS_COUNT;
            random_rank = rand() % RANKS_COUNT + 2;
        } while(used[random_suit][random_rank]);
        used[random_suit][random_rank] = true;
        
        cards_deck[i].suit = random_suit;
        cards_deck[i].rank = random_rank;
    }
    return cards_deck;
}

void clear_cards(card_t* cards_deck) {
    free(cards_deck);
}