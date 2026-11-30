#include "sorting.h"

static void bubble_sort(int *arr, int count,
                        void (*onStep)(int, int, void *), void *ctx) {
	for (int i = 0; i < count - 1; i++) {
		for (int j = 0; j < count - 1 - i; j++) {
			onStep(j, j + 1, ctx);              /* animation hook */
			if (arr[j] > arr[j + 1]) {
				int tmp     = arr[j];
				arr[j]      = arr[j + 1];
				arr[j + 1]  = tmp;
			}
		}
	}
}

const SortAlgorithm g_bubbleSort = {
	.name = "bubble",
	.sort = bubble_sort,
};
