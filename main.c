#include "algorithms.h"
#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#include <stdio.h>
#include <time.h>

int main(int argc, char *argv[]) {
	if (argc < 3) return 1;
	const SortingAlgorithm *found[5] = {NULL};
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
		} else if (strcmp("quick", argv[i]) == 0) {
			found[4] = &quickSort;
		} else return 1;
	}
	const char *filename = argv[argc - 1];
	FILE *file = fopen(filename, "r");
	if (!file) return 1;
	size_t size_of_array = 2, amount = 0;
	int *arr = malloc(size_of_array * sizeof *arr);
	int number;
	while (fscanf(file, "%d", &number) == 1) {
		if (amount == size_of_array) {
			size_of_array *= 2;
			int *tmp = realloc(arr, size_of_array * sizeof *tmp);
			if (!tmp) {
				free(arr);
				fclose(file);
				return 1;
			}
			arr = tmp;
		}
		arr[amount++] = number;
	}
	fclose(file);
	time_t now = time(NULL);
	struct tm time = *localtime(&now);
	for (int i = 0; i < 5; i++) {
		if (!found[i]) continue;
		int *copy_of_array = malloc(amount * sizeof *copy_of_array);
		double total_ms = 0;
		for(int reruns = 100; reruns > 0; reruns--) {
			memcpy(copy_of_array, arr, amount * sizeof *copy_of_array);
			struct timespec time_before, time_after;
			clock_gettime(CLOCK_MONOTONIC, &time_before);
			found[i]->sort(copy_of_array, amount);
			clock_gettime(CLOCK_MONOTONIC, &time_after);
			total_ms += (time_after.tv_sec - time_before.tv_sec) * 1000.0 + (time_after.tv_nsec - time_before.tv_nsec) / 1000000.0;
		}
		double avg_ms = total_ms / 100.0;
		printf("%s:    %.3fms\n", found[i]->name, avg_ms);
		char output_file_name[128];
		snprintf(output_file_name, sizeof output_file_name, "%s_%02d_%02d_%04d_%02d_%02d.txt", found[i]->name, time.tm_mday, time.tm_mon + 1, time.tm_year + 1900, time.tm_hour, time.tm_min);
		FILE *output_file = fopen(output_file_name, "w");
		if (output_file) {
			for (size_t number = 0; number < amount; number++) {
				fprintf(output_file, "%d ", copy_of_array[number]);
			}
			fclose(output_file);
		}
		free(copy_of_array);
	}
	free(arr);
	return 0;
}
