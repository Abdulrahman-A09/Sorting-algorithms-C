#include <string.h>
#include <stdio.h>
#include "sorting.h"

static const SortAlgorithm *const g_registry[] = {
	&g_bubbleSort,
    	//add any other sorting algorithm with this syntax: &your_sorting_algorithim,
	
};

#define REG_COUNT (sizeof(g_registry)/sizeof(g_registry[0]))
const SortAlgorithm *Sort_Get(const char *name) {
	for (size_t i = 0; i < REG_COUNT; i++)
		if (strcmp(g_registry[i]->name, name) == 0)
			return g_registry[i];
	return NULL;
}

void Sort_List(void) {
	for (size_t i = 0; i < REG_COUNT; i++)
        	printf("  - %s\n", g_registry[i]->name);
}
