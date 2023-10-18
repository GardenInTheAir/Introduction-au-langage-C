/*
 * Ce programme trouve le mot caché dans une grille carrée en éliminant de la grille 
 * les mots de la liste fournie.
 * @author : Nour ABDOU (ABDN81590007)
 * @date : October 17th, 2023
 *
 */

#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h> 
#include <ctype.h>

// Maximum permitted order for the grid
#define MAX_ORDER 12

// A grid
struct Grid {
	unsigned int order;
	char letters[MAX_ORDER][MAX_ORDER];
};

// List of looked up words
struct LookedUpWords {
	char letters[50][MAX_ORDER];
};

// Informations of a word of the looked up words
struct InfosWord {  
   char * word;
   int length;
};

/*
 * @brief fills the stdin in a 2d table passed as a parameter
 * @param char stdinStorage[50][MAX_ORDER] the 2d table where we store the stdin
 *
 */
void fillStdinStorage(char stdinStorage[50][MAX_ORDER]) {
	int lineNumber = 0;
	char line[14];
	while (fgets(line, sizeof(line), stdin) != NULL) {	
		strcpy(stdinStorage[lineNumber], line);
		lineNumber++;
	};
};

/*
 * @brief removes all unrecognized chars inserted in a line starting at a certain column 
 * @param char stdinStorage[50][MAX_ORDER] the 2d table to be cleaned
 * @param int line the line we are cleaning
 * @param int column the column at which we are starting to clean
 *
 */
void removeFromLine(char stdinStorage[50][MAX_ORDER], int line, int column){
	for (;column < (int) sizeof(stdinStorage[line]);column++) {
		stdinStorage[line][column] = '-';
	};
};

/*
 * @brief removes the remaining lines by removing all unrecognized chars (other than 'A' to 'Z')
 * 		inserted starting from a given line untill line = MAX_ORDER  
 * @param char stdinStorage[50][MAX_ORDER] the 2d table to be cleaned
 * @param int line the line where we are starting cleaning
 *
 */
void removeRemainingLines(char stdinStorage[50][MAX_ORDER], int line) {
	for (; line < 50; line++) {
		for (int column = 0; column < (int) sizeof(stdinStorage[line]); column++) {
			stdinStorage[line][column] = '-';
		};
	};
};

/*
 * @brief cleans up the stdinStorage by only leaving the chars form 'A' to 'Z'
 * @param char stdinStorage[50][MAX_ORDER] the 2d table to be cleaned
 *
 */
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

/*
 * @brief sets the order of a grid
 * @param struct Grid *grid the grid that we are initializing its order
 * @param char stdinStorage[50][MAX_ORDER] the 2d table that gives us the order
 *
 */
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

/*
 * @brief fill up the letters of a grid
 * @param struct Grid *grid the grid we are filling
 * @param char stdinStorage[50][MAX_ORDER] the table we are copying data from to put in the grid
 *
 */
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

/*
 * @brief find the count of words we are looking for in a grid
 * @param char stdinStorage[50][MAX_ORDER] where we have the data initialy stored to find out 
 * 		how many words we are looking for in the grid
 * @param int order the order of our grid
 * @return int wordCount words count
 *
 */
int findCountLookedUpWords(char stdinStorage[50][MAX_ORDER], int order) {
	int wordCount = 0;
	for (int i = order; i < 50; i++) {
		if (stdinStorage[i][0] == '-') {
			break;
		};
		wordCount++;
	};
	return wordCount;
};

/*
 * @brief fill the list of looked up words
 * @param struct LookedUpWords *lookedUpWords the table we are filling
 * @param char stdinStorage[50][MAX_ORDER] the table from which we are copying data
 * @param int startCopyAt the line at which we start copiying from the stdinStorage
 * @param int linesCount the number of words we are looking for
 *
 */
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

/*
 * @brief get the length of a word
 * @param struct LookedUpWords *lookedUpWords table of looked up words
 * @param int line the line that has the word
 * @return int length the length of the word
 *
 */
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

/*
 * @brief concatenate letters together to make a string
 * @param struct LookedUpWords *lookedUpWords the table where we take the letters to concatenate
 * @param int wordLength length of the word
 * @param int line the line at which we pick the word to concatenate
 * @return char * result the concatenated word
 *
 */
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
  * @brief supprimer les mots trouvés dans le grid en diagonal droit-haut à gauche-bas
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

/**
  * @brief supprimer les mots trouvés dans le grid en diagonal droit-bas à gauche-haut
  * @param struct Grid grid la grille contenant les lettres
  * @param int line le numéro de la ligne où le premier lettre du mot est trouvé
  * @param int column le numéro de colonne où le premier lettre du mot est trouvé
  * @param int wordLength la longueur du mot trouvé
 */
void eliminateWordRightDiagonalUp (struct Grid *grid, int line, int column, int wordLength) {
	int removeLineUntil = line -  wordLength;
	for (; line > removeLineUntil; line--) {
		grid->letters[line][column] = '-';
		column--;
	};
};

/**
  * @brief supprimer les mots trouvés dans le grid en diagonal gauche-haut à droite-bas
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

/**
  * @brief supprimer les mots trouvés dans le grid en diagonal gauche-bas à droite-haut
  * @param struct Grid grid la grille contenant les lettres
  * @param int line le numéro de la ligne où le premier lettre du mot est trouvé
  * @param int column le numéro de colonne où le premier lettre du mot est trouvé
  * @param int wordLength la longueur du mot trouvé
 */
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
				return 1;
			};
		};
	};
	return 0;
};

/**
  * @brief recherche diagonal dans le grid de bas-gauche au haut-droite
  * @param struct InfosWord infosWord un mot de la list de mots à chercher
  * @param struct Grid grid la grille contenant les lettres
  * @return int 1 si le mot est trouvé, 0 sinon.    
 */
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
				return 1;
			};
		};
	};
	return 0;
};

/**
  * @brief recherche diagonal dans le grid de bas-droite au haut-gauche
  * @param struct InfosWord infosWord un mot de la list de mots à chercher
  * @param struct Grid grid la grille contenant les lettres
  * @return int 1 si le mot est trouvé, 0 sinon.    
 */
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
				return 1;
			};
		};
	};
	return 0;
};

/*
 * @brief apply all kinds of research the grid looking
 * @param struct Grid *grid where we search
 * @param struct InfosWord *infosWord where we take the words to search for
 * @return int found is 0 if the word was not found. if found, found is greater 0
 *
 */
int doAllKindOfSearch (struct Grid *grid, struct InfosWord *infosWord) {
	int found = 0;
	found += searchLeftRight(grid, infosWord);
	found += searchRightLeft(grid, infosWord);
	found += searchTopBottom(grid, infosWord);
	found += searchBottomTop(grid, infosWord);
	found += searchDiagonalLeftDown(grid, infosWord);
	found += searchDiagonalRightDown(grid, infosWord);
	found += searchDiagonalLeftUp(grid, infosWord);
	found += searchDiagonalRightUp(grid, infosWord);
	return found;
};

/*
 * @brief removes found word from the table of looke up words
 * @param struct LookedUpWords *lookedUpWords the table containing the looked up word
 * @param struct Grid *grid where we search the word
 * @param struct InfosWord *infosWord informations of the looked up word
 * @param int countLookedUpWords the total count of looked up words
 *
 */
void removeFoundLookedUpWords (struct LookedUpWords *lookedUpWords, struct Grid *grid, struct InfosWord *infosWord, int countLookedUpWords) {
	int found = 0;
	for (int line = 0; line < countLookedUpWords; line++) {
		infosWord->length = getLengthWord(lookedUpWords,line);
		infosWord->word = concatenateLetters(lookedUpWords, infosWord->length, line);
		found = doAllKindOfSearch(grid, infosWord);
		if (found != 0) {
			for (int column = 0; column < infosWord->length; column++) {
				lookedUpWords->letters[line][column] = '-';
			};
		};
		found = 0;
	};
};

/*
 * @brief shows the remaining letters in the grid, which forms the hidden word
 * @param struct Grid *grid where we collecte the remaining letters
 *
 */
void showRemainingLetters(struct Grid *grid) {
	for (unsigned int line = 0; line < grid->order; line++) {
		for (unsigned int column = 0; column < grid->order; column++) {
			if (grid->letters[line][column] != '-') {
				printf("%c", grid->letters[line][column]);
			};
		};
	};
	printf("\n");
};

/*
 * @brief executes all of the above function in order to find and show the hidden word of a grid
 *
 */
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
	fillGrid(&grid, stdinStorage);
	
	// fill the lookedUpWords
	countLookedUpWords = findCountLookedUpWords(stdinStorage, grid.order);
	fillLookedUpWords(&lookedUpWords, stdinStorage, grid.order, countLookedUpWords);
	
	// take each line of the lookedUpWords list to looke it up in the grid
	removeFoundLookedUpWords(&lookedUpWords, &grid, &infosWord, countLookedUpWords);
	showRemainingLetters(&grid);
	
	
	return 0;
};














