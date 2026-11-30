#ifndef BARS_H
#define BARS_H

#define NUM_BARS 50

extern int g_bars[NUM_BARS];

void Bars_Shuffle(int *bars, int count);
void Bars_Draw(HDC hdc, RECT clientRect, const int *bars, int count,
	int hlA, int hlB);
void Bars_LogToFile(const char *path, const int *bars, int count);

#endif
