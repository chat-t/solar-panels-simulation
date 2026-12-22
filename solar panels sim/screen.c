#include "utils.h"
#include "screen.h"

void makeWindowFit() {
	HANDLE hStdout = GetStdHandle(STD_OUTPUT_HANDLE);
	CONSOLE_SCREEN_BUFFER_INFO info;
	SMALL_RECT srctWindow;
	if (!GetConsoleScreenBufferInfo(hStdout, &info)) {
		printf("some error idk:\n%d", GetLastError());
	}
	srctWindow = info.srWindow;
	int height = srctWindow.Bottom - srctWindow.Top + 1;
	int width = srctWindow.Right - srctWindow.Left + 1;
	if (height < HEIGHT) {
		int diff = HEIGHT - height + 1;
		srctWindow.Bottom += diff;
	}
	if (width < WIDTH) {
		int diff = WIDTH - width + 1;
		srctWindow.Right += diff;
	}
	if (!SetConsoleWindowInfo(hStdout, false, &srctWindow)) {
		fprintf(stderr, "SetConsoleWindow: %d", GetLastError());
	}
}