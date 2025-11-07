#!/usr/bin/env cub
/**
 * isascii.c - ASCII Checker
 *
 * This small C script reads one or more files (and/or stdin) and checks whether
 * all characters are ASCII (0–127). It prints a "yes"/"no" message for each
 * input and returns 0 if everything is ASCII, 1 if any non-ASCII characters
 * were found.
 *
 * Usage:
 *   ./ascii_check.c file1.txt file2.txt
 *   echo "hello" | ./isascii.c - $(find .)
 *
 * Features:
 *   - Handles multiple files
 *   - Supports "-" to read from stdin
 */

#include <stdio.h>
#include <string.h>

int isacii_stdin(void)
{
    int c;
    while ( (c = getchar()) != EOF ) {
        if ( c < 0 || 127 < c ) {
            printf("%-16s no\n", "stdin");
            return 0;
        }
    }
    printf("%-16s yes\n", "stdin");
    return 1;
}

int main(int argc, char* argv[])
{
    int is_ascii = 1;
    int c;
    const char* file = NULL;

    if ( argc < 2 ) { // read stdin
        return isacii_stdin();
    }
    // read files
    for ( int i = 1; i < argc; i++ ) {
        if ( strcmp(argv[i], "-") == 0 ) {
            is_ascii &= isacii_stdin();
            continue;
        }
        FILE* f = fopen(argv[i], "r");
        if ( !f ) {
            perror(argv[i]);
            continue;
        }
        int ok = 1;
        while ( (c = fgetc(f)) != EOF ) {
            if ( c < 0 || 127 < c ) {
                is_ascii = ok = 0;
                break;
            }
        }
        printf("%-16s %s\n", argv[i], ok ? "yes" : "no");
        fclose(f);
    }
    return !is_ascii; // 0 if all ASCII, 1 otherwise
}
