// To compile with updated sqlite3 (3.47.2) instead of mac default sqlite3 (3.43.2):
//		clang -o version version.c -I/opt/homebrew/opt/sqlite3/include


#include <sqlite3.h>
#include <stdio.h>

int main(void)
{
	(void) printf("%s\n", SQLITE_VERSION);

	return 0;
}