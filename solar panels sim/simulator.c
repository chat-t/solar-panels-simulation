#include "utils.h"
#include "simulator.h"

const char* intToStr(int num) {
	char res[5];
	int i = 0;
	while (num > 0) {
		res[i++] = num % 10 + '0';
		num /= 10;
	}
	res[i] = '\0';
	return res;
}

void waitTillInput() {
	char ch = _getch();
}

void initGrid(char grid[HEIGHT][WIDTH]) {
	for (int y = 0; y < HEIGHT; y++) {
		for (int x = 0; x < WIDTH; x++) {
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
		Residential.xPos = (rand() % (WIDTH - ZONE_WIDTH)) ;
		Residential.yPos = (rand() % (HEIGHT - ZONE_HEIGHT)) ;
		Residential.demand = (rand() % 31) + 10;
		Residential.type = 'R';
		while (isFaulty(Residential, *zones)) {
			Residential.xPos = (rand() % (WIDTH - ZONE_WIDTH)) ;
			Residential.yPos = (rand() % (HEIGHT - ZONE_HEIGHT)) ;
		}
		insertZone(grid, Residential);
		ArrayPush(zones, Residential);
	}

	/// Generate 3 random industrial zones.
	for (int i = 0; i < 3; i++) {
		Zone Industrial;
		Industrial.xPos = (rand() % (WIDTH - ZONE_WIDTH));
		Industrial.yPos = (rand() % (HEIGHT - ZONE_HEIGHT));
		Industrial.demand = (rand() % 31) + 20;
		Industrial.type = 'I';
		while (isFaulty(Industrial, *zones)) {
			Industrial.xPos = (rand() % (WIDTH - ZONE_WIDTH)) ;
			Industrial.yPos = (rand() % (HEIGHT - ZONE_HEIGHT)) ;
		}
		insertZone(grid, Industrial);
		ArrayPush(zones, Industrial);
	}

	/// Generate 2 random hospital zones.
	for (int i = 0; i < 2; i++) {
		Zone Hospital;
		Hospital.xPos = (rand() % (WIDTH - ZONE_WIDTH)) ;
		Hospital.yPos = (rand() % (HEIGHT - ZONE_HEIGHT)) ;
		Hospital.demand = (rand() % 151) + 50;
		Hospital.type = 'H';
		while (isFaulty(Hospital, *zones)) {
			Hospital.xPos = (rand() % (WIDTH - ZONE_WIDTH)) ;
			Hospital.yPos = (rand() % (HEIGHT - ZONE_HEIGHT)) ;
		}
		insertZone(grid, Hospital);
		ArrayPush(zones, Hospital);
	}
}

void insertZone(char grid[HEIGHT][WIDTH], Zone zone) {
	int x = zone.xPos;
	int y = zone.yPos;
	int w = ZONE_WIDTH;
	int h = ZONE_HEIGHT;
	grid[y][x] = BLOCK_topLeft;
	grid[y][x + w - 1] = BLOCK_topRight;
	grid[y + h - 1][x] = BLOCK_bottomLeft;
	grid[y + h - 1][x + w - 1] = BLOCK_bottomRight;
	char demandStr[5];
	strcpy_s(demandStr, 5*sizeof(char), intToStr(zone.demand));
	grid[y + h / 2 + 1][x + h / 2 - 1] = '0';
	grid[y + h / 2 + 1][x + h / 2] = (demandStr[2] == 0) ? '0' : demandStr[2];
	grid[y + h / 2 + 1][x + h / 2 + 1] = (demandStr[1] == 0) ? '0' : demandStr[1];
	grid[y + h / 2 + 1][x + h / 2 + 2] = (demandStr[0] == 0) ? '0' : demandStr[0];
	grid[y + h / 2 + 1][x + h / 2 + 3] = 'W';
	grid[y + h/2 - 1][x + w/2] = zone.type;
	for (int i = x + 1; i < zone.xPos + w - 1; i++) {
		grid[y][i] = BLOCK_bar;
		grid[y + h - 1][i] = BLOCK_bar;
	}
	for (int i = y + 1; i < zone.yPos + h - 1; i++) {
		grid[i][x] = BLOCK_wall;
		grid[i][x + w - 1] = BLOCK_wall;
	}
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

void processInput(char input, bool* pause, Zones* zones) {
	ArrayClear(zones);
	switch (input) {
		case 'Q': {
			exit(EXIT_SUCCESS);
		}
		case 'q': {
			exit(EXIT_SUCCESS);
		} break;
		case 'r': {
			initGrid(grid);
			initZones(zones);
		}
		case 'R': {
			initGrid(grid);
			initZones(zones);
		} break;
		case ' ': {
			*pause = !(*pause);
		}
	}
}