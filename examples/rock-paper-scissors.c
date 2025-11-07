#!/usr/bin/env cub
/**
 * rock-paper-scissors.c - Simple Rock-Paper-Scissors Game
 *
 * This script plays a single round of Rock-Paper-Scissors against the CPU.
 * Usage:
 *     ./rock-paper-scissors.c <rock|paper|scissors>
 *
 * Behavior:
 *     - Prints your choice and the CPU choice
 *     - Prints the result: "You win!", "CPU wins!", or "Draw!"
 *
 * Exit Codes:
 *     0 — user wins or draw
 *     1 — CPU wins or usage error
 *
 * Notes:
 *     - If user inputs a invalid value (e.g: "dog"), the CPU wins
 */

#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>

const char* choices[] = { "rock", "paper", "scissors" };

int main(int argc, char* argv[])
{
    if ( argc < 2 ) {
        fprintf(stderr, "Usage: rock-paper-scissors.c <rock|paper|scissors>\n");
        return 1;
    }

    const char* user = argv[1];
    srand(time(NULL) ^ (uintptr_t)&argc);
    const char* cpu = choices[rand() % 3];

    printf("You: %s\n", user);
    for ( int i = 3; i > 0; i-- ) {
        printf("\r%ds", i);
        fflush(stdout);
        sleep(1);
    }
    printf("\rCPU: %s\n", cpu);

    if ( strcasecmp(user, cpu) == 0 ) {
        puts("Draw!");
        return 0;
    } else if ( (strcasecmp(user, "rock") == 0
                    && strcasecmp(cpu, "scissors") == 0)
        || (strcasecmp(user, "paper") == 0 && strcasecmp(cpu, "rock") == 0)
        || (strcasecmp(user, "scissors") == 0
            && strcasecmp(cpu, "paper") == 0) ) {
        puts("You win!");
        return 0;
    } else {
        puts("CPU wins!");
        return 1;
    }
}
