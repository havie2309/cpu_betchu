#pragma once
#include "cal.h"
#include <pthread.h>

// Vy: 3 cai dau
void ticked_distributor(); 
    // Get player from game state
    // Take the players that are bots
    // Take bots difficulty
    // Assign ticket
    // return array (id, tickets)


// Calculate the winner with calculate 7 on every players
static void whoWins();

void worker();
    // ramdomly choose a ticket from 1-100, pick the bot with that ticker
    // Find the bot's seat: gamestate -> player -> get index -> seat
    // Read bots card form the seat & public card
    // Generate random simulations: 
    // + Guess the opponent's card & the unfliped cards by selecting randomly from the cards that are not on the table
    // Call whoWins() to see if it wins
    // Count the wins & the simulations
    // Return the results, save in bot's data struture


//  Mem 2 cai cuoi
// Start when the round starts and before players make actions: 1 minute, 
// Return an array that holds pointer to the thread
void start_simulation();
    // pthread_cond_broadcast(&cond), 
    // to wake all sleeping threads at once, and a shared stop flag checked inside each thread's while loop to tell them to exit cleanly.
    // lauch threads, give it worker

// Ends when the players start making actions
void end_simulation();

// How to make worker stop after 1 minute
// Let workers run for 1 minute (60 seconds)
//    sleep(60);
//    stop = 1;
//    pthread_cond_broadcast(&cond);
//    for (int i = 0; i < NUM_WORKERS; i++) {
//        pthread_join(threads[i], NULL);
//    }
//    pthread_cond_destroy(&cond);
// You run pthread_cond_broadcast after 1 minute to wake up any worker threads that are 
// currently asleep inside pthread_cond_wait so they can see that stop is now 1 and exit.




    // pthread_cond_broadcast(&cond), 
    // to wake all sleeping threads at once, and a shared stop flag checked inside each thread's while loop to tell them to exit cleanly.
    // lauch threads, give it worker



