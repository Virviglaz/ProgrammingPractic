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
    puts("Guess the number from 0 to 100.");

    for (;;) {
        char *end;
        long guess;
        int extra;

        printf("Your guess: ");
        fflush(stdout);
        if (fgets(input, sizeof input, stdin) == NULL) {
            puts("\nGoodbye!");
            return 0;
        }

        if (strchr(input, '\n') == NULL) {
            extra = getchar();
            if (extra != EOF) {
                while (extra != '\n' && extra != EOF) {
                    extra = getchar();
                }
                puts("Please enter a whole number from 0 to 100.");
                continue;
            }
        }

        errno = 0;
        guess = strtol(input, &end, 10);
        if (end == input || errno == ERANGE) {
            puts("Please enter a whole number from 0 to 100.");
            continue;
        }
        while (isspace((unsigned char)*end)) {
            end++;
        }
        if (*end != '\0' || guess < 0 || guess > 100) {
            puts("Please enter a whole number from 0 to 100.");
            continue;
        }

        attempts++;
        if (guess < number) {
            puts("Higher!");
        } else if (guess > number) {
            puts("Lower!");
        } else {
            printf("Correct! You guessed it in %lu attempt(s).\n", attempts);
            return 0;
        }
    }
}
