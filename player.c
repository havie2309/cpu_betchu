#include "player.h";
#include <stdbool.h>
#include <stdio.h>
#include <string.h>


bool is_active(player_t player) {
    return player.chips > 0;
}

decision_t valid_decision(char input[], turn_t* turn) {
    // Require exactly one character before the newline or end of string.
    if (input[0] == '\0' || input[0] == '\n' ||
        (input[1] != '\n' && input[1] != '\0')) {
        return INVALID;
    }

    if (input[0] == 'k' && turn->check) {
        return CHECK;
    } else if (input[0] == 'c' && turn->call) {
        return CALL;
    } else if (input[0] == 'r' && turn->raise) {
        return RAISE;
    } else if (input[0] == 'f' && turn->fold) {
        return FOLD;
    }

    return INVALID;
}

decision_t player_decision(turn_t* turn) {
    char input[4];
    while (true) {
        printf("Your chips: %d | Pot: %d | To call: %d\n", turn->chip, turn->pot, turn ->to_call);
        printf("Choose an action (k c r f): ");
        if (fgets(input, sizeof input, stdin) == NULL) {
            return turn->check ? CHECK : FOLD;
        }
        decision_t decision = valid_decision(input, turn);
        if (decision != INVALID) {
            return decision;
        }

        if (strchr(input, '\n') == NULL) {
            int ch;
            do {
                ch = getchar();
            } while (ch != '\n' && ch != EOF);
        }
        printf("Invalid input. Type again.\n");
    }
}

