#include "algorithms.h"
static void selection_sort(int *arr, int count) {
	if (count < 2) return;
	for (int i = 0; i < count - 1; i++) {
		int min_idx = i;
		for (int j = i + 1; j < count; j++) {
			if (arr[j] < arr[min_idx]) {
				min_idx = j;
			}
		}
		if (min_idx != i) {
			int tmp = arr[i];
			arr[i] = arr[min_idx];
			arr[min_idx] = tmp;
		}
	}
}

const SortingAlgorithm selectionSort = {
	.name = "selection",
	.sort = selection_sort,
};
