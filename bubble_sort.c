#include "algorithms.h"
static void bubble_sort(int *arr, int count) {
	if (count < 2) return;
	for (int i = 0; i < count - 1; i++) {
		for(int j = 0; j < count -1 -i; j++) {
			if (arr[j] > arr[j + 1]) {
				int tmp = arr[j];
				arr[j] = arr[j + 1];
				arr[j + 1] = tmp;
			}
		}
	}
}

const SortingAlgorithm bubbleSort = {
	.name = "bubble",
	.sort = bubble_sort,
};
