#include "utils.h"
#include "simulator.h"
#include "renderer.h"
#include "screen.h"

int cursorPosX = 0;
int cursorPosY = 0;
int panelInventory = 0;
int panelCount = 0;
char prevObject = BLOCK_empty;
char grid[HEIGHT][WIDTH];

int main() {
	/// Game loop
	SetConsoleOutputCP(CP_UTF8);
	bool Running = false;
	Zones zones;
	Panels panels;
	initPanels(&panels);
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
			printf("Panels: %d/%d",
				panelCount, panelInventory);
			CLEAR_REMAINING_LINE();
			printf("\n");
			printf("Zone: %d, %s",
				zones.items[0].totalReceivedPower, zones.items[0].id);
			CLEAR_REMAINING_LINE();
			printf("\n");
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

