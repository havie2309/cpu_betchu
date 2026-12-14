#include "cal.h"
#include <stdbool.h>
#define RANK_BASE 15 

// Takes in a category and the ranks of the 5 cards, turn that into a single integer score
static int encode(int category, const rank_t ordered_ranks[5]) {
    int score = category;
    for (int i = 0; i < 5; i++) {
        score = score * RANK_BASE + ordered_ranks[i];
    }
    return score;
}

// Detect the categories and sent it into encode, return the encoded value
int calculate5(card_t* hands5) {
    // Count how many cards are of each ranks (2-14)
    int count[RANK_BASE] = {0};
    // Detect flush while reading the hand
    bool flush = true;    
    for (int i = 0; i < 5; i++) {
        count[hands5[i].rank]++;
        if (hands5[i].suit != hands5[0].suit){ 
            // If one card is not the same suit as other, then its not a flush
            flush = false;
        }
    }

    // Order the ranks by: most common to least common, larger score to smaller score, no duplicates
    rank_t ordered_ranks[5] = {0};
    int distinct_ranks = 0;
    for (int num = 4; num >= 1; num--) {
        for (int r = ACE; r >= TWO; r--) {
            if (count[r] == num){
                ordered_ranks[distinct_ranks] = r;
                distinct_ranks++;
            }
        }
    }

    // Detect straight. Wheel is A-2-3-4-5
    bool wheel = (distinct_ranks == 5) && (ordered_ranks[0] == ACE) && (ordered_ranks[1] == FIVE);
    bool straight = distinct_ranks == 5 && (ordered_ranks[0] - ordered_ranks[4] == 4 || wheel);

    if (straight) {
        rank_t tie_breaker[5] = {wheel ? FIVE : ordered_ranks[0], 0, 0, 0, 0};
        return encode(flush ? STRAIGHT_FLUSH : STRAIGHT, tie_breaker);
    }
    if (flush) return encode(FLUSH, ordered_ranks);

    // Determine other hand categories if its not flush or straight
    int top = count[ordered_ranks[0]];
    int second = 0;
    if(distinct_ranks > 1) {
        second = count[ordered_ranks[1]];
    }
    
    int category;
    if (top == 4) {
        category = FOUR_KIND;
    } else if (top == 3 && second == 2) {  
        category = FULL_HOUSE;
    } else if (top == 3) {                 
        category = THREE_KIND;
    } else if (top == 2 && second == 2) {  
        category = TWO_PAIR;
    } else if (top == 2) {                 
        category = ONE_PAIR;
    } else {                               
        category = HIGH_CARD;
    }

    return encode(category, ordered_ranks);
}

int calculate7(card_t* hands7) {
    // Drop card i and j in each iteration
    int best = 0;
    for (int i = 0; i < 7; i++) {
        for (int j = i + 1; j < 7; j++) {
            card_t five[5];
            int current = 0;
            // Copy the remaining cards into the five hands
            for (int index = 0; index < 7; index++) {
                if (index != i && index != j) {
                    five[current] = hands7[index];
                    current++;
                }
            }

            int score = calculate5(five);
            if (score > best) {
                best = score;
            }
        }
    }
    return best;
}