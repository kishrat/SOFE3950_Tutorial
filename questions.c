#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "questions.h"

char categories[NUM_CATEGORIES][MAX_LEN] = {
    "networking",
    "operating_systems",
    "cybersecurity"
};

question questions[NUM_QUESTIONS];

void initialize_game(void)
{
    // --- Networking ---
    strcpy(questions[0].category, "networking");
    strcpy(questions[0].question, "What protocol assigns IP addresses automatically on a network?");
    strcpy(questions[0].answer, "DHCP");
    questions[0].value = 100;
    questions[0].answered = false;

    strcpy(questions[1].category, "networking");
    strcpy(questions[1].question, "What does DNS stand for?");
    strcpy(questions[1].answer, "Domain Name System");
    questions[1].value = 200;
    questions[1].answered = false;

    strcpy(questions[2].category, "networking");
    strcpy(questions[2].question, "Which layer of the OSI model handles routing between networks?");
    strcpy(questions[2].answer, "Network");
    questions[2].value = 300;
    questions[2].answered = false;

    strcpy(questions[3].category, "networking");
    strcpy(questions[3].question, "What port does HTTPS use by default?");
    strcpy(questions[3].answer, "443");
    questions[3].value = 400;
    questions[3].answered = false;

    // --- Operating Systems ---
    strcpy(questions[4].category, "operating_systems");
    strcpy(questions[4].question, "What schedulling algorithm gives each process an equal time slice?");
    strcpy(questions[4].answer, "Round Robin");
    questions[4].value = 100;
    questions[4].answered = false;

    strcpy(questions[5].category, "operating_systems");
    strcpy(questions[5].question, "What term describes a proccess waiting indefinitely for a resource?");
    strcpy(questions[5].answer, "Deadlock");
    questions[5].value = 200;
    questions[5].answered = false;

    strcpy(questions[6].category, "operating_systems");
    strcpy(questions[6].question, "What OS abstraction maps virtual addresses to physical memory?");
    strcpy(questions[6].answer, "Page table");
    questions[6].value = 300;
    questions[6].answered = false;

    strcpy(questions[7].category, "operating_systems");
    strcpy(questions[7].question, "What UNIX system call creates a child process?");
    strcpy(questions[7].answer, "fork");
    questions[7].value = 400;
    questions[7].answered = false;

    // --- Cybersecurity ---
    strcpy(questions[8].category, "cybersecurity");
    strcpy(questions[8].question, "What type of attack floods a server to make it unavailable?");
    strcpy(questions[8].answer, "DoS");
    questions[8].value = 100;
    questions[8].answered = false;

    strcpy(questions[9].category, "cybersecurity");
    strcpy(questions[9].question, "What encryption standard replaced DES for symmetric key encryption?");
    strcpy(questions[9].answer, "AES");
    questions[9].value = 200;
    questions[9].answered = false;

    strcpy(questions[10].category, "cybersecurity");
    strcpy(questions[10].question, "What technique disguies malware as legitimate software?");
    strcpy(questions[10].answer, "Trojan");
    questions[10].value = 300;
    questions[10].answered = false;

    strcpy(questions[11].category, "cybersecurity");
    strcpy(questions[11].question, "What is the term for tricking users into revealing credentials via fake websites?");
    strcpy(questions[11].answer, "Phishing");
    questions[11].value = 400;
    questions[11].answered = false;
}

// Lists all unanswered entries by category and point value
void display_categories(void)
{
    printf("\n=== Open Trivia Entries ===\n");
    for (int i = 0; i < NUM_QUESTIONS; i++) {
        if (!questions[i].answered) {
            printf("  %-20s $%d\n", questions[i].category, questions[i].value);
        }
    }
}

// Prints the prompt for the selected category and point value
void display_question(char *category, int value)
{
    for (int i = 0; i < NUM_QUESTIONS; i++) {
        if (!questions[i].answered &&
            strcmp(questions[i].category, category) == 0 &&
            questions[i].value == value) {
            printf("\n>> %s\n", questions[i].question);
            return;
        }
    }
    printf("Entry not found or already claimed.\n");
}

// Returns true if the submitted answer matches the stored answer
bool valid_answer(char *category, int value, char *answer)
{
    for (int i = 0; i < NUM_QUESTIONS; i++) {
        if (!questions[i].answered &&
            strcmp(questions[i].category, category) == 0 &&
            questions[i].value == value) {
            return (strcmp(answer, questions[i].answer) == 0);
        }
    }
    return false;
}

// Returns true if this entry has already been claimed
bool already_answered(char *category, int value)
{
    for (int i = 0; i < NUM_QUESTIONS; i++) {
        if (strcmp(questions[i].category, category) == 0 &&
            questions[i].value == value) {
            return questions[i].answered;
        }
    }
    return false;
}