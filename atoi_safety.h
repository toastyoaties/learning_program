/****************************************************************************************************
 * Name: atoi_safety.h                                                                              *
 * File creation date: 2024-12-13		                                                            *
 * 1.0 date: 2024-12-13		                                                                        *
 * Last modification date: 2024-12-28	                                                            *
 * Author: Ryan Wells                                                                               *
 * Purpose: Header file for atoi_safety.c                                                           *
 ****************************************************************************************************/
#ifndef ATOI_SAFETY_H
#define ATOI_SAFETY_H 
#include <stdbool.h>
// Validate whether a null-terminated string is safe to pass to atoi():
bool is_atoi_safe(char *str);
	// Returns true if str is safe to pass to atoi(). Returns false otherwise.
#endif