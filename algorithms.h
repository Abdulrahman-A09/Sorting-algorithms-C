#ifndef ALGORITHMS_H
#define ALGORITHMS_H

typedef struct {
	const char *name;
	void (*sort)(int *arr, int count);
} SortingAlgorithm;

extern const SortingAlgorithm bubbleSort;
extern const SortingAlgorithm selectionSort;
extern const SortingAlgorithm insertionSort;
extern const SortingAlgorithm mergeSort;
extern const SortingAlgorithm quickSort;
#endif
