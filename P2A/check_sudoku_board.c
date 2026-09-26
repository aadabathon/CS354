// IMPORTANT: You MUST complete every section of this entire header. Do not 
// leave any field or section unchanged or delete it. If a field or section  
// does not apply, explicitly write "None" or "N/A".
//
// Main File:        check_sudoku_board.c
// This File:        check_sudoku_board.c
// Other Files:      N/A
// Semester:         CS 354 Lecture 002 Fall 2026
// Grade Group:      gg9
// Instructor:       Hina Mahmood
// 
// Author:           Adam Shebani
// Email:            ashebani@wisc.edu
// CS Login:         ashebani
//
/////////////////////////// REQUIRED -- WORK LOG  ////////////////////////////
//
//  If the project specification asks you to submit your work log using the  
//  provided template (http://tiny.cc/cs354-work-log), follow those 
//  instructions. 
//  Otherwise, document a brief work log here. 
//  Use your work log to keep track of commands, structures, and code that you
//  have learned. This will help you focus your review on what is new to you in 
//  each project and how you implemented different components of the project.
//	- Basically on 09/25/2026 from 19:00 to 20:30 I read the contents of this 
//  - file,
//  - the specification for the project on canvas, and manuals for anything I 
//  - was unfamiliar with
//	- ie. strtok and fopen. Then I look at the hw1 question set for 
//  - recollection of deferencing and 
//  - 2D arrays. Then I programmed from 20:30 to 23:00 and made sure I freed 
//  - all the mallocs on every branch of code
//  - and tested my code, then from 23:00 to 23:30 I read up on the header and 
//  - comment specs cuz i got points off last time
//  - and then I submitted before the due date. - Adam Shebani
//////////////////// REQUIRED -- OTHER SOURCES OF HELP ///////////////////////
// 
// You MUST document all other sources of help for every project.
// Persons:          Identify persons by name, relationship to you, and email.
//                   Briefly describe the ideas and help they provided.
//
// Online sources:   Avoid web searches to solve your problems, but if you do
//                   search, be sure to include Web URLs and description of 
//                   any information you find.
// 
// AI chats:         Name(s) of AI tools used (e.g., ChatGPT, Copilot, etc.).
//                   Briefly describe the purpose of your AI use (e.g., 
//                   debugging, concept clarification). 
//                   Include at most three prompts.
//                   For each prompt, provide a 1–2 sentence explanation of how 
//                   the response was used in your project. 
//////////////////////////// 80 columns wide ///////////////////////////////////

///////////////////////////////////////////////////////////////////////////////
// Copyright 2021-26 Deb Deppeler
// Posting or sharing this file is prohibited, including any changes/additions.
// Shared with permission: Hina Mahmood (FALL 2026)
// We have provided comments and structure for this program to help you get 
// started. Later programs will not provide the same level of commenting,
// rather you will be expected to add the same level of comments to your work.
////////////////////////////////////////////////////////////////////////////////

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

char *DELIM = ",";  // commas ',' are a common delimiter character for data strings


/*  This function takes in a 2D matrix and a size and returns a 1 if the matrix 
 *  is a valid sudoku board and a 0 otherwise
 *
 * Pre-conditions: That you have passed a valid int** and that you have passed 
 * a valid size value corresponding to the matrix, these values should non-NULL
 * and board should be allocated on the heap, size should be 1-9
 * 
 * param1 pass to board any int** that is NxN in size
 * param2 pass to size any int that corresponds to the size of the matrix "board"
 * returns 1 if board is a valid sudoku board valid 0 otherwise
 */
int valid_sudoku_board(int **board, int size) { //O(n^2) time, constant space complexity

	for (int i = 0; i < size; i++) {
		unsigned int row_seen = 0; //bitwise mask for seen row values
		for (int j = 0;	j < size; j++) {
			if (*(*(board + i) + j) > size  || *(*(board + i) + j) < 0) {
				return 0;
			}
			if (*(*(board + i) + j) == 0) continue; //blank value gets passed
			unsigned int mask = 1u << *(*(board + i) + j);
			if (row_seen & mask) return 0; //mask was already flipped, ie same value in two rows
			row_seen |= (mask);
	}
}
	for (int j = 0; j < size; j++) {
		unsigned int col_seen = 0; //Bitwise mask for seen column values
		for (int i = 0; i < size; i++) {
			if (*(*(board + i) + j) == 0) continue; //blank value gets passed
			unsigned int mask = 1u << *(*(board + i) + j); 
			if (col_seen & mask) return 0; //mask was already flipped, ie same value in two columns
			col_seen |= mask;
	}
}	
	return 1;   
}    

/* COMPLETED (DO NOT EDIT)       
 * Read the first line of file to get the size of the board.
 * 
 * PRE-CONDITION #1: file exists
 * PRE-CONDITION #2: first line of file contains valid non-zero integer value
 *
 * fptr: file pointer for the board's input file
 * size: a pointer to an int to store the size
 *
 * POST-CONDITION: the integer whose address is passed in as size (int *) 
 * will now have the size (number of rows and cols) of the board being checked.
 */
void get_board_size(FILE *fptr, int *size) {      
	char *line = NULL;
	size_t len = 0;

	// 'man getline' to learn about <stdio.h> getline
	if ( getline(&line, &len, fptr) == -1 ) {
		printf("Error reading the input file.\n");
		free(line);
		exit(1);
	}

	char *size_chars = NULL;
	size_chars = strtok(line, DELIM); // 'man strtok' string tokenizer
	*size = atoi(size_chars);         // 'man atoi' alpha to integer
	free(line);                       // free memory allocated for line 
}


/*
 * This program prints "valid" (without quotes) if the input file contains
 * a valid state of a Sudoku puzzle board with respect to rows and columns
 * only. It prints "invalid" (without quotes) if the input file is not valid.
 *
 * Usage: ./check_sudoku_board <input_filename>
 *
 * argc: the number of command line args (CLAs)
 * argv: the CLA strings, includes the program name
 *
 * Returns 0 if file exists and is readable.
 * Exit with any non-zero result if unable to open and read a given file.
 */
int main( int argc, char **argv ) {              

	if (argc != 2) {
		fprintf(stderr, "Usage: %s <input_filename>\n", argv[0]);
		exit(1);	
	}

	// Open the file 
	FILE *fp = fopen(*(argv + 1), "r");
	if (fp == NULL) {
		printf("Can't open file for reading.\n");
		exit(1);
	}

	// will store the board's size, number of rows and columns
	int size;

	get_board_size(fp, &size);
	
	if (size < 1 || size > 9) {
		printf("invalid\n");
		if (fclose(fp) != 0) {
			printf("Error while closing the file\n");
			exit(1);
		}
		return 0;	
	}
	int** mat = malloc(sizeof(int*) * size); //2D array for storing sudoku board
	if (mat == NULL) { // check malloc return values before dereferencing
		printf("Error allocating memory.\n");
		if (fclose(fp) != 0) {
			printf("Error while closing the file\n");
			exit(1);
		}
	    exit(1);
	}
	*mat = malloc(size*size*sizeof(**mat)); //row array for sudoku board
	
	if (*mat == NULL) {
        printf("Error allocating memory.\n");
        free(mat);      // free the allocation that succeeded 
        if (fclose(fp) != 0) {
            printf("Error while closing the file\n");
			exit(1);
        }
		exit(1);
	}

	for (int i = 1; i < size; i++) {
		*(mat + i) = *(mat + (i - 1))	+ size;
	} 
	

	// Read the remaining lines of the board data file.
	// Tokenize each line and store the values in your 2D array.
	char *line = NULL;
	size_t len = 0;
	char *token = NULL;
	for (int i = 0; i < size; i++) {

		// read the line
		if (getline(&line, &len, fp) == -1) {
			printf("Error while reading line %i of the file.\n", i+2);
			free(*mat);
			free(mat);
			free(line);
			if (fclose(fp) != 0) {
                printf("Error while closing the file\n");
                exit(1);
            }
			exit(1);
		}

		token = strtok(line, DELIM);
		for (int j = 0; j < size; j++) {
			*(*(mat + i) + j) = atoi(token); 
			token = strtok(NULL, DELIM);
		}
	}
	
	free(line);
	
	if (valid_sudoku_board(mat, size)) {
		printf("valid\n");
	} else {
		printf("invalid\n");
	}

	free(*mat);
	*mat = NULL;
	free(mat);
	mat = NULL;
	//Close the file.
	if (fclose(fp) != 0) {
		printf("Error while closing the file.\n");
		exit(1);
	} 

	return 0;       
}       

// END OF FILE: 202609
