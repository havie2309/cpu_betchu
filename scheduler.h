#pragma once
#include "cal.h"
#include "bots.h"
#include "player.h"
#include "engine.h"
#include <pthread.h>
#include "engine.h"


typedef struct ticket {
    player_t* player;
    int tickets;
} ticket_t;

typedef struct thread {
    int start;
    int end;
    game_state_t* gs;
} thread_worker_t;

// Distribute tickets to bots based on their difficulty
void ticket_distributor(game_state_t* gs); 

// Calculate the winner with calculate 7 on every players
static result_t whoWins(card_t cards[][7], int bot, game_state_t* gs);
// Run simulations
void* worker(void* arg);

// Create threads and run simulations
void start_simulation();


// Destroy the threass
void end_simulation();



