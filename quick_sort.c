#include "algorithms.h"
#include <stdlib.h>
static int find_pivot(int *arr, int low, int high) {
	int mid = low + (high-low) / 2;
	int temporary;
	if (arr[low] > arr[mid]) {
		temporary = arr[low];
		arr[low] = arr[mid];
		arr[mid] = temporary;
	}
	if (arr[mid] > arr[high]) {
		temporary = arr[mid];
		arr[mid] = arr[high];
		arr[high] = temporary;
	}
	if (arr[low] > arr[mid]) {
		temporary = arr[low];
		arr[low] = arr[mid];
		arr[mid] = temporary;
	}
	return mid;
}

static void sort(int *arr, int low, int high) {
	if (low >= high) return;
	int l = low - 1;
	int r = high + 1;
	int pivot = arr[find_pivot(arr, low, high)];
	while (1) {
		do {
			l++;
		} while (arr[l] < pivot);
		do {
				r--;
		} while (arr[r] > pivot);
		if (l >= r) break;
		int temporary = arr[l];
		arr[l] = arr[r];
		arr[r] = temporary;
	}
	sort(arr, low, r);
	sort(arr, r + 1, high);
}

static void quick_sort(int *arr, int count) {
	if (count > 1) {
		sort(arr, 0, count - 1);
	}
}

const SortingAlgorithm quickSort = {
	.name = "quick",
	.sort = quick_sort,
};
