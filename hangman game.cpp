#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <ctype.h>

#ifdef _WIN32
    #define CLEAR "cls"
#else
    #define CLEAR "clear"
#endif

// Function prototypes
void printHangman(int wrong);
void drawFrame();
void centerText(char text[]);
void playGame(char word[], char hint[], int maxWrong);

// Words for difficulties
char easyWords[][20] = {"cat", "book", "apple", "chair"};
char easyHints[][50] = {"A small animal", "You read it", "A fruit", "You sit on it"};

char mediumWords[][20] = {"planet", "school", "mother", "pencil"};
char mediumHints[][50] = {"Earth is one", "Place to study", "A parent", "A writing tool"};

char hardWords[][20] = {"computer", "hangman", "mountain", "elephant"};
char hardHints[][50] = {"Electronic device", "This game!", "Very tall land form", "A huge animal"};

// CENTER TEXT FUNCTION
void centerText(char text[]) {
    int width = 60;
    int len = strlen(text);
    int spaces = (width - len) / 2;

    for (int i = 0; i < spaces; i++)
        printf(" ");

    printf("%s\n", text);
}

// FRAME FOR UI
void drawFrame() {
    printf("============================================================\n");
}

// ASCII HANGMAN STAGES
void printHangman(int wrong) {
    char *stages[] = {
        "     +---+\n"
        "     |   |\n"
        "         |\n"
        "         |\n"
        "         |\n"
        "         |\n",

        "     +---+\n"
        "     |   |\n"
        "     O   |\n"
        "         |\n"
        "         |\n"
        "         |\n",

        "     +---+\n"
        "     |   |\n"
        "     O   |\n"
        "     |   |\n"
        "         |\n"
        "         |\n",

        "     +---+\n"
        "     |   |\n"
        "     O   |\n"
        "    /|   |\n"
        "         |\n"
        "         |\n",

        "     +---+\n"
        "     |   |\n"
        "     O   |\n"
        "    /|\\  |\n"
        "         |\n"
        "         |\n",

        "     +---+\n"
        "     |   |\n"
        "     O   |\n"
        "    /|\\  |\n"
        "    /    |\n"
        "         |\n",

        "     +---+\n"
        "     |   |\n"
        "     O   |\n"
        "    /|\\  |\n"
        "    / \\  |\n"
        "         |\n"
    };

    printf("%s", stages[wrong]);
}

// MAIN GAME FUNCTION
void playGame(char word[], char hint[], int maxWrong) {
    int len = strlen(word);
    char guess;
    char display[20];
    char usedLetters[30] = "";
    int wrong = 0, correct = 0, hintShown = 0;

    for (int i = 0; i < len; i++)
        display[i] = '_';
    display[len] = '\0';

    while (wrong < maxWrong && correct < len) {
        system(CLEAR);

        drawFrame();
        centerText(" H A N G M A N  -  P R O J E C T");
        drawFrame();
        printf("\n");

        printHangman(wrong);

        printf("\nWord:  ");
        for (int i = 0; i < len; i++)
            printf("%c ", display[i]);

        printf("\n\nUsed Letters: %s\n", usedLetters);
        printf("Wrong: %d / %d\n", wrong, maxWrong);

        if (wrong >= maxWrong / 2 && !hintShown) {
            printf("\n HINT: %s\n", hint);
            hintShown = 1;
        }

        printf("\nEnter a letter: ");
        scanf(" %c", &guess);
        guess = tolower(guess);

        // Track used letters
        if (!strchr(usedLetters, guess)) {
            int l = strlen(usedLetters);
            usedLetters[l] = guess;
            usedLetters[l + 1] = '\0';
        }

        int found = 0;
        for (int i = 0; i < len; i++) {
            if (word[i] == guess && display[i] == '_') {
                display[i] = guess;
                correct++;
                found = 1;
            }
        }
        if (!found) wrong++;
    }

    system(CLEAR);
    drawFrame();
    centerText(" H A N G M A N");
    drawFrame();
    printHangman(wrong);

    if (correct == len)
        centerText(" YOU WON! ");
    else
        centerText(" GAME OVER ");

    char msg[40];
    sprintf(msg, "The word was: %s", word);
    centerText(msg);

    drawFrame();
}

// MAIN MENU + INPUT VALIDATION + PLAY AGAIN
int main() {
    srand(time(0));

    while (1) {
        int choice;
        char input[10]; // read menu input as string for validation

        while (1) { // repeat until valid
            system(CLEAR);
            drawFrame();
            centerText(" H A N G M A N  -  M E N U");
            drawFrame();

            centerText("1. Easy");
            centerText(" 2. Medium");
            centerText("3. Hard");

            printf("\nChoose difficulty: ");
            scanf("%s", input);

            if (strlen(input) == 1 && input[0] >= '1' && input[0] <= '3') {
                choice = input[0] - '0';
                break; // valid input
            } else {
                printf("\nInvalid input! Please enter a valid number.\n");
                printf("Press Enter to try again...");
                getchar(); // consume leftover newline
                getchar(); // wait for Enter
            }
        }

        int index, maxWrong;
        char word[20], hint[50];

        switch (choice) {
            case 1:
                index = rand() % 4;
                strcpy(word, easyWords[index]);
                strcpy(hint, easyHints[index]);
                maxWrong = 6;
                break;
            case 2:
                index = rand() % 4;
                strcpy(word, mediumWords[index]);
                strcpy(hint, mediumHints[index]);
                maxWrong = 6;
                break;
            case 3:
                index = rand() % 4;
                strcpy(word, hardWords[index]);
                strcpy(hint, hardHints[index]);
                maxWrong = 6;
                break;
        }

        playGame(word, hint, maxWrong);

        // Play again option
        char again;
        printf("\nDo you want to play again? (Y/N): ");
        scanf(" %c", &again);
        if (again == 'N' || again == 'n') {
            system(CLEAR);
            drawFrame();
            centerText(" Thanks for playing Hangman!");
            centerText("Goodbye!");
            drawFrame();
            break;
        }
    }

    return 0;
}

