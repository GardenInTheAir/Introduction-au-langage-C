#include <stdio.h>
#include <stdlib.h>

int main(int argc, char *argv[]) {
    int factorial = 1;
    int nfois = 1;

    if (argc == 2) {
	printf("grand if: ton nombre d'argument est %d\n", argc);
	printf("grand if: ton argument est %s\n", argv[1]);
        int argInt = atoi(argv[1]);

	if (argInt >= 0 && argInt <= 20) {
		printf("if: ton argument est %s\n", argv[1]);
		while (nfois <= argInt) {
                	factorial *= nfois;
                	nfois++;
		}
		printf("factorial= %d\n", factorial);
		return 0;

        } else {
		printf("else: ton argument est %s\n", argv[1]);
		printf("else: error: the argument must be an integer between 0 and 20\n");
		return 1;
	}

    } else {
	printf("grand else: ton nombre d'argument est %d\n", argc);
        printf("grand else: error: exactly one argument must be provided\n");
        return 1;
    }

}

