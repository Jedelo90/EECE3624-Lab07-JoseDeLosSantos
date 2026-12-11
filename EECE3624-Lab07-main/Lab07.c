/***************************************************************************
 * Lab07.c 1-D Cellular Automata (WOLFRAM RULE 26)
 *
 *   Created: December 07, 2026
 *    Author: Jose De Los Santos
 * Processor: ATmega128A (on a ReadyAVR)
 *
 * This program displays 122 generations of a 61-cell 1 dimensional
 * cellular automaton using WOLFRAM RULE 26. Each generation is sent out
 * of UART1 to a serial terminal, PuTTY at 9600 baud 8N1. The array lives
 * in main() and is accessed by the subroutines using only a pointer.
 * 
 **************************************************************************/

/* UART Settings */
#include "UARTLibrary.h"
#include <string.h>		// contains memcpy()

/* 9600 baud 8N1 */
#define BaudRate 9600
#define DataBits 8
#define StopBits 1
#define NoParity 0

/* Cellular Automata Settings */
#define ARRAY_SIZE	 61		// total cells in Cell Automata array
#define GENERATIONS	122		// number of generations to display
#define BLACK		'*'		// "black" (ON) cell
#define WHITE		' '		// "white" (OFF) cell

/* Array Index Helpers */
#define FIRST_INDEX	 0					// first cell, left boundary
#define LAST_INDEX	(ARRAY_SIZE -1)		// last cell, right boundary
#define MIDDLE_INDEX (ARRAY_SIZE / 2)	// middle cell
#define FIRST_INTERIOR	1				// loop starting point

/* Subroutine Prototypes */
void initializeArray(unsigned char *cp);
void displayArray(unsigned char *cp);
void updateArray(unsigned char *cp);

int main(void)
{
	// CA array: local to main()
	unsigned char caArray[ARRAY_SIZE];

	// Initialize the UART (9600 baud, 8 data, 1 stop, no parity
	uart_init(BaudRate, DataBits, StopBits, NoParity);
	

	initializeArray(caArray);				// set up: 30 spaces, 1 *, 30 spaces = 61 cells
	
	for(int i = 0; i < GENERATIONS; i++)	// run all generations
	{
		displayArray(caArray);				// print the current generation
		
		updateArray(caArray);				// compute the next generation
	}

	while (1);								// Done! Stay here forever (unless you hard reset)
}

/* Subroutines */
// Fills the array with WHITE cells and one BLACK cell in the middle
void initializeArray(unsigned char *cp)
{
	for (int i = FIRST_INDEX; i < ARRAY_SIZE; i++) 
	{	
		 *(cp + i) = WHITE;					// set every cell WHITE
	}
		 
*(cp + MIDDLE_INDEX) = BLACK;				// sets the middle cell BLACK
}

// Sens one generation out the UART, one char per cell, then a CR & LF
void displayArray(unsigned char *cp)
{	
	for(int i = FIRST_INDEX; i < ARRAY_SIZE; i++)
	{
		uart_tx(*(cp+i));					// send cell i
	}
	uart_tx('\r');							// CR; carriage return
	uart_tx('\n');							// LF; line feed
}

// Computes the next generation using WOLFRAM RULE 26
// New states go in a temporary scratch array so every cell is calculated from
// the unchanged current generation, then copied back in.
void updateArray(unsigned char *cp)
{
	unsigned char next[ARRAY_SIZE];			// temporary array for the next generation
	next[FIRST_INDEX] = ' ';				// boundary cells are always WHITE
	next[LAST_INDEX]  = ' ';				// boundary cells are always WHITE
	
	for (int i = FIRST_INTERIOR; i < LAST_INDEX; i++)	// interior cells 1-59 only
	{
		// read neighboring cells from current generation
		unsigned char left   = *(cp + i - 1);			// left neighbor cell
		unsigned char center = *(cp + i);				// current/center cell
		unsigned char right  = *(cp + i + 1);			// right neighbor cell
		// RULE 26 patterns: 100, 011, 001
		if ( (left == BLACK && center == WHITE && right == WHITE) ||	// Rule 4
			(left == WHITE && center == BLACK && right == BLACK)  ||	// Rule 5
			(left == WHITE && center == WHITE && right == BLACK))		// Rule 7
		{
			next[i] = BLACK;
		}
		else											// all others WHITE
		{
			next[i] = WHITE;
		}
	}
	memcpy(cp, next, ARRAY_SIZE);			// copy new generation back into caArray
}
