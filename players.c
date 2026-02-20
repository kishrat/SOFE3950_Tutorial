#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "players.h"

// Returns true if a contestant with the given name is in the roster
bool player_exists(player *contestants, int total_players, char *name)
{
    for (int i = 0; i < total_players; i++) {
        if (strcmp(contestants[i].name, name) == 0) {
            return true;
        }
    }
    return false;
}

// Finds the contestant by name and adds points to their total
void update_score(player *contestants, int total_players, char *name, int points)
{
    for (int i = 0; i < total_players; i++) {
        if (strcmp(contestants[i].name, name) == 0) {
            contestants[i].score += points;
            break;
        }
    }
}