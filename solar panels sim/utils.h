#ifndef UTILS_DEF
#define UTILS_DEF
#define DYNAMIC_ARRAYS_IMPLEMENTATION

#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<stdbool.h>
#include<time.h>
#include<conio.h>
#include<ctype.h>
#include<windows.h>
#include<math.h>

#include "dynArrays.h"

#define HEIGHT 40
#define WIDTH 72

#define ZONE_HEIGHT 7
#define ZONE_WIDTH 9

#define ZONE_MARGIN 2

#define clearScreen() printf("\033[H\033[J")
#define gotoxy(x,y) printf("\033[%d;%dH", (y), (x))

#define resetCursor() (gotoxy(1,1))
#define hideCursor() (printf("\033[?25l"))
#define showCursor() (printf("\033[?25h"))
#define enableAlternateConsole() (printf("\033[?1049h"))
#define disableAlternateConsole() (printf("\033[?1049l"))

extern char grid[HEIGHT][WIDTH];
extern int cursorPosX;
extern int cursorPosY;
extern char prevObject;
extern int panelInventory;
extern int panelCount;

typedef struct {
	int demand;
	int xPos;
	int yPos;
	char type;
	char id[5];
} Zone;
DEFINE_ARRAY(int, innerArray)
DEFINE_ARRAY(innerArray, bigArray)

DEFINE_ARRAY(Zone, Zones)

typedef struct {
	float dustLevel;
	int nominalOutput;
	char panelCategory;
} Panel;

typedef enum {
	BLOCK_empty,
	BLOCK_topLeft,
	BLOCK_topRight,
	BLOCK_bar,
	BLOCK_wall,
	BLOCK_bottomLeft,
	BLOCK_bottomRight,
	BLOCK_panel,
	BLOCK_zone,
	BLOCK_CURSOR,
	BLOCK_CLOUD,
} Blocks;

const char* intToStr(int num);
void waitTillInput();
void DevMsg(char* msg);
void print(char* msg);

#endif