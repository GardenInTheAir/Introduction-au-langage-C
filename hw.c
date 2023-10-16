#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h> 
#include <ctype.h> // int isupper(c), int isspace(c)

#define MAX_ORDER 12

struct Grid {
	unsigned int order;
	char letters[MAX_ORDER][MAX_ORDER];
};

struct LookedUpWords {
	char letters[50][MAX_ORDER];
	//bool found[50][MAX_ORDER];
};

struct InfosWord {  
   char * word;
   int length;
};

void fillStdinStorage(char stdinStorage[50][MAX_ORDER]) {
	int lineNumber = 0;
	char line[14];
	while (fgets(line, sizeof(line), stdin) != NULL) {	
		strcpy(stdinStorage[lineNumber], line);
		lineNumber++;
	};
};

void removeFromLine(char stdinStorage[50][MAX_ORDER], int line, int column){
	for (;column < (int) sizeof(stdinStorage[line]);column++) {
		stdinStorage[line][column] = '-';
	};
};

void removeRemainingLines(char stdinStorage[50][MAX_ORDER], int line) {
	for (; line < 50; line++) {
		for (int column = 0; column < (int) sizeof(stdinStorage[line]); column++) {
			stdinStorage[line][column] = '-';
		};
	};
};

void cleanStdinStorage(char stdinStorage[50][MAX_ORDER]) {
	for (unsigned int line = 0; line < 50; line++) {
		if (isupper(stdinStorage[line][0])) {
			for (unsigned int column = 0; column < (int) sizeof(stdinStorage[line]); column++) {
				if (stdinStorage[line][column] == '\n') {
					removeFromLine(stdinStorage,line,column);
					break;
				};
			};
		} else {
			removeRemainingLines(stdinStorage, line);
			break;
		};
	};
};

void setGridOrder (struct Grid *grid, char stdinStorage[50][MAX_ORDER]) {
	int order = 0;
	for (int i = 0; i < (int) strlen(stdinStorage[0]); i++) {
		if (stdinStorage[0][i] == '-' || order == 12) {
			break;
		};
		order++;
	};
	grid->order = order;
};

int getGridOrder (struct Grid *grid) {
	return grid->order;
};

void fillGrid (struct Grid *grid, char stdinStorage[50][MAX_ORDER]){
	for (unsigned int i = 0; i < grid->order; i++) {
		for (int column = 0; column < MAX_ORDER; column++) {
			grid->letters[i][column] = stdinStorage[i][column];
		};
	};
	for (int i = grid->order; i < MAX_ORDER; i++) {
		for (int column = 0; column < MAX_ORDER; column++) {
			grid->letters[i][column] = '-';
		};
	};
};

int findCountLookedUpWords(char stdinStorage[50][MAX_ORDER], int order) {
	int lineCount = 0;
	for (int i = order; i < 50; i++) {
		if (stdinStorage[i][0] == '-') {
			break;
		};
		lineCount++;
	};
	return lineCount;
};



void fillLookedUpWords (struct LookedUpWords *lookedUpWords, char stdinStorage[50][MAX_ORDER], int startCopyAt, int linesCount){
	int fillAt = 0;
	for (int i = startCopyAt; i < (startCopyAt + linesCount); i++) {
		for (int column = 0; column < MAX_ORDER; column++) {
			lookedUpWords->letters[fillAt][column] = stdinStorage[i][column];
		};
		fillAt++;
	};
	for (int i = linesCount; i < 50; i++) {
		for (int column = 0; column < MAX_ORDER; column++) {
			lookedUpWords->letters[i][column] = '-';
		};
	};
};

int getLengthWord(struct LookedUpWords *lookedUpWords, int line){
	int length = 0;
	for (int column = 0; column < (int) strlen(lookedUpWords->letters[line]); column++) {
		if (lookedUpWords->letters[line][column] == '-' || length == 12) {
			break;
		};
		length++;
	};
	return length;
};

char* concatenateLetters (struct LookedUpWords *lookedUpWords, int wordLength, int line) {
	char* result = (char*) malloc(wordLength);
	
	for (int i = 0; i < wordLength; i++) {
		result[i] = lookedUpWords->letters[line][i];
	};
	result[wordLength] = '\0';
	
	return result;
};

void eliminateWord (struct Grid *grid, int line, int column, struct InfosWord *infosWord) {
	int removeUntil = column + infosWord->length;
	for (; column < removeUntil; column++) {
		grid->letters[line][column] = '-';
	};
};

int searchLeftRight (struct Grid *grid, struct InfosWord *infosWord) {
	int wordLength = infosWord->length;
	for (unsigned int gridLine = 0; gridLine < grid->order; gridLine++) {
		for (unsigned int gridCol = 0; gridCol <= (grid->order-wordLength); gridCol++) {
			bool found = true;
			
			for (int i = 0; i < wordLength; i++) {
				if (grid->letters[gridLine][gridCol+i] != infosWord->word[i]){
					found = false;
					break;
				};
			};
			
			if (found) {
				eliminateWord(grid,gridLine,gridCol,infosWord);
				printf("Found left to right '%s' in grid at line %u, column %u\n", infosWord->word, gridLine, gridCol);
				return 1;
			};
		};
	};
	return 0;
};

int searchRightLeft (struct Grid *grid, struct InfosWord *infosWord) {
	int wordLength = infosWord->length;
	for (unsigned int gridLine = 0; gridLine < grid->order; gridLine++) {
		for (int gridCol = (grid->order-1); gridCol >= (wordLength-1); gridCol--) {
			bool found = true;
			
			for (int i = 0; i < wordLength; i++) {
				if (grid->letters[gridLine][gridCol-i] != infosWord->word[i]){
					found = false;
					break;
				};
			};
			
			if (found) {
				eliminateWord(grid,gridLine,gridCol-wordLength+1,infosWord);
				printf("Found right to left '%s' in grid at line %u, column %u\n", infosWord->word, gridLine, gridCol);
				return 1;
			};
		};
	};
	return 0;
};

int main(void) {
	struct Grid grid;
	struct LookedUpWords lookedUpWords;
	char stdinStorage[50][MAX_ORDER];
	int countLookedUpWords = 0;
	struct InfosWord infosWord;
	
	// save and clean saved stdin into stdinStorage to manipulate the input
	fillStdinStorage(stdinStorage);
	cleanStdinStorage(stdinStorage);
	
	// fill the grid
	setGridOrder(&grid, stdinStorage);
	printf("grid order = %d\n", grid.order);
	fillGrid(&grid, stdinStorage);
	
	// print grid
	printf("Grid :\n");
	for (int line = 0; line < MAX_ORDER; line++) {
		printf("line %d :", line);
		for (int column = 0; column < MAX_ORDER; column++) {
			printf(" |%c|", grid.letters[line][column]);
		};
		printf("\t(line length (sizeof = %d && strlen = %d))\n", (int) sizeof(grid.letters[line]), (int) strlen(grid.letters[line]));
	};
	
	// fill the lookedUpWords
	countLookedUpWords = findCountLookedUpWords(stdinStorage, grid.order);
	printf("count looked up words = %d\n", countLookedUpWords);
	fillLookedUpWords(&lookedUpWords, stdinStorage, grid.order, countLookedUpWords);
	
	// print lookedUpWords
	printf("Looked up words :\n");
	for (int line = 0; line < 50; line++) {
		printf("line %d :", line);
		for (int column = 0; column < MAX_ORDER; column++) {
			printf(" |%c|", lookedUpWords.letters[line][column]);
		};
		printf("\t(line length (sizeof = %d && strlen = %d))\n", (int) sizeof(lookedUpWords.letters[line]), (int) strlen(lookedUpWords.letters[line]));
	};
	
	// take each line of the lookedUpWords list to looke it up in the grid
	int found = 0;
	for (int line = 0; line < countLookedUpWords; line++) {
		infosWord.length = getLengthWord(&lookedUpWords,line);
		infosWord.word = concatenateLetters(&lookedUpWords, infosWord.length, line);
		printf("lengthWord line %d = %d\n", line, infosWord.length);
		printf("infosWord.word = %s\n", infosWord.word);
		
		found += searchLeftRight(&grid, &infosWord);
		found += searchRightLeft(&grid, &infosWord);
		/*searchTopBottom();
		searchBottomTop();
		searchDiagonalLeft();
		searchDiagolalRight();*/
		if (found != 0) {
			for (int column = 0; column < infosWord.length; column++) {
				lookedUpWords.letters[line][column] = '-';
			};
		};
		found = 0;
	};
	
	// print grid after elimination
	printf("Grid after elimination :\n");
	for (int line = 0; line < MAX_ORDER; line++) {
		printf("line %d :", line);
		for (int column = 0; column < MAX_ORDER; column++) {
			printf(" |%c|", grid.letters[line][column]);
		};
		printf("\t(line length (sizeof = %d && strlen = %d))\n", (int) sizeof(grid.letters[line]), (int) strlen(grid.letters[line]));
	};
	
	// print lookedUpWords after elimination
	printf("Looked up words after elimination :\n");
	for (int line = 0; line < 50; line++) {
		printf("line %d :", line);
		for (int column = 0; column < MAX_ORDER; column++) {
			printf(" |%c|", lookedUpWords.letters[line][column]);
		};
		printf("\t(line length (sizeof = %d && strlen = %d))\n", (int) sizeof(lookedUpWords.letters[line]), (int) strlen(lookedUpWords.letters[line]));
	};
	
	
	return 0;
};














