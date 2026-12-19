#include <stdio.h>
#include <stdlib.h>
#include <time.h>

static void write_array(const char *path, int *arr, int n) {
	FILE *f = fopen(path, "w");
	if (!f) { perror(path); return; }
	for (int i = 0; i < n; i++)
		fprintf(f, "%d ", arr[i]);
	fclose(f);
}

int main(void) {
	srand((unsigned)time(NULL));
	int sizes[] = { 1000, 10000, 100000 };
	int n_sizes = sizeof sizes / sizeof sizes[0];
	for (int s = 0; s < n_sizes; s++) {
		int n = sizes[s];
		int *arr = malloc(n * sizeof *arr);
		for (int i = 0; i < n; i++)
			arr[i] = (int)((unsigned)rand() % 1000000000u);
		char path[64];
		snprintf(path, sizeof path, "data_random_%d.txt", n);
		write_array(path, arr, n);
		for (int i = 0; i < n; i++) arr[i] = i;
		snprintf(path, sizeof path, "data_sorted_%d.txt", n);
		write_array(path, arr, n);
		for (int i = 0; i < n; i++) arr[i] = n - 1 - i;
		snprintf(path, sizeof path, "data_reverse_%d.txt", n);
		write_array(path, arr, n);
		for (int i = 0; i < n; i++) arr[i] = 42;
		snprintf(path, sizeof path, "data_equal_%d.txt", n);
		write_array(path, arr, n);
		free(arr);
	}
	return 0;
}
