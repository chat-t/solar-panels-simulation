#define DYNAMIC_ARRAYS_IMPLEMENTATION

#include<stdbool.h>
#include<time.h>
#include<locale.h>
#include<conio.h>

#include "dynArrays.h"

#define HEIGHT 40
#define WIDTH 72

#define ZONE_HEIGHT 7
#define ZONE_WIDTH 9

#define clear() printf("\033[H\033[J")
#define gotoxy(x,y) printf("\033[%d;%dH", (y), (x))

typedef struct {
	int demand;
	int xPos;
	int yPos;
	char type;
} Zone;

DEFINE_ARRAY(Zone, Zones)

char grid[HEIGHT][WIDTH];
Zones zones;

void waitTillInput() {
	int c = getchar();
}

void initGrid(char grid[HEIGHT][WIDTH]) {
	for (int y = 0; y < HEIGHT; y++) {
		for (int x = 0; x < WIDTH; x++) {
			grid[y][x] = '.';
		}
	}
}

void initZones(Zones* zones) {
	srand((unsigned int)time(NULL));
	ArrayInit(zones, 9);

	// Generate 4 random residential zones.
	for (int i = 0; i < 4; i++) {
		Zone Residential;
		Residential.xPos = (rand() % (WIDTH - ZONE_WIDTH));
		Residential.yPos = (rand() % (HEIGHT - ZONE_HEIGHT));
		Residential.demand = (rand() % 31) + 10;
		Residential.type = 'R';
		ArrayPush(zones, Residential);
	}

	// Generate 3 random industrial zones.
	for (int i = 0; i < 3; i++) {
		Zone Industrial;
	}
}

void printGrid(char grid[HEIGHT][WIDTH]) {
	for (int y = 0; y < HEIGHT; y++) {
		for (int x = 0; x < WIDTH; x++) {
			printf("%c ", grid[y][x]);
		}
	}
	printf("\n");
}

void hideCursor() {
	printf("\33[?25l");
}

void showCursor() {
	printf("\33[?25h");
}

int main() {
	initGrid(grid);
	printGrid(grid);
	int posX = 1, posY = 1;
	char movement;
	while (true) {
		printf("x: %d, y: %d\n", posX, posY);
		gotoxy(posX, posY);
		if (_kbhit()) {
			movement = _getch();
			if (movement == 'W' || movement == 'w') {
				posY--;
				if (posY < 1)
					posY = 1;
			}
			if (movement == 'D' || movement == 'd') {
				posX++;
			}
			if (movement == 'S' || movement == 's') {
				posY++;
			}
			if (movement == 'A' || movement == 'a') {
				if (posX < 1)
					posX = 1;
				posX--;
			}
		}
	}
	//gotoxy(3, 2);
	//waitTillInput();
}
