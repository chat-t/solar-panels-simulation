#include "utils.h"
#include "simulator.h"
#include "renderer.h"
#include "screen.h"

char grid[HEIGHT][WIDTH];

int cursorPosX = 0;
int cursorPosY = 0;
int panelInventory = 0;
int panelCount = 0;
char prevObject = BLOCK_empty;

int main() {
	/// Game loop
	SetConsoleOutputCP(CP_UTF8);
	makeWindowFit();

	bool Running = false;
	Zones zones;
	initGrid(grid);
	initZones(&zones);
	int totalDemand = calculateTotalDemand(&zones);
	hideCursor();
	enableAlternateConsole();
	panelInventory = (int)ceil((float) totalDemand / 12.0 * 1.10);
	printGrid(grid);
	while (true) {
		if (Running) {
			/*printf("Panels : %d / %d\n", panelCount, panelInventory);
			gotoxy(19, 1);
			printf(CLEAR_REMAINING_LINE);
			gotoxy(1, 2);*/
			resetCursor();
			printGrid(grid);
			/// Detect power entering a zone
			detectZonePower(&zones); 
			Sleep(250);
		}
		if (_kbhit()) {
			processInput(_getch(), &Running, &zones);
		}
	}
	disableAlternateConsole();

	//printf("Height: %d, Width: %d\n",
	//	newHeight,newWidth);
	/// Measuring window height.
	//while (true) {
	//	clearScreen();
	//	if (!GetConsoleScreenBufferInfo(hStdout, &info)) {
	//		printf("some error idk:\n%d", GetLastError());
	//	}
	//	srctWindow = info.srWindow;
	//	printf("Height: %d\nWidth: %d\n", srctWindow.Bottom - srctWindow.Top + 1, srctWindow.Right - srctWindow.Left + 1);
	//	Sleep(250);
	//}

	/// Changing screen size to fit contents.

	waitTillInput();

}

