#include "utils.h"
#include "Clouds.h"
#include "renderer.h"
#include "Dust.h"

void printGrid(char grid[HEIGHT][WIDTH])

{
	for (int y = 0; y < HEIGHT; y++)
	{
		char buf[BUF_SIZE];
		int offset = 0;
		int prevOffset = 0;
		for (int x = 0; x < WIDTH; x++) {
			prevOffset = offset;
			switch (grid[y][x]) {
			case BLOCK_CLOUD: {
				offset += sprintf_s(buf + offset, BUF_SIZE - offset, CYAN CLOUD RESET_COLOR);
			}break;
			case BLOCK_empty: {
				if (Cloud_Grid[y][x] == 1)
					offset += sprintf_s(buf + offset, BUF_SIZE - offset, GAME_BG CYAN CLOUD RESET_COLOR);
				else
					offset += sprintf_s(buf + offset, BUF_SIZE - offset, GAME_BG DIMMED EMPTY RESET_COLOR);
			}break;

			case BLOCK_zone: {
				offset += sprintf_s(buf + offset, BUF_SIZE - offset, GAME_BG " " RESET_COLOR);
			} break;

			case BLOCK_topLeft_outage: {

				offset += sprintf_s(buf + offset, BUF_SIZE - offset, GAME_BG LIME TOP_LEFT RESET_COLOR);
			} break;

			case BLOCK_topRight_outage: {

				offset += sprintf_s(buf + offset, BUF_SIZE - offset, GAME_BG LIME TOP_RIGHT RESET_COLOR);
			} break;

			case BLOCK_bar_outage: {

				offset += sprintf_s(buf + offset, BUF_SIZE - offset, GAME_BG LIME BAR RESET_COLOR);
			} break;

			case BLOCK_wall_outage: {
				offset += sprintf_s(buf + offset, BUF_SIZE - offset, GAME_BG LIME WALL RESET_COLOR);
			} break;

			case BLOCK_bottomLeft_outage: {
				offset += sprintf_s(buf + offset, BUF_SIZE - offset, GAME_BG LIME BOTTOM_LEFT RESET_COLOR);
			} break;

			case BLOCK_bottomRight_outage: {
				offset += sprintf_s(buf + offset, BUF_SIZE - offset, GAME_BG LIME BOTTOM_RIGHT RESET_COLOR);
			} break;
			case BLOCK_topLeft_full: {

				offset += sprintf_s(buf + offset, BUF_SIZE - offset, GAME_BG GREEN TOP_LEFT RESET_COLOR);
			} break;

			case BLOCK_topRight_full: {

				offset += sprintf_s(buf + offset, BUF_SIZE - offset, GAME_BG GREEN TOP_RIGHT RESET_COLOR);
			} break;

			case BLOCK_bar_full: {

				offset += sprintf_s(buf + offset, BUF_SIZE - offset, GAME_BG GREEN BAR RESET_COLOR);
			} break;

			case BLOCK_wall_full: {
				offset += sprintf_s(buf + offset, BUF_SIZE - offset, GAME_BG GREEN WALL RESET_COLOR);
			} break;

			case BLOCK_bottomLeft_full: {
				offset += sprintf_s(buf + offset, BUF_SIZE - offset, GAME_BG GREEN BOTTOM_LEFT RESET_COLOR);
			} break;

			case BLOCK_bottomRight_full: {
				offset += sprintf_s(buf + offset, BUF_SIZE - offset, GAME_BG GREEN BOTTOM_RIGHT RESET_COLOR);
			} break;


			case BLOCK_panel: {

				if (Cloud_Grid[y][x] == 1)
					offset += sprintf_s(buf + offset, BUF_SIZE - offset, CYAN_BG GREEN PANEL RESET_COLOR);
				else
					offset += sprintf_s(buf + offset, BUF_SIZE - offset, GAME_BG GREEN PANEL RESET_COLOR);
			} break;

			case BLOCK_panel_Dusty: {
				if (Cloud_Grid[y][x] == 1)
					offset += sprintf_s(buf + offset, BUF_SIZE - offset, CYAN_BG DIRTY_YELLOW_FG PANEL RESET_COLOR);
				else
					offset += sprintf_s(buf + offset, BUF_SIZE - offset, GAME_BG DIRTY_YELLOW_FG PANEL RESET_COLOR);
			} break;


			case BLOCK_panel_hDusty: {
				if (Cloud_Grid[y][x] == 1)
					offset += sprintf_s(buf + offset, BUF_SIZE - offset, CYAN_BG ORANGE_FG PANEL RESET_COLOR);
				else
					offset += sprintf_s(buf + offset, BUF_SIZE - offset, GAME_BG ORANGE_FG PANEL RESET_COLOR);
			} break;

			case BLOCK_panel_vDusty: {
				if (Cloud_Grid[y][x] == 1)
					offset += sprintf_s(buf + offset, BUF_SIZE - offset, CYAN_BG PANEL_GRAY PANEL RESET_COLOR);
				else
					offset += sprintf_s(buf + offset, BUF_SIZE - offset, GAME_BG PANEL_GRAY PANEL RESET_COLOR);
			} break;

			case BLOCK_panel_FAILED: {
				if (Cloud_Grid[y][x] == 1)
					offset += sprintf_s(buf + offset, BUF_SIZE - offset, CYAN_BG RED BLINK PANEL RESET_COLOR);
				else
					offset += sprintf_s(buf + offset, BUF_SIZE - offset, GAME_BG RED BLINK PANEL RESET_COLOR);
			} break;

			
			case BLOCK_CURSOR: {

				if (Cloud_Grid[y][x] == 1)
					offset += sprintf_s(buf + offset, BUF_SIZE - offset, BLACK CYAN_BG CLOUD RESET_COLOR);
				else
				offset += sprintf_s(buf + offset, BUF_SIZE - offset, BLINK FAKE_TRANSLUCENT CURSOR RESET_COLOR);
			} break;

			case 'R': {

				offset += sprintf_s(buf + offset, BUF_SIZE - offset, GAME_BG RESIDENTIAL_BLUE"R"RESET_COLOR);
			} break;

			case 'H': {

				offset += sprintf_s(buf + offset, BUF_SIZE - offset, GAME_BG HOSPITAL_RED"H"RESET_COLOR);
			} break;

			case 'I': {

				offset += sprintf_s(buf + offset, BUF_SIZE - offset, GAME_BG PANEL_GRAY"I"RESET_COLOR);
			} break;

			case 'W': {

				offset += sprintf_s(buf + offset, BUF_SIZE - offset, GAME_BG"W"RESET_COLOR);
			} break;

			case '0': {

				offset += sprintf_s(buf + offset, BUF_SIZE - offset, GAME_BG"0"RESET_COLOR);
			} break;
			case '1': {

				offset += sprintf_s(buf + offset, BUF_SIZE - offset, GAME_BG"1"RESET_COLOR);
			} break;
			case '2': {

				offset += sprintf_s(buf + offset, BUF_SIZE - offset, GAME_BG"2"RESET_COLOR);
			} break;
			case '3': {

				offset += sprintf_s(buf + offset, BUF_SIZE - offset, GAME_BG"3"RESET_COLOR);
			} break;
			case '4': {

				offset += sprintf_s(buf + offset, BUF_SIZE - offset, GAME_BG"4"RESET_COLOR);
			} break;
			case '5': {

				offset += sprintf_s(buf + offset, BUF_SIZE - offset, GAME_BG"5"RESET_COLOR);
			} break;
			case '6': {

				offset += sprintf_s(buf + offset, BUF_SIZE - offset, GAME_BG"6"RESET_COLOR);
			} break;
			case '7': {

				offset += sprintf_s(buf + offset, BUF_SIZE - offset, GAME_BG"7"RESET_COLOR);
			} break;
			case '8': {

				offset += sprintf_s(buf + offset, BUF_SIZE - offset, GAME_BG"8"RESET_COLOR);
			} break;
			case '9': {

				offset += sprintf_s(buf + offset, BUF_SIZE - offset, GAME_BG"9"RESET_COLOR);
			} break;

			default: {
				fprintf(stderr, "Unknown character in grid:%d\n", (int)grid[y][x]);
				waitTillInput();
				exit(EXIT_FAILURE);
			} break;
			}
			if (offset < prevOffset) {
				fprintf(stderr, "\nsprintf_s failed at %d!\n", x + 1);
				exit(EXIT_FAILURE);
			}
		}
		puts(buf);
	}
}
