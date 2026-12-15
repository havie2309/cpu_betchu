#include "engine.h"

/// Rename to game.c
#include "persist.h"
#include "bots.h"
#include "ui.h"  
#include "scheduler.h"
#include <stdbool.h>
#include <stdlib.h>
#include <stdio.h>
#include <unistd.h>
#define NUM_HUMAN 1
#define SMALL_BLIND_AMOUNT 5
#define BIG_BLIND_AMOUNT 10

// Collect what a player can see and do on their turn
static turn_t make_turn(game_state_t* gs, int player_id) {
    round_t* round = gs->hand->round;
    seat_t* seat = &gs->hand->seats[player_id];
    int chips = gs->players[player_id].chips;
    int to_call = round->current_highest_bet - seat->current_round_bet;
    turn_t turn = {0};
    turn.chip = chips;
    turn.pot = gs->hand->pot;
    turn.to_call = to_call;
    turn.to_call = to_call;
    // Just raise when still have chip after raise and still have other players
    turn.max_raise = 0;
    turn.num_players = count_players_in_hand(gs->hand);
    if (chips > to_call && count_players_in_round(gs->hand) > 1) {
        turn.max_raise = chips - to_call;
    }
    turn.min_raise = round->min_raise;
    if (turn.min_raise > turn.max_raise) {
        turn.min_raise = turn.max_raise;
    }
    turn.max_raise = turn.chip - turn.to_call;
    turn.min_raise = round->min_raise;
    if (turn.min_raise > turn.max_raise) {
        turn.min_raise = turn.max_raise;
    }
    turn.cards[0] = seat->cards[0];
    turn.cards[1] = seat->cards[1];
    turn.num_shared = count_flipped_cards(gs);
    for (int i = 0; i < turn.num_shared; i++) {
        turn.shared[i] = gs->hand->shared_cards[i];
    }
    return turn; 
}

void play_one_round(game_state_t* gs) {
    init_round(gs);
    display_table(gs);
    if (gs->hand->round_status == PREFLOP) {
        post_blinds(gs);
    }
    if (!is_round_over(gs)) {
        ticket_distributor(gs);
        start_simulation();
        usleep(500000);   // 0.5 s of thinking
        end_simulation();
    }

    while (!is_round_over(gs)) {
        int player_turn = gs->hand->round->turn;
        turn_t turn = make_turn(gs, player_turn);
        decision_t decision;
        if (gs->players[player_turn].is_human) {
            decision = player_decision(&turn);
        } else {
            decision = bot_decision(gs->players[player_turn].bot, &turn);
        }

        // Fold if the decision is not allowed
        if (!is_valid_decision(gs, decision, player_turn, turn.amount)) {
            printf("bot invalid decision, default to fold\n");
            decision = FOLD;
            turn.amount = 0;
        }
        apply_decision(gs, decision, turn.amount);

        const char* names[] = {"folds", "raises", "checks", "calls"};
        printf("Player %d %s", player_turn, names[decision]);
        if (decision == RAISE) {
            printf(" by %d", turn.amount);
        }
        printf("\n");
    }
    write_state("game_log.txt", gs); 
    clear_round(gs);
}

void play_one_hand(game_state_t* gs) {
    int starting_chips[MAX_PLAYERS];
    for (int i=0; i< MAX_PLAYERS; i++) {
        starting_chips[i] = gs->players[i].chips;
    }
    init_hand(gs);
    // Hand loop until all rounds is done; 
    while(true) {
        play_one_round(gs);
        gs->hand->round_status+=1;
        if (is_hand_over(gs)) {
            distribute_pot(gs);
            display_end_hand(gs, starting_chips);
            write_state("game_log.txt", gs);
            break;
        }
    }
    clear_hand(gs);
}

void game_loop(game_state_t* gs) {
    while (!is_game_over(gs)) {
        play_one_hand(gs);
        move_dealer(gs);
        // Check if human quits or runs out of chips -> yes -> break, no -> continue
        if (feof(stdin) || !is_active(gs->players[0])) {
            break;
        }
        if(is_game_over(gs)) {
            break;
        }

        if(!ask_continue()) {
            break;
        }
    }
}
    // Make and init bots
int main() {
    player_t players[MAX_PLAYERS];
    init_player(players, MAX_PLAYERS); // VY VIET

    game_state_t* gs = malloc(sizeof(game_state_t));
    init_game(gs, players, SMALL_BLIND_AMOUNT, BIG_BLIND_AMOUNT);
    gs->players[0].is_human = true;


    for (int i=0; i<MAX_PLAYERS - 1; i++) {
        gs->players[i + 1].is_human = false;
    }

    // for (int i=NUM_HUMAN; i<MAX_PLAYERS; i++) {
    //     bot_t* newBot=malloc(sizeof(bot_t));
    //     bot_init(newBot);
    //     gs->players[i+1].bot = newBot;
    // }

    clear("game_log.txt");
    game_loop(gs);
    display_end_game(gs);
    if (!review_game("game_log.txt")) {
        fprintf(stderr, "Could not read game log.\n");
    }
    free(gs);
    return 0;
    
    // Game Loop
    // Display game review: persist & ui



// Read game log after game finished
// if (!review_game("game_log.txt")) {
//     fprintf(stderr, "Could not read game log.\n");
// }
}
