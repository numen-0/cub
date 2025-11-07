#!/usr/bin/env cub
/**
 * randint.c - Simple Random Number Generator
 *
 * Usage:
 *   ./rand.c [max] [count]
 *
 * Arguments:
 *   max   — optional, upper bound (exclusive) for random numbers (default: 100)
 *   count — optional, how many random numbers to print (default: 1)
 *
 * Examples:
 *   ./rand.c         # one number between 0-99
 *   ./rand.c 50      # one number between 0-49
 *   ./rand.c 50 5    # five numbers between 0-49
 *
 * Notes:
 *   - No check for input validity :)
 */

#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main(int argc, char* argv[])
{
    int max = 100, count = 1;
    if ( argc > 1 ) { max = atoi(argv[1]); }
    if ( argc > 2 ) { count = atoi(argv[2]); }

    srand(time(NULL) ^ (uintptr_t)&argc);

    for ( int i = 0; i < count; i++ ) { printf("%d\n", rand() % max); }

    return 0;
}
