#!/usr/bin/env cub
/**
 * bf.c - Tiny Brainfuck interpreter
 *
 * Usage:
 *   ./bf.c file.bf
 *   echo ",[->++<]>." | ./bf.c
 *
 * Note:
 *   input (using ","), is inserted as the ascii value of the char to the cell
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define TAPE_SIZE 30000

int main(int argc, char* argv[])
{
    unsigned char tape[TAPE_SIZE] = { 0 };
    unsigned char* ptr = tape;

    // read Brainfuck code
    char* code = NULL;
    size_t code_size = 0;
    FILE* f = stdin;
    int code_from_stdin = argc <= 1;

    if ( !code_from_stdin && strcmp(argv[1], "-") != 0 ) {
        f = fopen(argv[1], "r");
        if ( !f ) {
            perror(argv[1]);
            return 1;
        }
    }

    int c;
    while ( (c = fgetc(f)) != EOF ) {
        char* tmp = realloc(code, code_size + 2);
        if ( !tmp ) {
            free(code);
            fprintf(stderr, "Out of memory\n");
            return 1;
        }
        code = tmp;
        code[code_size++] = (unsigned char)c;
    }
    if ( f != stdin ) { fclose(f); }
    code[code_size] = '\0';

    // interpret
    for ( size_t i = 0; i < code_size; i++ ) {
        switch ( code[i] ) {
            case '>': ptr++; break;
            case '<': ptr--; break;
            case '+': (*ptr)++; break;
            case '-': (*ptr)--; break;
            case '.':
                putchar(*ptr);
                // printf("%d", *ptr);
                fflush(stdout);
                break;
            // case ',': *ptr = getchar(); printf("hiwtf %d\n", *ptr);break;
            case ',': {
                FILE* input = stdin;
                if ( code_from_stdin ) {
                    input = fopen("/dev/tty", "r");
                    if ( !input ) {
                        perror("tty");
                        return 1;
                    }
                }
                // then use input in ',':
                *ptr = fgetc(input);
                if (code_from_stdin) { fclose(input); }
                break;
            }
            case '[':
                if ( *ptr == 0 ) {
                    int loop = 1;
                    while ( loop && i < code_size ) {
                        i++;
                        if ( code[i] == '[' ) loop++;
                        else if ( code[i] == ']' ) loop--;
                    }
                }
                break;
            case ']':
                if ( *ptr != 0 ) {
                    int loop = 1;
                    while ( loop && i > 0 ) {
                        i--;
                        if ( code[i] == '[' ) loop--;
                        else if ( code[i] == ']' ) loop++;
                    }
                }
                break;
            default: break; // ignore other chars
        }
    }

    printf("\n");
    free(code);
    return 0;
}
