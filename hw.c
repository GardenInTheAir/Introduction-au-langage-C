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

/**
  * @brief supprimer les mots trouvés dans le grid par lignes
  * @param struct Grid grid la grille contenant les lettres
  * @param int line le numéro de la ligne où le premier lettre du mot est trouvé
  * @param int column le numéro de colonne où le premier lettre du mot est trouvé
  * @param int wordLength la longueur du mot trouvé
 */
void eliminateWordSearchLine (struct Grid *grid, int line, int column, int wordLength) {
	int removeUntil = column + wordLength;
	for (; column < removeUntil; column++) {
		grid->letters[line][column] = '-';
	};
};

/**
  * @brief supprimer les mots trouvés dans le grid par columns
  * @param struct Grid grid la grille contenant les lettres
  * @param int line le numéro de la ligne où le premier lettre du mot est trouvé
  * @param int column le numéro de colonne où le premier lettre du mot est trouvé
  * @param int wordLength la longueur du mot trouvé
 */
void eliminateWordSearchColumn (struct Grid *grid, int line, int column, int wordLength) {
	int removeUntil = line + wordLength;
	for (; line < removeUntil; line++) {
		grid->letters[line][column] = '-';
	};
};

/**
  * @brief supprimer les mots trouvés dans le grid en diagonal droit
  * @param struct Grid grid la grille contenant les lettres
  * @param int line le numéro de la ligne où le premier lettre du mot est trouvé
  * @param int column le numéro de colonne où le premier lettre du mot est trouvé
  * @param int wordLength la longueur du mot trouvé
 */
void eliminateWordRightDiagonalDown (struct Grid *grid, int line, int column, int wordLength) {
	int removeLineUntil = line +  wordLength;
	for (; line < removeLineUntil; line++) {
		grid->letters[line][column] = '-';
		column--;
	};
};

void eliminateWordRightDiagonalUp (struct Grid *grid, int line, int column, int wordLength) {
	int removeLineUntil = line -  wordLength;
	for (; line > removeLineUntil; line--) {
		grid->letters[line][column] = '-';
		column--;
	};
};

/**
  * @brief supprimer les mots trouvés dans le grid en diagonal gauche
  * @param struct Grid grid la grille contenant les lettres
  * @param int line le numéro de la ligne où le premier lettre du mot est trouvé
  * @param int column le numéro de colonne où le premier lettre du mot est trouvé
  * @param int wordLength la longueur du mot trouvé
 */
void eliminateWordLeftDiagonalDown (struct Grid *grid, int line, int column, int wordLength) {
	int removeLineUntil = line + wordLength;
	for (; line < removeLineUntil; line++) {
		grid->letters[line][column] = '-';
		column++;
	};
};

void eliminateWordLeftDiagonalUp (struct Grid *grid, int line, int column, int wordLength) {
	int removeLineUntil = line - wordLength;
	for (; line > removeLineUntil; line--) {
		grid->letters[line][column] = '-';
		column++;
	};
};

/**
  * @brief recherche de gauche à droite
  * @param struct InfosWord infosWord un mot de la list de mots à chercher
  * @param struct Grid grid la grille contenant les lettres
  * @return int 1 si le mot est trouvé, 0 sinon.
 */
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
				eliminateWordSearchLine(grid,gridLine,gridCol,wordLength);
				printf("Found left to right '%s' in grid at line %u, column %u\n", infosWord->word, gridLine, gridCol);
				return 1;
			};
		};
	};
	return 0;
};

/**
  * @brief recherche de droite à gauche
  * @param struct InfosWord infosWord un mot de la list de mots à chercher
  * @param struct Grid grid la grille contenant les lettres
  * @return int 1 si le mot est trouvé, 0 sinon.    
 */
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
				eliminateWordSearchLine(grid,gridLine,gridCol-wordLength+1,wordLength);
				printf("Found right to left '%s' in grid at line %u, column %u\n", infosWord->word, gridLine, gridCol);
				return 1;
			};
		};
	};
	return 0;
};

/**
  * @brief recherche de haut en bas
  * @param struct InfosWord infosWord un mot de la list de mots à chercher
  * @param struct Grid grid la grille contenant les lettres
  * @return int 1 si le mot est trouvé, 0 sinon.    
 */
int searchTopBottom(struct Grid *grid, struct InfosWord *infosWord) {
	int wordLength = infosWord->length;
	for (unsigned int gridCol = 0; gridCol < grid->order; gridCol++) {
		for (unsigned int gridLine = 0; gridLine <= (grid->order-wordLength); gridLine++) {
			bool found = true;
			
			for (int i = 0; i < wordLength; i++) {
				if (grid->letters[gridLine+i][gridCol] != infosWord->word[i]){
					found = false;
					break;
				};
			};
			
			if (found) {
				eliminateWordSearchColumn (grid, gridLine, gridCol, wordLength);
				printf("Found top to bottom '%s' in grid at line %u, column %u\n", infosWord->word, gridLine, gridCol);
				return 1;
			};
		};
	};
	return 0;
};

/**
  * @brief recherche de bas en haut
  * @param struct InfosWord infosWord un mot de la list de mots à chercher
  * @param struct Grid grid la grille contenant les lettres
  * @return int 1 si le mot est trouvé, 0 sinon.    
 */
int searchBottomTop (struct Grid *grid, struct InfosWord *infosWord) {
	int wordLength = infosWord->length;
	for (unsigned int gridCol = 0; gridCol < grid->order; gridCol++) {
		for (int gridLine = (grid->order-1); gridLine >= (wordLength-1); gridLine--) {
			bool found = true;
			
			for (int i = 0; i < wordLength; i++) {
				if (grid->letters[gridLine-i][gridCol] != infosWord->word[i]){
					found = false;
					break;
				};
			};
			
			if (found) {
				eliminateWordSearchColumn (grid, gridLine-wordLength+1, gridCol, wordLength);
				printf("Found bottom to top '%s' in grid at line %u, column %u\n", infosWord->word, gridLine, gridCol);
				return 1;
			};
		};
	};
	return 0;
};

/**
  * @brief recherche diagonal dans le grid de haut-gauche au bas-droite
  * @param struct InfosWord infosWord un mot de la list de mots à chercher
  * @param struct Grid grid la grille contenant les lettres
  * @return int 1 si le mot est trouvé, 0 sinon.    
 */
int searchDiagonalLeftDown (struct Grid *grid, struct InfosWord *infosWord) {
	int wordLength = infosWord->length;
	for (unsigned int gridLine = 0; gridLine <= (grid->order-wordLength); gridLine++) {
		for (unsigned int gridCol = 0; gridCol <= (grid->order-wordLength); gridCol++) {
			bool found = true;
			
			for (int i = 0; i < wordLength; i++) {
				if (grid->letters[gridLine+i][gridCol+i] != infosWord->word[i]){
					found = false;
					break;
				};
			};
			
			if (found) {
				eliminateWordLeftDiagonalDown(grid, gridLine, gridCol, wordLength);
				printf("Found diagonal left down '%s' in grid at line %u, column %u\n", infosWord->word, gridLine, gridCol);
				return 1;
			};
		};
	};
	return 0;
};

/**
  * @brief recherche diagonal dans le grid de haut-droite au bas-gauche
  * @param struct InfosWord infosWord un mot de la list de mots à chercher
  * @param struct Grid grid la grille contenant les lettres
  * @return int 1 si le mot est trouvé, 0 sinon.    
 */
int searchDiagonalRightDown (struct Grid *grid, struct InfosWord *infosWord) {
	int wordLength = infosWord->length;
	for (unsigned int gridLine = 0; gridLine <= (grid->order-wordLength); gridLine++) {
		for (unsigned int gridCol = (wordLength-1); gridCol < grid->order; gridCol++) {
			bool found = true;
			
			for (int i = 0; i < wordLength; i++) {
				if (grid->letters[gridLine+i][gridCol-i] != infosWord->word[i]){
					found = false;
					break;
				};
			};
			
			if (found) {
				eliminateWordRightDiagonalDown(grid, gridLine, gridCol, wordLength);
				printf("Found diagonal right down '%s' in grid at line %u, column %u\n", infosWord->word, gridLine, gridCol);
				return 1;
			};
		};
	};
	return 0;
};

int searchDiagonalLeftUp (struct Grid *grid, struct InfosWord *infosWord) {
	int wordLength = infosWord->length;
	for (unsigned int gridLine = (wordLength-1); gridLine < grid->order; gridLine++) {
		for (unsigned int gridCol = 0; gridCol <= (grid->order-wordLength); gridCol++) {
			bool found = true;
			
			for (int i = 0; i < wordLength; i++) {
				if (grid->letters[gridLine-i][gridCol+i] != infosWord->word[i]){
					found = false;
					break;
				};
			};
			
			if (found) {
				eliminateWordLeftDiagonalUp(grid, gridLine, gridCol, wordLength);
				printf("Found diagonal left up '%s' in grid at line %u, column %u\n", infosWord->word, gridLine, gridCol);
				return 1;
			};
		};
	};
	return 0;
};

int searchDiagonalRightUp (struct Grid *grid, struct InfosWord *infosWord) {
	int wordLength = infosWord->length;
	for (unsigned int gridLine = (wordLength-1); gridLine < grid->order; gridLine++) {
		for (unsigned int gridCol = (wordLength-1); gridCol < grid->order; gridCol++) {
			bool found = true;
			
			for (int i = 0; i < wordLength; i++) {
				if (grid->letters[gridLine-i][gridCol-i] != infosWord->word[i]){
					found = false;
					break;
				};
			};
			
			if (found) {
				eliminateWordRightDiagonalUp(grid, gridLine, gridCol, wordLength);
				printf("Found diagonal right up '%s' in grid at line %u, column %u\n", infosWord->word, gridLine, gridCol);
				return 1;
			};
		};
	};
	return 0;
};


void showRemainingLetters(struct Grid *grid) {
	printf("===> Le mot caché est : ");
	for (unsigned int line = 0; line < grid->order; line++) {
		for (unsigned int column = 0; column < grid->order; column++) {
			if (grid->letters[line][column] != '-') {
				printf("%c", grid->letters[line][column]);
			};
		};
	};
	printf("\n");
};

void searchWords (struct LookedUpWords *lookedUpWords, struct Grid *grid, struct InfosWord *infosWord, int countLookedUpWords) {
	int found = 0;
	for (int line = 0; line < countLookedUpWords; line++) {
		infosWord->length = getLengthWord(lookedUpWords,line);
		infosWord->word = concatenateLetters(lookedUpWords, infosWord->length, line);
		printf("lengthWord line %d = %d\n", line, infosWord->length);
		printf("infosWord.word = %s\n", infosWord->word);
		
		found += searchLeftRight(grid, infosWord);
		found += searchRightLeft(grid, infosWord);
		found += searchTopBottom(grid, infosWord);
		found += searchBottomTop(grid, infosWord);
		found += searchDiagonalLeftDown(grid, infosWord);
		found += searchDiagonalRightDown(grid, infosWord);
		found += searchDiagonalLeftUp(grid, infosWord);
		found += searchDiagonalRightUp(grid, infosWord);
		if (found != 0) {
			for (int column = 0; column < infosWord->length; column++) {
				lookedUpWords->letters[line][column] = '-';
			};
		};
		found = 0;
	};
};

/*bool allWordsAreFound(struct LookedUpWords *lookedUpWords, int countLookedUpWords) {
	for (int i = 0; i < countLookedUpWords; i++) {
		if (lookedUpWords->letters[i][0] != '-') {
			return false;
		};
	};
	return true;
};*/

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
	/*while (!allWordsAreFound(&lookedUpWords, countLookedUpWords)) {
		searchWords(&lookedUpWords, &grid, &infosWord, countLookedUpWords);
	};*/
	searchWords(&lookedUpWords, &grid, &infosWord, countLookedUpWords);
	showRemainingLetters(&grid);
	
	
	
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














