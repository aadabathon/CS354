  // IMPORTANT: You MUST complete every section of this entire header. Do not
  // leave any field or section unchanged or delete it. If a field or section
  // does not apply, explicitly write "None" or "N/A".
  //
  // Main File:        my_magic_square.c
  // This File:        my_magic_square.c
  // Other Files:      N/A
  // Semester:         CS 354 Lecture 002 Fall 2026
  // Grade Group:      gg9
 //
 // Instructor:       Hina Mahmood
 //
 // Author:           Adam Shebani
 // Email:            ashebani@wisc.edu
 // CS Login:         ashebani
 //
 /////////////////////////// REQUIRED -- WORK LOG  //////////////////////////////
 // - I started this project at about 18:00 on 10/02/2026
 // - I spent about an hour reading the specification, reading the two provided
 //   webpages on Magic Squares and the Siamese methods
 // - I began programming at 18:48
 // - I finished programming around two hours later, I ate dinner during this
 // - time as well, I will now begin the debugging process at 20:55
 // - OK THE FILE compiles as of 21:27, no leaks confirmed by valgrind
 // - I will run some tests and then submit.
 // - and then I submitted before the due date. - Adam Shebani
 //////////////////// REQUIRED -- OTHER SOURCES OF HELP /////////////////////////
 // https://en.wikipedia.org/wiki/Magic_square Used for finding out what a magic
 // square is.
 //
 // https://en.wikipedia.org/wiki/Siamese_method used for the algorithm for magic
 // square generation
 //
 //
 //////////////////////////// 80 columns wide ///////////////////////////////////


///////////////////////////////////////////////////////////////////////////////
// Copyright 2020-2026 Jim Skrentny
// Posting or sharing this file is prohibited, including any changes/additions.
// Used by permission, CS354 FALL 2026, Hina Mahmood
////////////////////////////////////////////////////////////////////////////////

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Structure that represents a magic square
typedef struct {
        int size;           // dimension of the square
        int **magic_square; // ptr to 2D heap array that stores magic square int
} MagicSquare;

/*
 * Prompts the user for magic square's size, reads size, and
 * checks if it is an odd number >= 3
 * If not valid size, display the required error message and exit
 *
 * returns the valid number
 */

int getSize() {
        printf("Enter magic square's size (odd integer >=3)\n");
        int n = 0;
        if (scanf("%d", &n) != 1) {
            printf("Invalid input\n");
            exit(1);
        }
		if (n % 2 == 0) {
            printf("Magic square size must be odd.\n");
            exit(1);
        }
        else if (n < 3) {
            printf("Magic square size must be >= 3.\n");
            exit(1);
        }
        return n;
}

/* 
 * Creates a magic square of size n on the heap
 *
 * May use the Siamese magic square algorithm or alternative
 * algorithm that produces a valid magic square
 *
 * n - the number of rows and columns
 *
 * returns a pointer to the completed MagicSquare struct
 */

MagicSquare *generateMagicSquare(int n) {
        MagicSquare *square = malloc(sizeof(MagicSquare));
        if (square == NULL) {
            printf("Error: malloc failed\n");
            exit(1);
        }
        square->size = n;
        square->magic_square = malloc(sizeof(int *) * n);
        if (square->magic_square == NULL) {
            printf("Error: malloc failed\n");
            exit(1);
        }
        *(square->magic_square) = calloc(n * n, sizeof(int));
        if (*(square->magic_square) == NULL) {
            printf("Error: calloc failed\n");
            exit(1);
        }
        for (int i = 1; i < n; i++) {
            *(square->magic_square + i) = *(square->magic_square) + i * n;
        }
        return square;
}

/* 
 * Open a new file (or overwrite the existing file)
 * and write magic square values to the file
 * in a format specified in the assignment.
 *
 * See assignment for required file format.
 *
 * magic_square - the magic square to write to a file
 * filename - the name of the output file
 */

void fileOutputMagicSquare(MagicSquare *magic_square, char *filename) {
        FILE *fp = fopen(filename, "w");
        if (fp == NULL) {
            printf("Error: failed to open file\n");
            exit(1);
        }
        fprintf(fp, "%d\n", magic_square->size);
        for (int i = 0; i < magic_square->size; i++) {
                for (int j = 0; j < magic_square->size; j++) {
                    fprintf(fp, "%d", *(*(magic_square->magic_square + i) + j));
                    if (j < magic_square->size - 1) fprintf(fp, ",");
                }
                fprintf(fp, "\n");
        }
        if (fclose(fp) != 0) {
            printf("Error: failed to close file\n");
            exit(1);
        }
}

/*
 * magic_helper is the function that carries out the siamese method and writes
 * to the input struct's matrix field a magic square.
 *
 * MagicSquare *input is the only parameter, it takes a pointer to a Magic
 * Square struct, and write to its int ** magic_square field a magic square
 *
 * This helper is ONLY called after the specifications are met and the input
 * is vetted for size requirements, so it only ever acts on MagicSquares that
 * are permissible.
 *
 * returns void
 *
 */
void magic_helper(MagicSquare *input) {
        int n = input->size;
        int row = n / 2;    // start: middle row
        int col = n - 1;    // start: last column

        for (int count = 1; count <= n * n; count++) {
                *(*(input->magic_square + row) + col) = count;

                int prev_row = row;
                int prev_col = col;

                row = (row + 1) % n;       // down, wrap to top
                col = (col + 1) % n;       // right, wrap to left

                if (*(*(input->magic_square + row) + col) != 0) {
                    row = prev_row;                  // collision: same row
                    col = (prev_col - 1 + n) % n; // one column left 
                }
        }
}

/* 
 * Calls other functions to generate a magic square
 * of the user-specified size and outputs the
 * created square to the output filename.
 *
 * 
 * CLA1 is the executable specified by the gcc call
 * CLA2 IS the output file the user wants their magic square output to
 */
int main(int argc, char **argv) {
        if (argc != 2) {
			printf("Usage: ./my_magic_square <output_filename>\n");
			exit(1);
        }
        
		char *filename = *(argv + 1);
        
		int user_size = getSize();
        MagicSquare *user_square = generateMagicSquare(user_size);
        
        magic_helper(user_square);
	
		fileOutputMagicSquare(user_square, filename);
		
		//Free everything off of the heap before main returns
        free(*(user_square->magic_square)); 
        free(user_square->magic_square);
        free(user_square);
        
		return 0;
}

// 202609

