#pragma once
#include "engine.h" 

// Take an player ID and a move and display it in the terminal
void display_move(int player_id, decision_t move, int amount);
// Draw the table after each betting rounds
void display_table(game_state_t* gs);
// Function to read input in ui.c

void display_end_game(game_state_t* gs);

void display_end_hand(game_state_t* gs, const int chips_before[]);

bool ask_continue();