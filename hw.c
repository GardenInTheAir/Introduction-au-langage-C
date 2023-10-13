#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

#define MAX_ORDER 12

struct Grid {
	unsigned int order;
	char letters[MAX_ORDER][MAX_ORDER];
	bool picked[MAX_ORDER][MAX_ORDER];
};

struct LookedUpWords {
	char letters[100][MAX_ORDER];
	bool found[MAX_ORDER][MAX_ORDER];
};

void fillStdInputStorage(char stdInputStorage[100][13], char *line) {
	unsigned int numberLine = 0;
	while (fgets(line, sizeof(line), stdin) != NULL) {	
		strcpy(stdInputStorage[numberLine], line);
		numberLine++;
	};
};

void findOrder(struct Grid *grid, char stdInputStorage[100][13]){
	unsigned int orderCounter = 1;
	for (int i = 1; i <= (int) sizeof(stdInputStorage[0]); i++) {
		if (stdInputStorage[0][i] == '\n') {
			break;
		};
		orderCounter++;
	};
	grid->order = orderCounter;
	printf("1st line is : %s\n", stdInputStorage[0]);
	printf("line length is : %d\n", grid->order);
};

void fillGrid(struct Grid *grid, char stdInputStorage[100][13]){
	for (unsigned int i = 0; i < grid->order; i++) {
		for (unsigned int column = 0; column < grid->order; column++) {
			grid->letters[i][column] = stdInputStorage[i][column];
		};
	};
};

void fillLookedUpWords(struct LookedUpWords *lookedUpWords, char stdInputStorage[100][13]){
	int positionLineBreak = 0;
	int lineBreakCounter = 0;
	for (unsigned int i = 5; i < 100; i++) {
		for (unsigned int column = 0; column < strlen(stdInputStorage[i]); column++) {
			if (stdInputStorage[i][column] == '\n' && lineBreakCounter == 0){
				positionLineBreak = column;
				lineBreakCounter = 1;
			};
			lookedUpWords->letters[i][column] = stdInputStorage[i][column];
		};
	};
	cleanLookedUpWordsList(lookedUpWords, positionLineBreak);
};

void cleanLookedUpWordsList(struct LookedUpWords *lookedUpWords, int positionLineBreak) {
	for (unsigned int line = 0; line < 100; line++) {
		for (unsigned int column = positionLineBreak; column < strlen(lookedUpWords->letters[line]); column++) {
			lookedUpWords->letters[line][column] = '\0';
		};
	};
};

int main(void) {
	struct Grid grid;
	struct LookedUpWords lookedUpWords;
	char line[13]; // chaque ligne a au plus 12 char (lettres) + char "\n"
	char stdInputStorage[100][13]; // to store the std input data
	
	// find order of our input and fill our grid with the letters
	fillStdInputStorage(stdInputStorage, line);
	findOrder(&grid, stdInputStorage);
	fillGrid(&grid, stdInputStorage);
	
	// fill the letters of the lookedUpWords
	fillLookedUpWords(&lookedUpWords, stdInputStorage);
	
	// show the grid with its positions
	printf("GRID :\n");
	for (unsigned int i = 0; i < grid.order; i++) {
		printf("numberLine i = %d : ", i);
		for (unsigned int j = 0; j < grid.order; j++) {
			printf("%c ( %d ) ", grid.letters[i][j], j);
		};
		printf("\n");
	};
	
	// show the lookedUpWords with its positions
	printf("LOOKED UP WORDS :\n");
	for (unsigned int i = 5; i < 100; i++) {
		if (stdInputStorage[i][0] >= 'A' && stdInputStorage[i][0] <= 'Z') {
			printf("numberLine i = %d : ", i);
			for (unsigned int j = 0; j < strlen(lookedUpWords.letters[i]); j++) {
				printf("%c ( %d ) ", lookedUpWords.letters[i][j], j);
			};
			printf("\n");
		} else {
			break;
		};
		
	};
	
	return 0;
}














