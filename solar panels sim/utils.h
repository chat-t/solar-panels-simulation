#ifndef UTILS_DEF
#define UTILS_DEF
#define DYNAMIC_ARRAYS_IMPLEMENTATION

#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<stdbool.h>
#include<time.h>
#include<conio.h>
#include<windows.h>

#include "dynArrays.h"

#define HEIGHT 40
#define WIDTH 72

#define ZONE_HEIGHT 7
#define ZONE_WIDTH 9

extern char grid[HEIGHT][WIDTH];

typedef struct {
	int demand;
	int xPos;
	int yPos;
	char type;
} Zone;

typedef struct {
	int output;
	int xPos;
	int yPos;
	int dustprecent;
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
} Blocks;

DEFINE_ARRAY(Zone, Zones)
const char* intToStr(int num);
void waitTillInput();

DEFINE_ARRAY(Panel, Panels)
#endif