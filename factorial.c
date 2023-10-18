/*
 * Ce programme calcule le factoriel d'un nombre entre 0 et 20 inclusivement
 * @author : Nour ABDOU (ABDN81590007)
 * @date : October 17th, 2023
 *
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/*
 * @brief calcule le factoriel du nombre en paramètre
 * @param int n le nombre pour lequel on veut calculer le factoriel
 * @return long long int factorial le factoriel du nombre
 *
 */
long long int calculateFactorial(int n) {
    long long int factorial = 1;

    for (int i = 1; i <= n; i++) {
        factorial *= i;
    }

    return factorial;
}

/*
 * @brief execute all the functions above
 * @param int argc number of given arguments
 * @param char * argv[] list of the arguments
 * @return 0 if no errors, else returns 1
 *
 */
int main(int argc, char *argv[]) {
	// verifier le nombre d'argument entré 
    	if (argc != 2) {
        	fprintf(stderr, "error: Exactly one argument must be provided\n");
        	return 1;
    	};

	// verifier si l'argument est un nombre
    	int argInt;
    	if (sscanf(argv[1], "%d", &argInt) != 1) {
        	fprintf(stderr, "error: The argument must be an integer between 0 and 20\n");
        	return 1;
    	};

	// verifier si le nombre n'est pas entre 0 et 20
    	if (argInt < 0 || argInt > 20) {
        	fprintf(stderr, "error: The argument must be an integer between 0 and 20\n");
        	return 1;
    	};

    	long long int factorial = calculateFactorial(argInt);
    	printf("%lld\n", factorial);

    	return 0;
}

