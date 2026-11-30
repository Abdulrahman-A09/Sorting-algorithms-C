
#ifndef SORTING_H
#define SORTING_H

typedef struct {
	const char *name;
		/* Sort `count` ints in place. `step` is an out-param the caller polls
		 * to drive animation: the algorithm stores the indices it's currently
		 * touching. Return when done. */
	void (*sort)(int *arr, int count,
			void (*onStep)(int i, int j, void *ctx), void *ctx);
} SortAlgorithm;

// Registry — returns NULL if name unknow.
const SortAlgorithm *Sort_Get(const char *name);
void Sort_List(void);

// Bubble sort lives here
extern const SortAlgorithm g_bubbleSort;
#endif
