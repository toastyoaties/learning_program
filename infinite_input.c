/****************************************************************************************************
 * Name: infinite_input.c                                                                           *
 * File creation date: 2024-02-22		                                                            *
 * 1.0 date: 2024-10-18		                                                                        *
 * Last modification date: 2024-12-14	                                                            *
 * Author: Ryan Wells                                                                               *
 * Purpose: Allows infinitely long input with minimal fuss. See end for further notes.              *
 ****************************************************************************************************/
#include "infinite_input.h"
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

typedef struct input_c
{
    int c;
    struct input_c *next_c;
} Input_C;

void free_input(Input_C *root);

char *get_user_input(char *prompt)
{
	(void) printf("%s", prompt);
	return get_partial_input(stdin, '\n');
}

char *get_full_input(FILE *stream)
{
	return get_partial_input(stream, EOF);
}

char *get_partial_input(FILE *stream, int char_to_stop_at)
{
    Input_C *root_c = NULL;
    int character = 0;
    int character_count = 0;

    while ((character = fgetc(stream)) != EOF && character != char_to_stop_at)
    {
        Input_C *c = malloc(sizeof(Input_C));
        if (c == NULL)
        {
            free_input(root_c);
            return NULL;
        }
        c->c = character;
        c->next_c = NULL;

        if (root_c == NULL)
            root_c = c;
        else
        {
            Input_C *attach_point = root_c;
            while (attach_point->next_c != NULL)
                attach_point = attach_point->next_c;
            attach_point->next_c = c;
        }

        character_count++;
    }

    char *input = malloc(sizeof(char) * (character_count + 1));
    if (input == NULL)
    {
        free_input(root_c);
        return NULL;
    }
    Input_C *current = root_c;
    for (int index = 0; index < character_count; index++)
    {
        *(input + index) = current->c;
        current = current->next_c;
    }
    input[character_count] = '\0';
    free_input(root_c);

    return input;
}

void free_input(Input_C *root)
{
    if (root == NULL)
        return;
    free_input(root->next_c);
    free(root);
    return;
}

/**********************************************************************************************
 * Further development: Currently, calling get_input() requires the later use of free().	  *
 * It would be neater to come up with a way to remove the need								  *
 * for any further interaction once get_input() is called.									  *
 **********************************************************************************************/