#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(int argc, char *argv[]) {
    long long int factorial = 1;
    int nfois = 1;

    if (argc == 2) {
	int argInt;
	if (sscanf(argv[1], "%d", &argInt) == 0) {
		fprintf(stderr, "error: The argument must be an integer between 0 and 20\n");
                return 1;
	} else {
		if (argInt >= 0 && argInt <= 20) {
                while (nfois <= argInt) {
                        factorial *= nfois;
                        nfois++;
                }
                printf("%lld\n", factorial);
                return 0;
       		} else {
                	fprintf(stderr, "error: The argument must be an integer between 0 and 20\n");
                	return 1;
        	}
	}
    } else {
        fprintf(stderr, "error: Exactly one argument must be provided\n");
        return 1;
    }

}

