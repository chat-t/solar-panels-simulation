#include "utils.h"
#include "simulator.h"
#include "renderer.h"
#include "Clouds.h"
#include "Dust.h"

int cursorPosX = 0;
int cursorPosY = 0;
int panelInventory = 0;
char prevObject = BLOCK_empty;
char grid[HEIGHT][WIDTH];
bool alive = true;


Cloud Clouds[Max_Cloud_Number];
int Cloud_Grid[HEIGHT][WIDTH];
int aggressionlevel;
int totalDemand;
float Failure_Counter = 20.00;


int main() {
	/// Game loop
	SetConsoleOutputCP(CP_UTF8);
	bool beginTicks = false;
	Zones zones;
	Panels panels;
	initPanels(&panels);
	initGrid(grid);
	initZones(&zones);
	hideCursor();
	totalDemand = calculateTotalDemand(&zones);
	panelInventory = (int)ceil(((float)totalDemand / 12.0) * 1.10);
	enableAlternateConsole();
	Apply_Aggression(true);
	while (alive) {
		if (!beginTicks) {
			resetCursor();
			//Dust_Control(&panels);
			print(false, 0, BOLD "SOLAR CITY GRID" RESET_DIM);
			print(false, 0, "ENTER: START | Panels: %d/%d", panels.totalPanelCount, panelInventory);
			print(false, 0, "FAILURE TIMER: "RED"%d"RESET_COLOR" s | CLOUD AGGRESSION: "CYAN"%d/5"RESET_COLOR" (+/-) | POWER: %d/%d W", (int) Failure_Counter, aggressionlevel, panels.totalNominalOutput, totalDemand);
			print(false, 0, "CITY GRID"SEVENTY_TWO_GREAT_SPACES"ZONE POWER: ");
			printGrid(grid);
			//MoveClouds();
			print(false, 0, "\nLEGEND: "GREEN"# 12W "RESET_COLOR"Clean | "DIRTY_YELLOW_FG"# 10W"RESET_COLOR" Dusty | "ORANGE_FG"# 7W"RESET_COLOR" Heavy | "PANEL_GRAY"# 3W "RESET_COLOR"Very Dusty | " RED BLINK"# "RESET_DIM RESET_COLOR"Failed | "CYAN"~ "RESET_COLOR"Cloud");
			print(false, 0, "ZONES: "RESIDENTIAL_BLUE"R Residental"RESET_COLOR" | "HOSPITAL_RED"H Hospital"RESET_COLOR" | "PANEL_GRAY"I Industrial"RESET_COLOR" |"GREEN" Green "RESET_COLOR"Fully supplied | "LIME"Yellow"RESET_COLOR" Shortage");
			//for (int i = 0; i < panels.totalPanelCount; i++)
			//	print(false, 0, "x: %d, y: %d", panels.panelArray[i].x, panels.panelArray[i].y);
			print(true, 5, "ID   TYPE        SUPPLIED / DEMAND");
			for (int i = 6; i < 15; i++)
				print(true, i, "%s   %s\t%3d/%3d\t   %.1f%%%%  ", 
					zones.items[i - 6].id, zones.items[i - 6].fullType, zones.items[i - 6].totalReceivedPower, zones.items[i - 6].demand, ceil(( (float) zones.items[i - 6].totalReceivedPower / (float) zones.items[i - 6].demand) * 100) > 100.0 ? 100 : ceil(((float)zones.items[i - 6].totalReceivedPower / (float)zones.items[i - 6].demand) * 100));
			print(true, 18, "total panel output: %d", panels.totalNominalOutput);	
			clearPrint(19);
			Sleep(1000 / 24);
		}
		if (beginTicks) {
			resetCursor();
			MoveClouds();
			Dust_Control(&panels);
			print(false, 0, BOLD "SOLAR CITY GRID" RESET_DIM);
			print(false, 0, "ESC: QUIT | Panels: %d/%d", panels.totalPanelCount, panelInventory);
			print(false, 0, "FAILURE TIMER: "RED"%d"RESET_COLOR" s | CLOUD AGGRESSION: "CYAN"%d/5"RESET_COLOR" (+/-) | POWER: %d/%d W", Failure_Counter_Updated(&panels.totalNominalOutput, &totalDemand,&Failure_Counter), aggressionlevel, panels.totalNominalOutput, totalDemand);
			print(false, 0, "CITY GRID"SEVENTY_TWO_GREAT_SPACES"ZONE POWER");
			//Cloud_Grid_Built();
			printGrid(grid);
			print(false, 0, "\nLEGEND: "GREEN"# 12W "RESET_COLOR"Clean | "DIRTY_YELLOW_FG"# 10W"RESET_COLOR" Dusty | "ORANGE_FG"# 7W"RESET_COLOR" Heavy | "PANEL_GRAY"# 3W "RESET_COLOR"Very Dusty | " RED BLINK"# "RESET_DIM RESET_COLOR"Failed | "CYAN"~ "RESET_COLOR"Cloud");
			print(false, 0, "ZONES: "RESIDENTIAL_BLUE"R Residental"RESET_COLOR" | "HOSPITAL_RED"H Hospital"RESET_COLOR" | "PANEL_GRAY"I Industrial"RESET_COLOR" |"GREEN" Green "RESET_COLOR"Fully supplied | "LIME"Yellow"RESET_COLOR" Shortage");
			print(true, 5, "ID   TYPE        SUPPLIED / DEMAND");
			for (int i = 6; i < 15; i++)
				print(true, i, "%s   %s\t%3d/%3d\t    %.1f%%%%  ", zones.items[i - 6].id, zones.items[i - 6].fullType, zones.items[i - 6].totalReceivedPower, zones.items[i - 6].demand, ceil((zones.items[i - 6].totalReceivedPower / zones.items[i - 6].demand) * 100));
			print(true, 18, "total panel output: %d", panels.totalNominalOutput);
			clearPrint(19);
			if (Failure_Counter <= 0.0)
			{
				alive = false;
			}
			Sleep(250);
		}
		if (_kbhit()) {
			processInput(_getch(), &beginTicks, &zones, &panels);
		}
		DrawClouds();
	}
	disableAlternateConsole();
	clearScreen();
	printf("New message should appear here!\n");
	waitTillInput();
}

