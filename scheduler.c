#include "scheduler.h"
#include <pthread.h>
#include <stdbool.h>
#include <stdatomic.h>
#include <stdio.h>
#include <stdlib.h>

#define NUM_WORKER 4
#define MAX_SIMULATIONS 200

atomic_bool stop = false;
int total_tickets = 0;
int tickets[MAX_PLAYERS];
result_t results[MAX_PLAYERS];
static game_state_t* sim_gs;

pthread_t threads[NUM_WORKER];
pthread_mutex_t lock = PTHREAD_MUTEX_INITIALIZER;

    // Get player from game state
    // Take the players that are bots
    // Take bots difficulty
    // Assign ticket
    // return array (id, tickets)
void ticket_distributor(game_state_t* gs) {
    total_tickets = 0;
    sim_gs = gs;
    for (int i = 0; i < MAX_PLAYERS; i++) {
        player_t player = gs->players[i];
        tickets[i] = 0;
        // Clear the results from the last round
        results[i] = (result_t){0, 0, 0};
        // Skip human
        if (player.is_human) {
            continue;
        }
        player.bot->result_from_simulation = &results[i];
        if (gs->hand->seats[i].status != SEAT_ACTIVE) {
            continue;
        }
        // Assign tickets based on difficulty
        tickets[i] = player.bot->difficulty;
        total_tickets += tickets[i];
    }
}

// Calculate the winner with calculate 7 on every players
static result_t whoWins(card_t cards[][7], int bot, game_state_t* gs) {
    int score = calculate7(cards[bot]);
    bool tie = false;
    for (int i = 0; i < MAX_PLAYERS; i++) {
        int status = gs->hand->seats[i].status;
        if (i == bot || status == SEAT_FOLDED || status == SEAT_EMPTY) {
            continue;
        }
        int other_score = calculate7(cards[i]);
        // Bot loses
        if (other_score > score) {
            return (result_t){0, 0, 1};
        }
        if (other_score == score) {
            tie = true;
        }
    }
    // Bot ties
    if (tie) {
        return (result_t){0, 1, 1};
    }
    // Bot wins
    return (result_t){1, 0, 1};
}

static card_t random_card(bool used[][15]) {
    card_t card;
    do {
        card.suit = rand() % 4;
        card.rank = rand() % 13 + 2;
    } while (used[card.suit][card.rank]);
    used[card.suit][card.rank] = true;
    return card;
}

static void generate_cards(card_t cards[][7], int bot, game_state_t* gs) {
    hand_t* hand = gs->hand;
    bool used[4][15] = {false};
    int flipped[] = {0, 3, 4, 5, 5};
    int n = flipped[hand->round_status];
    // Get bot cards and community cards
    for (int i = 0; i < 7; i++) {
        if (i < 2) {
            cards[bot][i] = hand->seats[bot].cards[i];
        } else if (i < n + 2) {
            cards[bot][i] = hand->shared_cards[i - 2];
        } else {
            cards[bot][i] = random_card(used);
        }
        card_t card = cards[bot][i];
        used[card.suit][card.rank] = true;
    }
    // Gen other player cards
    for (int i = 0; i < MAX_PLAYERS; i++) {
        if (i == bot) {
            continue;
        }
        cards[i][0] = random_card(used);
        cards[i][1] = random_card(used);
        // Take community cards
        for (int j = 2; j < 7; j++) {
            cards[i][j] = cards[bot][j];
        }
    }
}

void* worker(void* arg) {
    (void)arg;
    game_state_t* gs = sim_gs;
    card_t cards[MAX_PLAYERS][7];
    // No bot to simulate for
    if (total_tickets == 0) {
        return NULL;
    }
    // Each worker does its part: 100 / 4 = 25
    for (int n = 0; n < MAX_SIMULATIONS / NUM_WORKER; n++) {
        // Pick random ticket
        int ticket = rand() % total_tickets;
        int sum = 0;
        // Find the bot that owns the winning ticket
        for (int i = 0; i < MAX_PLAYERS; i++) {
            sum += tickets[i];
            if (ticket < sum) {
                generate_cards(cards, i, gs);
                result_t outcome = whoWins(cards, i, gs);
                // Update simulation results
                pthread_mutex_lock(&lock);
                results[i].wins += outcome.wins;
                results[i].tie += outcome.tie;
                results[i].total++;

                pthread_mutex_unlock(&lock);
                break;
            }
        }
    }
    return NULL;
}


void start_simulation() {
    atomic_store(&stop, false);
    for (int i=0; i<NUM_WORKER; i++) {
        pthread_t id;
        // NEED TO ADD ARGUMENTS FOR WORKER
        if (pthread_create(&id, NULL, worker, NULL) != 0) {
            perror("pthread_create");
            return;
        }
        threads[i] = id;
    }
}


void end_simulation() {
    atomic_store(&stop, true);
    for (int i = 0; i < NUM_WORKER; i++) {
        pthread_join(threads[i], NULL);     
    }
}
