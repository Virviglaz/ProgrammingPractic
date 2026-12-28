#include <ctype.h>
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

int main(void)
{
    char input[128];
    unsigned long attempts = 0;
    int number;

    srand((unsigned int)time(NULL));
    number = rand() % 101;
    puts("\033[1;35mGuess the number from 0 to 100.\033[0m");

    for (;;) {
        char *end;
        long guess;
        int extra;

        printf("Your guess: ");
        fflush(stdout);
        if (fgets(input, sizeof input, stdin) == NULL) {
            puts("\033[35m\nGoodbye!\033[0m");
            return 0;
        }

        if (strchr(input, '\n') == NULL) {
            extra = getchar();
            if (extra != EOF) {
                while (extra != '\n' && extra != EOF) {
                    extra = getchar();
                }
                puts("\033[31mPlease enter a whole number from 0 to 100.\033[0m");
                continue;
            }
        }

        errno = 0;
        guess = strtol(input, &end, 10);
        if (end == input || errno == ERANGE) {
            puts("\033[31mPlease enter a whole number from 0 to 100.\033[0m");
            continue;
        }
        while (isspace((unsigned char)*end)) {
            end++;
        }
        if (*end != '\0' || guess < 0 || guess > 100) {
            puts("\033[31mPlease enter a whole number from 0 to 100.\033[0m");
            continue;
        }

        attempts++;
        if (guess < number) {
            puts("\033[33mHigher!\033[0m");
        } else if (guess > number) {
            puts("\033[33mLower!\033[0m");
        } else {
            printf("\033[1;32mCorrect! You guessed it in %lu attempt(s).\033[0m\n", attempts);
            return 0;
        }
    }
}
