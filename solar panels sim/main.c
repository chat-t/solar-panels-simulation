#include "utils.h"
#include "simulator.h"
#include "renderer.h"

char grid[HEIGHT][WIDTH];

int cursorPosX = 0;
int cursorPosY = 0;
char prevObject = BLOCK_empty;

int main() {
	/// Game loop
	SetConsoleOutputCP(CP_UTF8);
	bool Running = true;
	Zones zones;
	initGrid(grid);
	initZones(&zones);
	int totalDemand = calculateTotalDemand(&zones);
	hideCursor();
	enableAlternateConsole();
	while (true) {
		if (Running) {
			printGrid(grid);
			Sleep(250);
		}
		if (_kbhit()) {
			processInput(_getch(), &Running, &zones);
		}
	}
	disableAlternateConsole();

	waitTillInput();

}
