#include "utils.h"
#include "simulator.h"
#include "renderer.h"
#include "Clouds.h"

int cursorPosX = 0;
int cursorPosY = 0;
int panelInventory = 0;
int panelCount = 0;
char prevObject = BLOCK_empty;
char grid[HEIGHT][WIDTH];

Cloud Clouds[Max_Cloud_Number];
int Cloud_Grid[HEIGHT][WIDTH];
int aggressionlevel = 2;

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
	Apply_Aggression(1);
	while (true) {
		if (Running) {
			resetCursor();
			printf("Panels: %d/%d\n", panelCount, panelInventory);
			Cloud_Grid_Built();
			printGrid(grid);
			Sleep(250);
		}
		if (_kbhit()) {
			processInput(_getch(), &Running, &zones, &panels);
		}
		MoveClouds();
	}
		Apply_Aggression(0);
	disableAlternateConsole();	
	waitTillInput();
}

