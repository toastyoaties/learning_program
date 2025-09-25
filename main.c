/****************************************************************************************************
 * Name: main.c                                                                          *
 * File creation date: 2024-12-04		                                                                    *
 * 1.0 date: not reached		                                                                            *
 * Last modification date: 2024-12-28	                                                                    *
 * Author: Ryan Wells                                                                                          *
 * Purpose: The entry point for a program intended to be used to teach myself
 *			any subject I wish, via quizzing, flashcards, etc.
 *			My aim is to iterate on this program indefinitely, continually improving it
 *			to increase its capabilities as needed and as desired.                                                                                         *
 ****************************************************************************************************/

/* Preprocessing Directives (#include) */
#include "infinite_input.h"
#include "atoi_safety.h"
#include <stdio.h>
#include <ctype.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>

/* Preprocessing Directives (#define) */
#define STARTER_TEXT "/* S */\nDefault Subject\n/* Q0 */\nThis is an example question.\nTo test, type the answer and press ENTER.\nThe answer is \"answer\".\n/* A */\nanswer\n/* Q1 */\nThis is an example flashcard.\nThis is side one.\nPress ENTER to see side two.\n/* A */\nThis is side two of the example flashcard.\nPress ENTER to move on.\n/* S */\nDefault Subject 2\n/* Q0 */\nThis is an example question for subject 2.\nThe answer is \"answer2\".\n/* A */\nanswer2\n"
#define CLEAR_CONSOLE (void) printf("\033[H\033[2J\033[3J") // ANSI escapes for clearing screen and scrollback.

/* Type Definitions */
typedef struct q_node {
	int q_id; // IDs start at 0.
	struct q_node *next_q;
	int q_type; // (0) Q with single, type-in answer. (1) Flashcard with front info and back info.
	char *str1; // Type 0: Question; Type 1: Card front.
	char *str2; // Type 0: Answer to check against; Type 1: Card back.
} Q_Node;
typedef struct subject_node {
	char *subject_name;
	int subject_id; // IDs start at 0.
	int num_qs;
	struct subject_node *next_subject;
	Q_Node *root_q;
} Subject_Node;
typedef struct content {
	Subject_Node *root_subject;
	int num_subjects;
} Content;

/* Declarations of External Variables */

/* Prototypes for non-main functions */
Content *initialize_content_struct(void);
bool load_content(Content *cp);
bool detect_label(int c, bool *slash, bool *asterisk, bool *space);
bool create_file();
Subject_Node *new_snode(void);
Q_Node *new_qnode(void);
void free_everything(Content *cp);
void free_subjects(Subject_Node *root);
void free_qs(Q_Node *root);
bool main_menu(Content *cp);
bool validate(char *user_input, int min, int max);
bool study_subject(int subject_id, Content *cp);
int ask_q(Q_Node *qp, Subject_Node *sn);

/* Definition of main */
/*****************************************************************************************
 * main:                Purpose:                                                         *
 *                      Parameters (and the meaning of each):                            *
 *                      Return value:                                                    *
 *                      Side effects (such as modifying external variables,              *
 *                          printing to stdout, or exiting the program):                 *
 *****************************************************************************************/
int main(void)
{
	bool quit = false;
	Content *cp = NULL;

	// Declare variable to hold content.
	cp = initialize_content_struct();
	if (cp == NULL)
	{
		quit = true;
	}

	// Load Topics and Questions/Lessons from file.
	quit = load_content(cp);

	while (!quit)
	{
		// Initiate main menu loop:
		//	- Option: Select desired topic of study
		//  - Option: Exit program
		quit = main_menu(cp);
	}

	free_everything(cp);
	return 0;
}


/* Definitions of other functions */
/*****************************************************************************************
 * name_of_function:    Purpose:                                                         *
 *                      Parameters (and the meaning of each):                            *
 *                      Return value:                                                    *
 *                      Side effects (such as modifying external variables,              *
 *                          printing to stdout, or exiting the program):                 *
 *****************************************************************************************/
Content *initialize_content_struct(void)
{
	Content *cp = malloc(sizeof(Content));
	if (cp == NULL)
		return NULL;
	cp->root_subject = NULL;
	cp->num_subjects = 0;
	return cp;
}

bool load_content(Content *cp)
{
	int y_n = 0;
	bool quit = false;
	int c = 0;
	bool slash, asterisk, space, label; slash = asterisk = space = label = false;
	int fseek_return = 0;
	int fclose_return = 0;
	long q_offset = 0;
	long a_offset = 0;
	long end_offset = 0;
	long current_offset = 0;
	int newlines = 0;
	char *pre_str_1 = NULL;
	char *pre_str_2 = NULL;
	char *pre_str_3 = NULL;
	bool answer_complete = false;
	Subject_Node *snode = NULL;
	Q_Node *qnode = NULL;
	FILE *content_file = fopen("learning_content.txt", "r");
	if (content_file == NULL)
	{
		(void) puts("Could not locate content file; create new blank content file instead? (y/n)");
		do
		{
			y_n = tolower(getchar());
			while (getchar() != '\n');
		} while (y_n != 'y' && y_n != 'n');
		if (y_n == 'n')
			return true;
		quit = create_file();
		if (quit)
			return true;

		// Now try to open newly created file:
		content_file = fopen("learning_content.txt", "r");
		if (content_file == NULL)
		{
			(void) puts("Newly created file could not be opened.");
			return true;
		}
	}

	/* Load content and close file */
	while(c != EOF)
	{
		c = fgetc(content_file);

		// Label handling:
		if (label)
		{
			label = false;
			// free(pre_str_1);
			// free(pre_str_2);
			// free(pre_str_3);
			// pre_str_1 = pre_str_2 = pre_str_3 = NULL;

			switch(c)
			{
				case 'S':
					cp->num_subjects++;
					if (cp->num_subjects == INT_MAX)
					{
						(void) puts("Too many subjects to load.");
						return true;
					}
					while ((c = fgetc(content_file)) != '\n');
					snode = new_snode();
					if (snode == NULL)
					{
						(void) puts("No memory left to create new snode.");
						return true;
					}
					snode->subject_id = cp->num_subjects - 1;
					if (cp->root_subject == NULL)
					{
						cp->root_subject = snode;
					}
					else
					{
						Subject_Node *attach_point = cp->root_subject;
						while (attach_point->next_subject != NULL)
							attach_point = attach_point->next_subject;
						attach_point->next_subject = snode;
					}
					snode->subject_name = get_partial_input(content_file, '\n');
					break;
				case 'Q':
					// If snode is null, file is misformatted; quit. Else, snode is current subject.
					if (snode == NULL)
					{
						(void) puts("File is misformatted; Question was reached before a Subject was declared.");
						return true;
					}
					snode->num_qs++;
					if (snode->num_qs == INT_MAX)
					{
						(void) puts("Too many questions to load.");
						return true;
					}
					qnode = new_qnode();
					if (qnode == NULL)
					{
						(void) puts("No memory left to create new qnode.");
						return true;
					}
					qnode->q_id = snode->num_qs - 1;
					qnode->q_type = fgetc(content_file) - '0'; // Converting digit character into equivalent int.
					while ((c = fgetc(content_file)) != '\n');
					q_offset = ftell(content_file);
					if (snode->root_q == NULL)
					{
						snode->root_q = qnode;
					}
					else
					{
						Q_Node *attach_point = snode->root_q;
						while (attach_point->next_q != NULL)
							attach_point = attach_point->next_q;
						attach_point->next_q = qnode;
					}
					break;
				case 'A':
					//import str1 and str2
					// If qnode is null, file is misformatted; quit. Else, qnode is current question.
					if (qnode == NULL)
					{
						(void) puts("File is misformatted; Answer was reached before a Question was declared.");
						return true;
					}
					while ((c = fgetc(content_file)) != '\n');
					a_offset = ftell(content_file);
					// Count newlines between q_offset & a_offset. This minus 1 is num of newlines to end of str1.
					fseek_return = fseek(content_file, q_offset, SEEK_SET);
					if (fseek_return != 0)
					{
						(void) puts("File position indicator could not be returned to appropriate offset.");
						return true;
					}
					current_offset = q_offset;
					while (current_offset < a_offset)
					{
						while ((c = fgetc(content_file)) != '\n');
						newlines++;
						current_offset = ftell(content_file);
					}
					newlines -= 1;
					fseek_return = fseek(content_file, q_offset, SEEK_SET);
					if (fseek_return != 0)
					{
						(void) puts("File position indicator could not be returned to appropriate offset.");
						return true;
					}
					while (newlines > 0)
					{
						if (pre_str_1 == NULL)
						{
							pre_str_1 = get_partial_input(content_file, '\n');
							newlines--;
						}
						else if (pre_str_2 == NULL)
						{
							pre_str_2 = get_partial_input(content_file, '\n');
							newlines--;
						}
						else
						{
							pre_str_3 = malloc(strlen(pre_str_1) + 1 + strlen(pre_str_2) + 1 + 1); // +1s are for two newlines and a terminating null
							if (pre_str_3 == NULL)
							{
								free(pre_str_1);
								free(pre_str_2);
								(void) puts("No memory to create pre_str_3.");
								return true;
							}
							pre_str_3[0] = '\0';
							strcat(strcat(strcat(strcat(pre_str_3, pre_str_1), "\n"), pre_str_2), "\n");
							free(pre_str_1);
							free(pre_str_2);
							// free(pre_str_3);
							pre_str_1 = pre_str_3;
							pre_str_2 = pre_str_3 = NULL;
						}
					}
					if (pre_str_2 == NULL)
					{
						qnode->str1 = pre_str_1;
					}
					else
					{
						qnode->str1 = malloc(strlen(pre_str_1) + 1 + strlen(pre_str_2) + 1 + 1);
						if (qnode->str1 == NULL)
						{
							free(pre_str_1);
							free(pre_str_2);
							(void) puts("No memory to create qnode->str1.");
							return true;
						}
						qnode->str1[0] = '\0';
						strcat(strcat(strcat(strcat(qnode->str1, pre_str_1), "\n"), pre_str_2), "\n");
						free(pre_str_1);
						free(pre_str_2);
						pre_str_1 = pre_str_2 = NULL;
					}
//Debugging:
printf("qnode->str1: %s\n", qnode->str1);
while ((c = getchar()) != '\n' && c != EOF); // Wait for Enter and gobble input.
;
					// Return to a_offset to import str2.
					fseek_return = fseek(content_file, a_offset, SEEK_SET);
					if (fseek_return != 0)
					{
						(void) puts("File position indicator could not be returned to appropriate offset.");
						return true;
					}
					while (c != EOF && !answer_complete)
					{
						c = fgetc(content_file);
						if (label || c == EOF)
						{
							answer_complete = true;
							newlines = 0; // hopefully an unnecessary line
							end_offset = ftell(content_file);
							fseek_return = fseek(content_file, a_offset, SEEK_SET);
							if (fseek_return != 0)
							{
								(void) puts("File position indicator could not be returned to appropriate offset.");
								return true;
							}
							current_offset = a_offset;
							while (current_offset < end_offset)
							{
								while ((c = fgetc(content_file)) != '\n');
								newlines++;
								current_offset = ftell(content_file);
							}
							if (label)
							{
								label = false;
							}
							newlines--;
							fseek_return = fseek(content_file, a_offset, SEEK_SET);
							if (fseek_return != 0)
							{
								(void) puts("File position indicator could not be returned to appropriate offset.");
								return true;
							}
							while (newlines > 0)
							{
								if (pre_str_1 == NULL)
								{
									pre_str_1 = get_partial_input(content_file, '\n');
									newlines--;
								}
								else if (pre_str_2 == NULL)
								{
									pre_str_2 = get_partial_input(content_file, '\n');
									newlines--;
								}
								else
								{
									pre_str_3 = malloc(strlen(pre_str_1) + strlen(pre_str_2) + 1);
									if (pre_str_3 == NULL)
									{
										free(pre_str_1);
										free(pre_str_2);
										(void) puts("No memory to create pre_str_3.");
										return true;
									}
									pre_str_3[0] = '\0';
									strcat(strcat(pre_str_3, pre_str_1), pre_str_2);
									free(pre_str_1);
									free(pre_str_2);
									pre_str_1 = pre_str_3;
									pre_str_2 = pre_str_3 = NULL;
								}
							}
							if (pre_str_2 == NULL)
							{
								qnode->str2 = pre_str_1;
							}
							else
							{
								qnode->str2 = malloc(strlen(pre_str_1) + strlen(pre_str_2) + 1);
								if (qnode->str2 == NULL)
								{
									free(pre_str_1);
									free(pre_str_2);
									(void) puts("No memory to create qnode->str1.");
									return true;
								}
								qnode->str2[0] = '\0';
								strcat(strcat(qnode->str2, pre_str_1), pre_str_2);
								free(pre_str_1);
								free(pre_str_2);
								pre_str_1 = pre_str_2 = NULL;
							}
						}
						label = detect_label(c, &slash, &asterisk, &space);
					}
//Debugging:
printf("qnode->str2: %s\n", qnode->str2);
while ((c = getchar()) != '\n' && c != EOF); // Wait for Enter and gobble input.
;
					answer_complete = false;
					// Return to a_offset to scan for next Q or S label.
					fseek_return = fseek(content_file, a_offset, SEEK_SET);
					if (fseek_return != 0)
					{
						(void) puts("File position indicator could not be returned to appropriate offset.");
						return true;
					}
					break;
				default:
					(void) puts("Unknown switch case.");
					return true;
					break;
			}
		}

		label = detect_label(c, &slash, &asterisk, &space);
	}

	fclose_return = fclose(content_file);
	if (fclose_return == EOF)
	{
		(void) puts("Error closing new file.");
		return true;
	}

	return false;
}

bool detect_label(int c, bool *slash, bool *asterisk, bool *space)
{
		switch(c)
		{
			case '/':
				*slash = true;
				break;
			case '*':
				if (*slash)
				{
					*asterisk = true;
				}
				else
				{
					*slash = false;
				}
				break;
			case ' ':
				if (*slash && *asterisk)
				{
					*space = true;
				}
				else
				{
					*slash = *asterisk = false;
				}
				break;
		}

		if (*slash && *asterisk && *space)
		{
			*slash = *asterisk = *space = false;
			return true;
		}
		return false;
}

bool create_file()
{
	int fclose_return = 0;
	int fputs_return = 0;
	// if created file is NULL, there may not be room on computer. return true to quit.
	FILE *new_file = fopen("learning_content.txt", "w");
	if (new_file == NULL)
	{
		(void) puts("File could not be created. Check memory usage.");
		return true;
	}
	fputs_return = fputs(STARTER_TEXT, new_file);
	if (fputs_return == EOF)
	{
		(void) puts("Error writing to blank file.");
		return true;
	}
	fclose_return = fclose(new_file);
	if (fclose_return == EOF)
	{
		(void) puts("Error closing new file.");
		return true;
	}
	return false;
}

Subject_Node *new_snode(void)
{
	Subject_Node *n = malloc(sizeof(Subject_Node));
	if (n == NULL)
		return n;
	n->subject_name = NULL;
	n->subject_id = -1;
	n->num_qs = 0;
	n->next_subject = NULL;
	n->root_q = NULL;

	return n;
}

Q_Node *new_qnode(void)
{
	Q_Node *n = malloc(sizeof(Q_Node));
	if (n == NULL)
		return n;
	n->q_id = -1;
	n->next_q = NULL;
	n->q_type = -1;
	n->str1 = NULL;
	n->str2 = NULL;

	return n;
}

void free_everything(Content *cp)
{
	free_subjects(cp->root_subject);
	free(cp);
	return;
}

void free_subjects(Subject_Node *root)
{
    if (root == NULL)
        return;
    free_subjects(root->next_subject);
	free(root->subject_name);
	free_qs(root->root_q);
    free(root);
    return;
}

void free_qs(Q_Node *root)
{
	if (root == NULL)
		return;
	free_qs(root->next_q);
	free(root->str1);
	free(root->str2);
	free(root);
	return;
}

bool main_menu(Content *cp)
{
	int menu_option = -1;
	int subject_count = cp->num_subjects;
	char *user_selection = NULL;
	bool valid = false;
	bool quit = false;
	Subject_Node *current_subject = cp->root_subject;

	CLEAR_CONSOLE;
	(void) puts("Main Menu:");
	(void) puts("0. Exit program");
	while (subject_count > 0)
	{
		(void) printf("%d. Study %s\n", current_subject->subject_id + 1, current_subject->subject_name);
		current_subject = current_subject->next_subject;
		subject_count--;
	}

	do
	{
		user_selection = get_user_input("Enter a menu option number: ");
		valid = validate(user_selection, 0, cp->num_subjects);
		if (!valid)
		{
			(void) puts("Invalid menu selection. Please enter a valid menu option number.");
		}
	} while (!valid);

	menu_option = atoi(user_selection);
	free(user_selection);

	if (menu_option == 0)
	{
		quit = true;
	}
	else
	{
		quit = study_subject(menu_option - 1, cp);
	}

	return quit;
}

bool validate(char *user_input, int min, int max)
{
	int len = strlen(user_input);
	bool valid = true;
	int conversion = 0;
	for (int i = 0; i < len; i++)
	{
		if (!isdigit(user_input[i]))
		{
			valid = false; break;
		}
	}
	if (valid)
	{
		if (!is_atoi_safe(user_input))
		{
			valid = false;
		}
		else
		{
			conversion = atoi(user_input);
			if (conversion < min || conversion > max)
			{
				valid = false;
			}
		}
	}

	return valid;
}

bool study_subject(int subject_id, Content *cp)
{
	int q_return = -1;
	int c = 0;

	//Find current subject:
	Subject_Node *current_subject = cp->root_subject;
	while (current_subject->subject_id != subject_id)
	{
		if (current_subject->next_subject == NULL)
		{
			// Something is very wrong; abort.
			return true;
		}
		current_subject = current_subject->next_subject;
	}

	Q_Node *current_q = current_subject->root_q;
	while (current_q != NULL)
	{
		q_return = ask_q(current_q, current_subject);
		switch(q_return)
		{
			default:
				(void) puts("q_return produced invalid switch case. Aborting.\n");
				return true;
				break;
			case 0: // Fast Quit
				return true;
			case 1: // Main Menu
				return false;
			case 2: // Wrong answer
				(void) printf("Wrong answer. Correct answer:\n\t\t%s\n", current_q->str2);
				while ((c = getchar()) != '\n' && c != EOF); // Wait for Enter and gobble input.
				break;
			case 3: // Right answer
				(void) printf("Correct.\n");
				while ((c = getchar()) != '\n' && c != EOF); // Wait for Enter and gobble input.
				break;
			case 4: // Flip card
				(void) puts("\n\nFlash Card, Side B:\n\t\t");
				(void) printf("%s\n\n", current_q->str2);
				while ((c = getchar()) != '\n' && c != EOF); // Wait for Enter and gobble input.
				break;
		}
	}

	return false;
}
/*
typedef struct q_node {
	int q_id; // IDs start at 0.
	struct q_node *next_q;
	int q_type; // (0) Q with single, type-in answer. (1) Flashcard with front info and back info.
	char *str1; // Type 0: Question; Type 1: Card front.
	char *str2; // Type 0: Answer to check against; Type 1: Card back.
} Q_Node;
typedef struct subject_node {
	char *subject_name;
	int subject_id; // IDs start at 0.
	int num_qs;
	struct subject_node *next_subject;
	Q_Node *root_q;
} Subject_Node;
*/

int ask_q(Q_Node *qp, Subject_Node *sn)
{
	int return_value = -1;
	char *user_input = NULL;
	bool valid = false;
	int c = 0;

	CLEAR_CONSOLE;
	(void) printf("Subject Name: %s | Question Number: %d out of %d\nType \"\\m\" for main menu or \"\\q\" to fast quit.\n", sn->subject_name, qp->q_id + 1, sn->num_qs);
	(void) puts("\n\n");

	if (qp->q_type == 0) // type-in answer
	{
		(void) printf("%s\n", qp->str1);
	}
	else if (qp->q_type == 1) // flash card
	{
		(void) puts("Flash Card, Side A:\n\t\t");
		(void) printf("%s\n\n[Press Enter to Flip Card]\n", qp->str1);
	}
	else //unknown q_type
	{
		return -1;
	}

	// Get and Parse Valid User Input
	do
	{
		user_input = get_user_input("> ");
		if (strcmp(user_input, "\\q") == 0)
		{
			return_value = 0;
			valid = true;
		}
		else if (strcmp(user_input, "\\m") == 0)
		{
			return_value = 1;
			valid = true;
		}
		else if (qp->q_type == 1 /* Flash Card */ && strcmp(user_input, "\n") == 0)
		{
			return_value = 4;
			valid = true;
		}
		else if (qp->q_type == 0 /* type-in answer */ && strcmp(user_input, qp->str2) == 0) // Right answer
		{
			return_value = 3;
			valid = true;
		}
		else if (qp->q_type == 0 /* type-in answer */ && strcmp(user_input, qp->str2) != 0) // Wrong answer
		{
			return_value = 2;
			valid = true;
		}
		else
		{
			free(user_input);
			(void) puts("Invalid command.\n");
			while ((c = getchar()) != '\n' && c != EOF); // Wait for Enter and gobble input.
		}
	} while (!valid);

	free(user_input);

	return return_value;
}

/*
 * Further work:
 * - Use a sqlite db for the subjects and questions, instead of a txt file
 * - GUI
 * - Full support for unicode
 * - an editor to add content without editing the learning_content.txt file
 * - an error code system that always pushes back to main to interpret the error code pre-quit.
 * 		- an error code system module that can be incorporated into any project
 * - int q_type would be better as an enum
 * - rewrite in new languages I learn
 */