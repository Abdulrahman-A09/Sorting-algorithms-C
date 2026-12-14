#include "algorithms.h"
#include <stdlib.h>
#include <string.h>
static void merge(int *arr, int *tmp, int low, int mid, int high) {
	for (int i = low; i <= high; i++) {
		tmp[i] = arr[i];
	}
	int left_half = low;
	int right_half = mid + 1;
	int i = low;
	while (left_half <= mid && right_half <= high) {
		if (tmp[left_half] <= tmp[right_half]) {
			arr[i++] = tmp[left_half++];
		} else {
			arr[i++] = tmp[right_half++];
		}
	}
	while (left_half <= mid) {
		arr[i++] = tmp[left_half++];
	}
	while (right_half <= high) {
		arr[i++] = tmp[right_half++];
	}
}

static void split(int *arr, int *tmp, int low, int high) {
	if (low >= high) return;
	int mid = low + (high - low) / 2;
	split(arr, tmp, low, mid);
	split(arr, tmp, mid + 1, high);
	merge(arr, tmp, low, mid, high);
}

static void merge_sort(int *arr, int count) {
	if (count < 2) return;
	int *tmp = malloc((size_t)count * sizeof *tmp);
	if (!tmp) return;
	split(arr, tmp, 0, count - 1);
	free(tmp);
}
const SortingAlgorithm mergeSort = {
	.name = "merge",
	.sort = merge_sort,
};
