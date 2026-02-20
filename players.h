#ifndef PLAYERS_H_
#define PLAYERS_H_

#include <stdbool.h>

#define MAX_LEN 256

// Holds a contestant's name and running total
typedef struct {
    char name[MAX_LEN];
    int score;
} player;

// Checks whether a contestant with the given name exists
extern bool player_exists(player *contestants, int total_players, char *name);

// Adds points to a contestant's score by name
extern void update_score(player *contestants, int total_players, char *name, int points);

#endif /* PLAYERS_H_ */