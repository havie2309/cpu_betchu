#pragma once
#include "engine.h" 

// Take an player ID and a move and display it in the terminal
void display_move(int player_id, decision_t move, int amount);
// Draw the table after each betting rounds
void display_table(game_state_t* gs);
// Function to read input in ui.c