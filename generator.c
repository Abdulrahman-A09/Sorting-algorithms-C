#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
	FILE *DATA = fopen("data.txt", "w");
	if (DATA == NULL) return 1;
	srand((unsigned)time(NULL));
	for (int i = 10000; i > 0; i--) {
		int min = 0;
		int max = 1000000000;
		int randomnum = (rand() % max) + min;
		fprintf(DATA, "%d ", randomnum);
	}
	fclose(DATA);
	return 0;
}
