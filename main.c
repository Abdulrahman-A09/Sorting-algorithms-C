#define UNICODE
#define _UNICODE
#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "bars.h"
#include "sorting.h"

#define IDT_SORT 1

typedef struct {
	const SortAlgorithm *algo;
	int i, j;
	int stepCount;
	int running;
	int finished;

	LARGE_INTEGER freq;
	LARGE_INTEGER tStart, tEnd;
	LARGE_INTEGER animAccum;
	double totalMs;
	double sortMs;
} SortState;

static SortState g_state;
static HWND g_hwnd;



LRESULT CALLBACK WindowProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam) {
	switch (uMsg) {
		case WM_DESTROY:
			PostQuitMessage(0);
			return 0;
		case WM_PAINT:
			PAINTSTRUCT ps;
			HDC hdc = BeginPaint(hwnd, &ps);
			FillRect(hdc, &ps.rcPaint, (HBRUSH)(COLOR_WINDOW + 1));
			EndPaint(hwnd, &ps);
			return 0;
	}
	return DefWindowProc(hwnd, uMsg, wParam, lParam);
}

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nCmdShow){
	const wchar_t CLASS_NAME[] = L"MAIN WINDOW";
	
	// FIRST: Register window
	WNDCLASS wc = {0};
	wc.lpfnWndProc = WindowProc;
	wc.hInstance = hInstance;
	wc.lpszClassName = CLASS_NAME;
	wc.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);
	wc.hCursor = LoadCursor(NULL, IDC_ARROW);
	RegisterClass(&wc);
	
	// SECOND: Create window
	HWND hwnd = CreateWindowEx(
		0, CLASS_NAME, L"SORTING ALGORITHIMS IN C", WS_OVERLAPPEDWINDOW, CW_USEDEFAULT, CW_USEDEFAULT, 800, 600, NULL, NULL, hInstance, NULL);

	if(hwnd==NULL) return 0;

	// THIRD: Display window
	ShowWindow(hwnd, nCmdShow);

	// FOURTH: Message loop
	MSG msg;
	while(GetMessage(&msg, NULL, 0, 0) > 0) {
		TranslateMessage(&msg);
		DispatchMessage(&msg);
	}
	return msg.wParam;
}

