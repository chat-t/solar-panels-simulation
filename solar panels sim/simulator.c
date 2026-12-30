#include "utils.h"
#include "simulator.h"
#include "Clouds.h"
#include "renderer.h"
#include "Dust.h"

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
		Residential.xPos = (rand() % (WIDTH - ZONE_WIDTH - ZONE_MARGIN)) + ZONE_MARGIN;
		Residential.yPos = (rand() % (HEIGHT - ZONE_HEIGHT - ZONE_MARGIN)) + ZONE_MARGIN;
		Residential.demand = (rand() % 31) + 10;
		Residential.type = 'R';
		strcpy(Residential.fullType, "Residential");
		sprintf_s(Residential.id, 5 * sizeof(char), "R%d", i);
		Residential.totalReceivedPower = 0;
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
		strcpy(Industrial.fullType, "Industrial");
		sprintf_s(Industrial.id, 5 * sizeof(char), "I%d", i);
		Industrial.totalReceivedPower = 0;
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
		strcpy(Hospital.fullType, "Hospital");
		sprintf_s(Hospital.id, 5 * sizeof(char), "H%d", i);
		Hospital.totalReceivedPower = 0;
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

int calculateTotalRecievedPower(Zones* zones) {
	int totalRCP = 0;
	for (int i = 0; i < zones->size; i++) {
		totalRCP += zones->items[i].totalReceivedPower;
	}
	return totalRCP;
}

void initPanels(Panels* panels) {
	panels->totalNominalOutput = 0;
	panels->totalPanelCount = 0;
	panels->currentArraySize = 1;
	panels->panelArray = malloc(panels->currentArraySize * sizeof(Panel));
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
	grid[y + h/2 - 1][x + w/2] = zone.id[0];
	grid[y + h/2 - 1][x + w/2 + 1] = zone.id[1];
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
aggressionlevel = 2;
void processInput(char input, bool* pause, Zones* zones, Panels* panels) {
	
	switch (input) {
		case '\r': {
			*pause = true;
		} break;

		case '+':
			 if (aggressionlevel < 5)
			 {
				 aggressionlevel += 1;
				 Apply_Aggression(false);
				 //print(false, 0, " | CLOUD AGGRESSION: "CYAN"%d/5"RESET_COLOR" | ", 0, aggressionlevel);
			 }
					 break;
		 case '-':
			 if (aggressionlevel > 1)
			 {
				 aggressionlevel -= 1;
				 Apply_Aggression(false);
				 //print(false, 0, " | CLOUD AGGRESSION: "CYAN"%d/5"RESET_COLOR" | ", 0, aggressionlevel);
			 }break;
				 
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
			if (prevObject == BLOCK_empty && (panels->totalPanelCount < panelInventory)) {
				grid[cursorPosY][cursorPosX] = BLOCK_panel;
				prevObject = BLOCK_panel;
				Panel tempPanel;
				tempPanel.x = cursorPosX;
				tempPanel.y = cursorPosY;
				tempPanel.dustLevel = 0;
				tempPanel.nominalOutput = 12;
				tempPanel.panelCategory = 'C';
				if (panels->totalPanelCount + 1 > panels->currentArraySize) {
					panels->currentArraySize *= 2;
					Panel* temp = realloc(panels->panelArray, panels->currentArraySize * 2 * sizeof(Panel));
					if (temp == NULL) exit(EXIT_FAILURE);
					panels->panelArray = temp;
					if (!panels->panelArray) {
						print(true, 3, "Couldn't allocate memory for panels!");
						exit(EXIT_FAILURE);
					}
				}
				panels->panelArray[panels->totalPanelCount] = tempPanel;
				panels->totalNominalOutput += 12;
				panels->totalPanelCount++;
				detectZonePower(zones, panels);
			}
		} break;

		case 'x':
		case 'X': {
			if (prevObject == BLOCK_panel && panels->totalPanelCount > 0) {
				print(true, 18, "removed a panel!");
				Panel res;
				int i = panelAtPos(cursorPosX, cursorPosY, &res, panels);
				if (i != -1) {
					prevObject = BLOCK_empty;
					print(true, 17, "i: %d", i);
					grid[cursorPosY][cursorPosY] = BLOCK_empty;
					panels->panelArray[i].x = NULL;
					panels->panelArray[i].y = NULL;
					panels->totalNominalOutput -= panels->panelArray[i].nominalOutput;
					panels->totalPanelCount--;
				}
				else if (i == -1) {
					print(true, 18, "can't remove here!");
				}
			}
			detectZonePower(zones, panels);
		} break;

		case 'r':
		case 'R': {
			Panel res;
			int pos = panelAtPos(cursorPosX, cursorPosY, &res, panels);
			if(res.panelCategory=='F')
			{
				res.nominalOutput = 12;
			}
		} break;
		case 'c':
		case 'C': {
			Panel res;
			int pos = panelAtPos(cursorPosX, cursorPosY, &res, panels);
			if (res.panelCategory != 'F')
			{
				res.nominalOutput = 12;
			}
		} break;

		case 'q': {
		};
		case 'Q': {
			(*pause) = !(*pause);
		} break;

		case '\033': {
			alive = false;
		}
	}
}

void detectZonePower(Zones* zones, Panels* panels) {
	for (int i = 0; i < zones->size; i++) {
		Zone tempZone = zones->items[i];
		int left = tempZone.xPos, right = left + ZONE_WIDTH - 1;
		int top = tempZone.yPos, bottom = top + ZONE_HEIGHT - 1;

		int sum = 0;

		for (int i = 0; i < panels->totalPanelCount; i++) {
			Panel panel = panels->panelArray[i];
			int distX = 0;
			int distY = 0;

			/// Checking how close the panel is to the zone (X)
			if (panel.x < left) {
				distX = left - panel.x;
			}
			else if (panel.x > right) {
				distX = panel.x - right;
			}

			/// Checking how close the panel is to the zone (Y)
			if (panel.y < top) {
				distY = top - panel.y;
			}
			else if (panel.y > bottom) {
				distY = panel.y - bottom;
			}

			/// excluding the really far ones. wallahi ana ely kateb me4 el AI
			if (distX > 2 || distY > 2) continue;
			if (distX == 2 && distY == 2) continue;

			/*print(true, 15, "p(%d,%d) x:%d-%d y:%d-%d d(%d,%d) ",
				panel.x, panel.y, left, right, top, bottom, distX, distY);
			print(true, 16, "%s", distX + distY == 1 ? "fullPower" : "halfPower");*/

			if (distX + distY == 1) {
				sum += panel.nominalOutput;
			}
			else if (distX + distY == 2) {
				sum += panel.nominalOutput / 2;
			}
		}
		

		zones->items[i].totalReceivedPower = sum > zones->items[i].demand ? zones->items[i].demand : sum;
		zones->items[i].totalReceivedPower >= zones->items[i].demand ? insertZone(grid, zones->items[i], FULL) : insertZone(grid, zones->items[i], OUTAGE);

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