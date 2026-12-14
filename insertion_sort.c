#include "algorithms.h"
static void insertion_sort(int *arr, int count) {
	if (count < 2) return;
	for (int i = 1; i < count; i++) {
		int tmp = arr[i];
		int j = i;
		while (j > 0 && arr[j - 1] > tmp) {
			arr[j] = arr[j - 1];
			arr[i] = arr[j];
			j--;
		}
		arr[j] = tmp;
	}
}

const SortingAlgorithm insertionSort = {
	.name = "insertion",
	.sort = insertion_sort,
};
