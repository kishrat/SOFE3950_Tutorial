#ifndef JEOPARDY_H_
#define JEOPARDY_H_

#include "players.h"

#define MAX_LEN 256

// Strips "What is" / "Who is" from input and splits into tokens
extern void tokenize(char *input, char **tokens);

// Prints final rankings sorted by score
extern void show_results(player *contestants, int total_players);

// Runs the main game session
extern void start_game(player *contestants, int total_players);

#endif /* JEOPARDY_H_ */