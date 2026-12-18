#include "utils.h"
#include "simulator.h"
#include "renderer.h"
alhankalees.h
char grid[HEIGHT][WIDTH];

int main() {
	///Game loop
	SetConsoleOutputCP(CP_UTF8);
	bool Running = true;
	Zones zones;
	initGrid(grid);
	initZones(&zones);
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
