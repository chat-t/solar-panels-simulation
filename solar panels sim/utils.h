#ifndef UTILS_DEF
#define UTILS_DEF
#define DYNAMIC_ARRAYS_IMPLEMENTATION
#define _CRT_SECURE_NO_WARNINGS


#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<stdbool.h>
#include<stdarg.h>
#include<time.h>
#include<conio.h>
#include<ctype.h>
#include<wchar.h>
#include<windows.h>
#include<math.h>

#include "dynArrays.h"

#define HEIGHT 40
#define WIDTH 72
#define OUTAGE 1011
#define FULL 1012
#define MSG_SIZE 1024
#define Max_Cloud_Number 11

#define ZONE_HEIGHT 7
#define ZONE_WIDTH 9
#define ZONE_MARGIN 2

#define CLEAR_REMAINING_LINE "\033[K"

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
extern int totalDemand;
extern bool alive;
extern int Cloud_Grid[HEIGHT][WIDTH];
extern int aggressionlevel;
extern float Failure_Counter;

typedef struct {
	int demand;
	int xPos;
	int yPos;
	int totalReceivedPower;
	char type;
	char fullType[20];
	char id[5];
} Zone;
DEFINE_ARRAY(Zone, Zones)

typedef struct {
	int x;
	int y;
	int dustLevel;
	int nominalOutput;
	char panelCategory;
	char nearestZoneid;
} Panel;

typedef struct {
	int totalNominalOutput;
	int totalPanelCount;
	int currentArraySize;
	Panel* panelArray;
} Panels;

typedef enum {
	BLOCK_empty,
	BLOCK_topLeft_outage,
	BLOCK_topRight_outage,
	BLOCK_bar_outage,
	BLOCK_wall_outage,
	BLOCK_bottomLeft_outage,
	BLOCK_bottomRight_outage,
	BLOCK_topLeft_full,
	BLOCK_topRight_full,
	BLOCK_bar_full,
	BLOCK_wall_full,
	BLOCK_bottomLeft_full,
	BLOCK_bottomRight_full,
	BLOCK_panel,
	BLOCK_panel_Dusty,
	BLOCK_panel_hDusty,
	BLOCK_panel_vDusty,
	BLOCK_panel_FAILED,
	//BLOCK_panel_covered,
	BLOCK_zone,
	BLOCK_CURSOR,
	BLOCK_CLOUD,
} Blocks;

const char* intToStr(int num);
void waitTillInput();
void DevMsg(int type, char* msg, ...);
void print(bool side, int row,char* fmt, ...);
void clearPrint(int clearAt);
int panelAtPos(int x, int y,Panel* panel ,Panels* panels);

#endif