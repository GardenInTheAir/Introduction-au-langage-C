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
	char letters[MAX_ORDER][MAX_ORDER];
	bool found;
};

// int findOrder(){};
// struct Grid fillGrid(){};

int main(void) {
	struct Grid grid;
	char line[13]; // chaque ligne a au plus 12 char (lettres) + char "\n"
	char stdInputStorage[100][13]; // to store the std input data
	
	// TODO: À mettre dans fonction findOrder()
	// find order and store 1st line in stdInputStorage
	if (fgets(line, sizeof(line), stdin) != NULL) {
		// traiter les lignes lue au stdin
		grid.order = strlen(line)-1; // strlen de la ligne - 1 pour ne pas compter le
						// char "\n" à la fin de chaque ligne
		printf("1st line is : %s\n", line);
		printf("line length is : %d\n", grid.order);
		strcpy(stdInputStorage[0], line);
	}
	
	// set the grid letters to the found order
	// grid.letters[order][order];
	
	
	// ====================================================
	// TODO: À mettre dans fonction repositionFilePointer()
	// since i already read the first line to determine the order of the grid, I
	// reposition the file pointer to the beginning of the input stream again to
	// fill my grid
	/*
	if (fseek(stdin, 0, SEEK_SET) != 0) {
		perror("Error rewinding stdin");
		return 1;
	};*/
	//=====================================================
	
	// store the rest of the input in the stdInputStorage
	unsigned int numberLine = 0;
	while (fgets(line, sizeof(line), stdin) != NULL) {	
		strcpy(stdInputStorage[numberLine+1], line);
		numberLine++;
	};
	
	// fill the grid en se basant sur le stdInputStorage
	for (unsigned int i = 0; i < grid.order; i++) {
		for (unsigned int column = 0; column < grid.order; column++) {
			grid.letters[i][column] = stdInputStorage[i][column];
		};
	};
	
	
	// TODO: À mettre dans fonction fillGrid()
	// fill the grid with the lettrers of each line from the stdin untill we reach the
	// number of lines of the order
	// unsigned int numberLine = 0;
	/*while (numberLine < grid.order && fgets(line, sizeof(line), stdin) != NULL) {	
		for (unsigned int column = 0; column < grid.order; column++) {
			grid.letters[numberLine][column] = line[column];
		};
		numberLine++;
	};*/
	
	// show the grid with its positions
	printf("GRID :\n");
	for (unsigned int i = 0; i < grid.order; i++) {
		printf("numberLine i = %d : ", i);
		for (unsigned int j = 0; j < grid.order; j++) {
			printf("%c ( %d ) ", grid.letters[i][j], j);
		};
		printf("\n");
	};
	
	return 0;
}














