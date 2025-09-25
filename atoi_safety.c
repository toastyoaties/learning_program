/****************************************************************************************************
 * Name: atoi_safety.c                                                                              *
 * File creation date: 2024-12-13		                                                            *
 * 1.0 date: 2024-12-13		                                                                        *
 * Last modification date: 2024-12-13	                                                            *
 * Author: Ryan Wells                                                                               *
 * Purpose: Checks whether a string is safe to be passed into atoi().                               *
 ****************************************************************************************************/
#include <stdbool.h>
#include <limits.h>
#include <string.h>

#define STRINGIZED_INT_MAX STRINGIZE2(INT_MAX)
#define STRINGIZE2(x) STRINGIZE(x)
#define STRINGIZE(x) #x

bool is_atoi_safe(char *str)
{
	bool too_big = false;
	int max_len = strlen(STRINGIZED_INT_MAX);
	int len = strlen(str);
	if (len > max_len) // Greater length invalidation
	{
		too_big = true;
	}
	else if (len == max_len) // Same length invalidation
	{
		for (int i = 0; i < max_len; i++)
		{
			if (str[i] - '0' > STRINGIZED_INT_MAX[i] - '0')
			{
				too_big = true;
				break;
			}
		}
	}

	return !too_big;
}