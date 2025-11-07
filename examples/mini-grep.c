#!/usr/bin/env cub
/**
 * stdin-filter.c - Simple stdin pattern filter
 *
 * Reads from stdin line by line and prints only lines containing the given
 * pattern.
 *
 * Usage:
 *   cat file.txt | ./stdin-filter.c <pattern>
 *
 * Exit Codes:
 *   0 — success
 *   1 — usage error
 *
 * Notes:
 *   - Does not support regex, only simple substring matching
 */

#include <stdio.h>
#include <string.h>

int main(int argc, char* argv[])
{
    if ( argc < 2 ) {
        return fprintf(stderr, "usage: stdin-filter.c <pattern>\n");
    }

    char* pat = argv[1];
    char buf[4096];

    while ( fgets(buf, sizeof buf, stdin) ) {
        if ( strstr(buf, pat) ) { fputs(buf, stdout); }
    }

    return 0;
}
