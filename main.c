#include "algorithms.h"
#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#include <stdio.h>
#include <time.h>

int main(int argc, char *argv[]) {
	if (argc < 3) return 1;
	const SortingAlgorithm *list[] = {
		&bubbleSort, &selectionSort, &insertionSort, &mergeSort,
	};
	const SortingAlgorithm *found[4] = {NULL};
	for(int i = 1; i < argc - 1; i++) {
		for(char *c = argv[i]; *c; c++) {
			*c = tolower((unsigned char)*c);
		}
	}
	for (int i = 1; i < argc - 1; i++) {
		if (strcmp("bubble", argv[i]) == 0) {
			found[0] = &bubbleSort;
		} else if (strcmp("insertion", argv[i]) == 0) {			
			found[1] = &insertionSort;
		} else if (strcmp("merge", argv[i]) == 0) {
			found[2] = &mergeSort;
		} else if (strcmp("selection", argv[i]) == 0) {
			found[3] = &selectionSort;
		} else {return 1;}
	}
	const char *filename = argv[argc - 1];
	FILE *file_pointer = fopen(filename, "r");
	if (!file_pointer) return 1;
	size_t size_of_array = 2, amount = 0;
	int *arr = malloc(size_of_array * sizeof *arr);
	int number;
	while (fscanf(file_pointer, "%d", &number) == 1) {
		if (amount == size_of_array) {
			size_of_array *= 2;
			int *tmp = realloc(arr, size_of_array * sizeof *tmp);
			if (!tmp) {
				free(arr);
				fclose(file_pointer);
				return 1;
			}
			arr = tmp;
		}
		arr[amount++] = number;
	}
	fclose(file_pointer);
	for (int i = 0; i < 4; i++) {
		if (!found[i]) continue;
		int *copy_of_array = malloc(amount * sizeof *copy_of_array);
		struct timespec time_before, time_after;
		clock_gettime(CLOCK_MONOTONIC, &time_before);
		for(int reruns = 100; reruns > 0; reruns--){
			memcpy(copy_of_array, arr, amount * sizeof *copy_of_array);
			found[i]->sort(copy_of_array, amount);
		}
		clock_gettime(CLOCK_MONOTONIC, &time_after);
		double total_ms = (time_after.tv_sec - time_before.tv_sec) * 1000 + (time_after.tv_nsec - time_before.tv_nsec) / 1000000.0;
		double avg_ms = total_ms / 100;
		free(copy_of_array);
		printf("%s:    %lfms\n", found[i]->name, avg_ms);
	}
	free(arr);
	return 0;
}
