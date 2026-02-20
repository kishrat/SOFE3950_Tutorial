#ifndef QUESTIONS_H_
#define QUESTIONS_H_

#include <stdbool.h>

#define MAX_LEN 256
#define NUM_CATEGORIES 3
#define NUM_QUESTIONS 12

extern char categories[NUM_CATEGORIES][MAX_LEN];

// Holds all data for a single trivia entry
typedef struct {
    char category[MAX_LEN];
    char question[MAX_LEN];
    char answer[MAX_LEN];
    int value;
    bool answered;
} question;

extern question questions[NUM_QUESTIONS];

// Sets up all trivia entries for the session
extern void initialize_game(void);

// Lists all unanswered categories and point values
extern void display_categories(void);

// Prints the trivia prompt for a given category and point value
extern void display_question(char *category, int value);

// Returns true when the submitted answer matches the correct one
extern bool valid_answer(char *category, int value, char *answer);

// Returns true if this entry has already been claimed
extern bool already_answered(char *category, int value);

#endif /* QUESTIONS_H_ */