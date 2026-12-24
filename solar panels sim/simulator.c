#include "utils.h"
#include "simulator.h"
#include "Clouds.h"


void initGrid(char grid[HEIGHT][WIDTH]) {
	grid[0][0] = BLOCK_CURSOR;
	for (int y = 1; y < HEIGHT; y++) {
		for (int x = 1; x < WIDTH; x++) {
			grid[y][x] = BLOCK_empty;
		}
	}
}

void initZones(Zones* zones) {

	srand((unsigned int)time(NULL));
	ArrayInit(zones, 9);

	/// Generate 4 random residential zones.
	for (int i = 0; i < 4; i++) {
		Zone Residential;
		Residential.xPos = (rand() % (WIDTH - ZONE_WIDTH - ZONE_MARGIN)) + ZONE_MARGIN ;
		Residential.yPos = (rand() % (HEIGHT - ZONE_HEIGHT - ZONE_MARGIN)) + ZONE_MARGIN ;
		Residential.demand = (rand() % 31) + 10;
		Residential.type = 'R';
		sprintf_s(Residential.id, 5 * sizeof(char), "R%d", i);
		while (isFaulty(Residential, *zones)) {
			Residential.xPos = (rand() % (WIDTH - ZONE_WIDTH - ZONE_MARGIN)) + ZONE_MARGIN ;
			Residential.yPos = (rand() % (HEIGHT - ZONE_HEIGHT - ZONE_MARGIN)) + ZONE_MARGIN ;
		}
		insertZone(grid, Residential, OUTAGE);
		ArrayPush(zones, Residential);
	}

	/// Generate 3 random industrial zones.
	for (int i = 0; i < 3; i++) {
		Zone Industrial;
		Industrial.xPos = (rand() % (WIDTH - ZONE_WIDTH - ZONE_MARGIN)) + ZONE_MARGIN;
		Industrial.yPos = (rand() % (HEIGHT - ZONE_HEIGHT - ZONE_MARGIN)) + ZONE_MARGIN;
		Industrial.demand = (rand() % 31) + 20;
		Industrial.type = 'I';
		while (isFaulty(Industrial, *zones)) {
			Industrial.xPos = (rand() % (WIDTH - ZONE_WIDTH - ZONE_MARGIN)) + ZONE_MARGIN ;
			Industrial.yPos = (rand() % (HEIGHT - ZONE_HEIGHT - ZONE_MARGIN)) + ZONE_MARGIN ;
		}
		insertZone(grid, Industrial, OUTAGE);
		ArrayPush(zones, Industrial);
	}

	/// Generate 2 random hospital zones.
	for (int i = 0; i < 2; i++) {
		Zone Hospital;
		Hospital.xPos = (rand() % (WIDTH - ZONE_WIDTH - ZONE_MARGIN)) + ZONE_MARGIN ;
		Hospital.yPos = (rand() % (HEIGHT - ZONE_HEIGHT - ZONE_MARGIN)) + ZONE_MARGIN ;
		Hospital.demand = (rand() % 151) + 50;
		Hospital.type = 'H';
		while (isFaulty(Hospital, *zones)) {
			Hospital.xPos = (rand() % (WIDTH - ZONE_WIDTH - ZONE_MARGIN)) + ZONE_MARGIN ;
			Hospital.yPos = (rand() % (HEIGHT - ZONE_HEIGHT - ZONE_MARGIN)) + ZONE_MARGIN ;
		}
		insertZone(grid, Hospital, OUTAGE);
		ArrayPush(zones, Hospital);
	}
}

int calculateTotalDemand(Zones* zones) {
	int totalDemand = 0;
	for (int i = 0; i < zones->size; i++) {
		totalDemand += zones->items[i].demand;
	}
	return totalDemand;
}

void initPanels(Panels* panels) {
	ArrayInit(panels, 0);
}

void insertZone(char grid[HEIGHT][WIDTH], Zone zone, int mode) {
	int x = zone.xPos;
	int y = zone.yPos;
	int w = ZONE_WIDTH;
	int h = ZONE_HEIGHT;
	if (mode == OUTAGE) {
		grid[y][x] = BLOCK_topLeft_outage;
		grid[y][x + w - 1] = BLOCK_topRight_outage;
		grid[y + h - 1][x] = BLOCK_bottomLeft_outage;
		grid[y + h - 1][x + w - 1] = BLOCK_bottomRight_outage;
		for (int i = x + 1; i < zone.xPos + w - 1; i++) {
			grid[y][i] = BLOCK_bar_outage;
			grid[y + h - 1][i] = BLOCK_bar_outage;
		}
		for (int i = y + 1; i < zone.yPos + h - 1; i++) {
			grid[i][x] = BLOCK_wall_outage;
			grid[i][x + w - 1] = BLOCK_wall_outage;
		}
	}
	else if (mode == FULL) {
		grid[y][x] = BLOCK_topLeft_full;
		grid[y][x + w - 1] = BLOCK_topRight_full;
		grid[y + h - 1][x] = BLOCK_bottomLeft_full;
		grid[y + h - 1][x + w - 1] = BLOCK_bottomRight_full;
		for (int i = x + 1; i < zone.xPos + w - 1; i++) {
			grid[y][i] = BLOCK_bar_full;
			grid[y + h - 1][i] = BLOCK_bar_full;
		}
		for (int i = y + 1; i < zone.yPos + h - 1; i++) {
			grid[i][x] = BLOCK_wall_full;
			grid[i][x + w - 1] = BLOCK_wall_full;
		}

	}
	for (int i = y + 1; i < zone.yPos + w - 3; i++) {
		for (int j = x + 1; j < zone.xPos + h + 1; j++) {
			grid[i][j] = BLOCK_zone;
		}
	}
	char demandStr[5];
	strcpy_s(demandStr, 5 * sizeof(char), intToStr(zone.demand));
	grid[y + h / 2 + 1][x + h / 2 - 1] = '0';
	grid[y + h / 2 + 1][x + h / 2] = (demandStr[2] == 0) ? '0' : demandStr[2];
	grid[y + h / 2 + 1][x + h / 2 + 1] = (demandStr[1] == 0) ? '0' : demandStr[1];
	grid[y + h / 2 + 1][x + h / 2 + 2] = (demandStr[0] == 0) ? '0' : demandStr[0];
	grid[y + h / 2 + 1][x + h / 2 + 3] = 'W';
	grid[y + h/2 - 1][x + w/2] = zone.type;
}

bool isFaulty(Zone zone, Zones zones) {
	for (int i = 0; i < zones.size; i++) {
		int tempX = zones.items[i].xPos;
		int tempY = zones.items[i].yPos;

		if (
			zone.xPos >= (tempX - ZONE_WIDTH - 2) && zone.xPos <= (tempX + ZONE_WIDTH + 2) && 
			zone.yPos >= (tempY - ZONE_HEIGHT - 2) && zone.yPos <= (tempY + ZONE_HEIGHT + 2)
			) {
			return true;
		}
	}
	return false;
}

void processInput(char input, bool* pause, Zones* zones, Panels* panels) {
	
	switch (input) {
		case '\r': {
			*pause = true;
		} break;

		case '+': 
		case '-': 
			aggressioncontrol(input);
		 break;

		case 'l': {
		};
		case 'L': {
			ArrayClear(zones);
			initGrid(grid);
			initZones(zones);
			cursorPosX = 0;
			cursorPosY = 0;
			prevObject = BLOCK_empty;
		} break;

		case 'w': {
		};
		case 'W': {
			if (cursorPosY == 0) {
				grid[cursorPosY][cursorPosX] = BLOCK_empty;
				cursorPosY = HEIGHT - 1;
				prevObject = grid[cursorPosY][cursorPosX];
				grid[cursorPosY][cursorPosX] = BLOCK_CURSOR;
				break;
			}
			grid[cursorPosY][cursorPosX] = prevObject;
			cursorPosY--;
			prevObject = grid[cursorPosY][cursorPosX];
			grid[cursorPosY][cursorPosX] = BLOCK_CURSOR;
		} break;

		case 'a': {
		};
		case 'A': {
			if (cursorPosX == 0) {
				grid[cursorPosY][cursorPosX] = BLOCK_empty;
				cursorPosX = WIDTH - 1;
				prevObject = grid[cursorPosY][cursorPosX];
				grid[cursorPosY][cursorPosX] = BLOCK_CURSOR;
				break;
			}
			grid[cursorPosY][cursorPosX] = prevObject;
			cursorPosX--;
			prevObject = grid[cursorPosY][cursorPosX];
			grid[cursorPosY][cursorPosX] = BLOCK_CURSOR;
		} break;

		case 's': {
		};
		case 'S': {
			if (cursorPosY == HEIGHT - 1) {
				grid[cursorPosY][cursorPosX] = BLOCK_empty;
				cursorPosY = 0;
				prevObject = grid[cursorPosY][cursorPosX];
				grid[cursorPosY][cursorPosX] = BLOCK_CURSOR;
				break;
			}
			grid[cursorPosY][cursorPosX] = prevObject;
			cursorPosY++;
			prevObject = grid[cursorPosY][cursorPosX];
			grid[cursorPosY][cursorPosX] = BLOCK_CURSOR;
		} break;

		case 'd': {
		};
		case 'D': {
			if (cursorPosX == WIDTH - 1) {
				grid[cursorPosY][cursorPosX] = BLOCK_empty;
				cursorPosX = 0;
				prevObject = grid[cursorPosY][cursorPosX];
				grid[cursorPosY][cursorPosX] = BLOCK_CURSOR;
				break;
			}
			grid[cursorPosY][cursorPosX] = prevObject;
			cursorPosX++;
			prevObject = grid[cursorPosY][cursorPosX];
			grid[cursorPosY][cursorPosX] = BLOCK_CURSOR;
		} break;

		case 'p': {
		};
		case 'P': {
			if (prevObject == BLOCK_empty && panelCount < panelInventory) {
				grid[cursorPosY][cursorPosX] = BLOCK_panel;
				prevObject = BLOCK_panel;
				Panel tempPanel;
				tempPanel.x = cursorPosX;
				tempPanel.y = cursorPosY;
				tempPanel.dustLevel = 0.0;
				tempPanel.nominalOutput = 12;
				tempPanel.panelCategory = 'C';
				ArrayPush(panels, tempPanel);
				detectZonePower(zones, panels);
			}
		} break;

		case 'r':
		case 'R': {
			if (prevObject == BLOCK_panel && panelCount > 0) {
				prevObject = BLOCK_empty;
				panelCount--;
				Panel res;
				int i = panelAtPos(cursorPosX, cursorPosY, &res, panels);
				ArrayRemoveAt(panels, i);
			}
		} break;

		case 'q': {
		};
		case 'Q': {
			(*pause) = !(*pause);
		}

		case '\033': {
			exit(EXIT_SUCCESS);
		}
	}
}

void detectZonePower(Zones* zones, Panels* panels) {
	for (int i = 0; i < zones->size; i++) {
		Zone tempZone = zones->items[i];

		int minX = tempZone.xPos - 2;
		int minY = tempZone.yPos - 2;

		int maxX = tempZone.xPos + ZONE_WIDTH + 1;
		int maxY = tempZone.yPos + ZONE_HEIGHT + 1;

		minX < 0 ? 0 : minX;
		minY < 0 ? 0 : minY;

		maxX >= WIDTH ? WIDTH - 1 : maxX;
		maxY >= HEIGHT ? HEIGHT - 1 : maxY;

		int sum = 0;

		for (int j = minY; j <= maxY; j++) {
			for (int k = minX; k <= maxX; k++) {
				if (!(grid[j][k] == BLOCK_panel)) continue;

				if (
					(
						j == minY || 
						k == minX || 
						k == minX + WIDTH + 2 || 
						j == minY + HEIGHT + 2
						) || 
					(j == minY + 1 && k == minX + 1) ||
					(j == minY + HEIGHT + 2 && k == minX + WIDTH + 2)
					) {
					Panel tempPanel;
					if (!panelAtPos(k, j, &tempPanel, panels)) continue;
					sum += tempPanel.nominalOutput / 2;
				}
				else if (j == minY + 1 || k == minX + 1) {
					Panel tempPanel;
					if (!panelAtPos(k, j, &tempPanel, panels)) continue;
					sum += tempPanel.nominalOutput;
				}
			}
		}
		zones->items[i].totalReceivedPower = sum;
		if (zones->items[i].totalReceivedPower >= zones->items[i].demand)
			insertZone(grid, zones->items[i], FULL);

		//int x = tempZone.xPos - 2;
		//int y = tempZone.yPos - 2;
		//int w = ZONE_WIDTH + 4;
		//int h = ZONE_HEIGHT + 4;
		//int sum = 0;

		//for (int j = y; j < y + h; j++) {
		//	for (int k = x; k < x + w; k++) {
		//		if (grid[j][k] == BLOCK_panel) {
		//			Panel targetPanel;
		//			panelAtPos(k, j, &targetPanel, panels);
		//			if (sizeof(targetPanel) == 20 &&
		//				(j >= y+1 && j <= y + 1 + h)
		//				) // Checking if returned object is a Panel
		//				sum += targetPanel.nominalOutput;
		//			else if (sizeof(targetPanel) == 20 && 
		//				(
		//					(j >= y && j <= y + 1) ||
		//					(j <= y + h && j >= y + h -1))
		//				) 
		//				sum += targetPanel.nominalOutput / 2;
		//		}
		//	}
		//}
		//zones->items[i].totalReceivedPower = sum;
		//if (zones->items[i].totalReceivedPower >= zones->items[i].demand) {
		//	insertZone(grid, zones->items[i], FULL);
		//}
	}
}