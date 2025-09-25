/****************************************************************************************************
 * Name: infinite_input.h                                                                           *
 * File creation date: 2024-02-22		                                                            *
 * 1.0 date: 2024-10-18		                                                                        *
 * Last modification date: 2024-12-14	                                                            *
 * Author: Ryan Wells                                                                               *
 * Purpose: Header file for forever_input.c                                                         *
 ****************************************************************************************************/
#ifndef INFINITE_INPUT_H
#define INFINITE_INPUT_H 
#include <stdio.h>
// Get user input from stdin:
char *get_user_input(char *prompt);
	// Returns NULL upon failure. Return value must be freed after use.

// Get entire input from any stream:
char *get_full_input(FILE *stream);
	// Returns NULL upon failure. Return value must be freed after use.
	// Standard streams: stdin, stdout, stderr

// Get partial input from any stream:
char *get_partial_input(FILE *stream, int char_to_stop_at);
	// Returns NULL upon failure. Return value must be freed after use.
	// Standard streams: stdin, stdout, stderr
	// char_to_stop_at is consumed when reached, but is not stored.
#endif