#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include "bars.h"

#define BAR_WIDTH 12
#define BAR_GAP   4

int g_bars[NUM_BARS];

void Bars_Shuffle(int *bars, int count) {
	for(int i = 0; i < count; i++)
		bars[i] = 20 + rand() % 500;
}

void Bars_Draw(HDC hdc, RECT rc, const int *bars, int count, int h1A, int h1B) {
	int totalWidth = count * (BAR_WIDTH + BAR_GAP);
	int startX = (rc.right - totalWidth) / 2;
	if (startX < 10) startX = 10;

	for (int i = 0; i < count; i++) {
		int x = startX + i *(BAR_WIDTH + BAR_GAP);
		int top = rc.bottom - bars[i];

		COLORREF color;
		if (i == h1A || i == h1B) color = RGB(250,0,0);
		else if (h1A >= 0) color = RGB(0,0,250);
		else color = RGB(0,250,0);

		HBRUSH brush = CreateSolidBrush(color);
		RECT barRect = { x, top, x + BAR_WIDTH, rc.bottom };
		FillRect(hdc, &barRect, brush);
		DeleteObject(brush);
	}
}

void Bars_LogToFile(const char *path, const int *bars, int count) {
	FILE *f = fopen(path, "w");
	if (!f) return;
	for (int i = 0; i < count; i++) fprintf(f, "%d\n", bars[i]);
	fclose(f);
}
