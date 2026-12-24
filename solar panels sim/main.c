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
	bool Running = false;
	Zones zones;
	Panels panels;
	ArrayInit(&panels, 0);
	initGrid(grid);
	initZones(&zones);
	int totalDemand = calculateTotalDemand(&zones);
	hideCursor();
	panelInventory = (int)ceil((float) totalDemand / 12.0 * 1.10);
	enableAlternateConsole();
	printGrid(grid);
	while (true) {
		if (Running) {
			resetCursor();
			printf("Panels: %d/%d\n", panelCount, panelInventory);
			printGrid(grid);
			Sleep(250);
		}
		if (_kbhit()) {
			processInput(_getch(), &Running, &zones, &panels);
		}
	}
	disableAlternateConsole();	
	waitTillInput();
}

