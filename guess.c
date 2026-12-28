#include <ctype.h>
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#define MIN_NUMBER 0
#define MAX_NUMBER 100

int main(void)
{
    char input[128];
    unsigned long attempts = 0;
    int number;

    srand((unsigned int)time(NULL));
    number = MIN_NUMBER + rand() % (MAX_NUMBER - MIN_NUMBER + 1);
    printf("\033[1;35mGuess the number from %d to %d.\033[0m\n", MIN_NUMBER, MAX_NUMBER);

    for (;;) {
        char *end;
        long guess;
        int extra;

        printf("Your guess: ");
        fflush(stdout);
        if (fgets(input, sizeof input, stdin) == NULL) {
            puts("\033[35m\nGoodbye!\033[0m");
            return EFAULT;
        }

        if (strchr(input, '\n') == NULL) {
            extra = getchar();
            if (extra != EOF) {
                while (extra != '\n' && extra != EOF) {
                    extra = getchar();
                }
                printf("\033[31mPlease enter a whole number from %d to %d.\033[0m\n", MIN_NUMBER, MAX_NUMBER);
                continue;
            }
        }

        errno = 0;
        guess = strtol(input, &end, 10);
        if (end == input || errno == ERANGE) {
            printf("\033[31mPlease enter a whole number from %d to %d.\033[0m\n",MIN_NUMBER, MAX_NUMBER);
            continue;
        }
        while (isspace((unsigned char)*end)) {
            end++;
        }
        if (*end != '\0' || guess < MIN_NUMBER || guess > MAX_NUMBER) {
            printf("\033[31mPlease enter a whole number from %d to %d.\033[0m\n", MIN_NUMBER, MAX_NUMBER);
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
