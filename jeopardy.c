#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include "questions.h"
#include "players.h"
#include "jeopardy.h"

#define INPUT_LEN 256
#define NUM_PLAYERS 4

// Strips "What is" / "Who is" from input and split into tokens
void tokenize(char *input, char **tokens)
{
    while (*input == ' ') {
        input++;
    }

    if (strncmp(input, "What is ", 8) == 0) {
        input += 8;
    } else if (strncmp(input, "Who is ", 7) == 0) {
        input += 7;
    }

    int idx = 0;
    char *tok = strtok(input, " ");
    while (tok != NULL) {
        tokens[idx++] = tok;
        tok = strtok(NULL, " ");
    }
    tokens[idx] = NULL;
}

// Prints all unanswered entries with their category and point value
void display_questions(void)
{
    printf("\n=== Available Entries ===\n");
    for (int i = 0; i < NUM_QUESTIONS; i++) {
        if (!questions[i].answered) {
            printf("  [%-20s] $%d  ->  %s\n",
                   questions[i].category,
                   questions[i].value,
                   questions[i].question);
        }
    }
}

// Prints final standinggs sorted highest to lowest score
void show_results(player *contestants, int total_players)
{
    for (int i = 0; i < total_players - 1; i++) {
        for (int j = 0; j < total_players - i - 1; j++) {
            if (contestants[j].score < contestants[j + 1].score) {
                player tmp = contestants[j];
                contestants[j] = contestants[j + 1];
                contestants[j + 1] = tmp;
            }
        }
    }

    printf("\n************************************************************\n");
    printf("                     FINAL STANDINGS                       \n");
    printf("************************************************************\n");
    for (int i = 0; i < total_players; i++) {
        printf("  %d. %-20s %d pts\n", i + 1, contestants[i].name, contestants[i].score);
    }
    printf("************************************************************\n");
}

int main(int argc, char *argv[])
{
    player *contestants = (player *)malloc(NUM_PLAYERS * sizeof(player));
    if (!contestants) {
        fprintf(stderr, "Failed to allocate memory for contestants.\n");
        return EXIT_FAILURE;
    }

    char input[INPUT_LEN] = { 0 };

    initialize_game();

    printf("************************************************************\n");
    printf("           Welcome to Tech Trivia Showdown!                 \n");
    printf("************************************************************\n");

    for (int i = 0; i < NUM_PLAYERS; i++) {
        printf("Enter name for Contestant %d: ", i + 1);
        fgets(contestants[i].name, MAX_LEN, stdin);
        contestants[i].name[strcspn(contestants[i].name, "\n")] = '\0';
        contestants[i].score = 0;
    }

    display_questions();

    int active = 0;
    while (1) {
        printf("\n************************************************************\n");
        printf("  Turn: %s\n", contestants[active].name);
        printf("  Pick a category and value (e.g., 'networking 200') or 'quit': ");

        if (fgets(input, INPUT_LEN, stdin) == NULL) {
            break;
        }
        input[strcspn(input, "\n")] = '\0';

        if (strcmp(input, "quit") == 0) {
            break;
        }

        char *parts[10] = {NULL};
        tokenize(input, parts);

        if (parts[0] && parts[1]) {
            char *chosen_cat = parts[0];
            int chosen_val = atoi(parts[1]);

            bool found = false;
            for (int i = 0; i < NUM_QUESTIONS; i++) {
                if (strcmp(questions[i].category, chosen_cat) == 0 &&
                    questions[i].value == chosen_val) {
                    found = true;

                    if (questions[i].answered) {
                        printf("  That entry has already been claimed. Pick another.\n");
                        break;
                    }

                    printf("\n  >> %s\n", questions[i].question);
                    printf("  Your answer: ");
                    fgets(input, INPUT_LEN, stdin);
                    input[strcspn(input, "\n")] = '\0';

                    char *ans_parts[10] = {NULL};
                    tokenize(input, ans_parts);

                    if (ans_parts[0] && strcmp(ans_parts[0], questions[i].answer) == 0) {
                        printf("  Correct! +$%d awarded to %s.\n", chosen_val, contestants[active].name);
                        contestants[active].score += chosen_val;
                    } else {
                        printf("  Wrong. The correct answer was: %s\n", questions[i].answer);
                    }

                    questions[i].answered = true;

                    printf("\n  *** Current Scores ***\n");
                    for (int j = 0; j < NUM_PLAYERS; j++) {
                        printf("  %-20s $%d\n", contestants[j].name, contestants[j].score);
                    }

                    active = (active + 1) % NUM_PLAYERS;
                    break;
                }
            }

            if (!found) {
                printf("  No match for that category/value. Try again.\n");
            }
        } else {
            printf("  Invalid input. Format: <category> <value>  (e.g., 'networking 200')\n");
        }
    }

    show_results(contestants, NUM_PLAYERS);
    free(contestants);

    return EXIT_SUCCESS;
}