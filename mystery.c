/*
 * Ce programme lit un texte en entrée standard et lui enlève les espaces blanches au début
 * et à la fin sur chaque ligne.
 * @author : Professeurs du cours INF3135 (Gnagnely Serge Dogny et Alexandre Blondin Massé)
 * 		et réfactorisé par Nour ABDOU (ABDN81590007)
 * @date : October 17th, 2023
 * 
 */

#include <ctype.h>
#include <stdio.h>
#include <string.h>


/*
 * @brief This function removes the whitespaces at the start of a given line.
 * @param char *line the line we want to modify
 * 
 */
void removeStartingWhitespaces(char *line) {
	char *start = line;
	
	while (isspace(*start) && *start != '\0') {
		start++;
	};
	memmove(line, start, strlen(start)+1);
};

/*
 * @brief This function removes the whitespaces at the end of a given line.
 * @param char *line the line we want to modify
 * 
 */
void removeEndingWhitespaces(char *line) {
	char *end = line + strlen(line) - 1;
	
	while (end > line && isspace(*end)) {
		end--;
	};
	*(end+1) = '\0';
};

/*
 * @brief This function executes the above functions.
 * 
 */
int main(void) {
  char inputLine[4096];
  
  while (fgets(inputLine,sizeof(inputLine),stdin)) {
    removeStartingWhitespaces(inputLine);
    removeEndingWhitespaces(inputLine);
    
    puts(inputLine);
  }
  return 0;
}





