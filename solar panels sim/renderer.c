#include "utils.h"
#include "renderer.h"

void printGrid(char grid[HEIGHT][WIDTH]) {
	for (int y = 0; y < HEIGHT; y++) {
		char buf[BUF_SIZE];
		int offset = 0;
		int prevOffset = 0;
		for (int x = 0; x < WIDTH; x++) {
			prevOffset = offset;
			switch (grid[y][x]) {
				case BLOCK_empty: {
					offset += sprintf_s(buf + offset, BUF_SIZE - offset, GAME_BG DIMMED EMPTY RESET_COLOR);
				}break;

				case BLOCK_zone: {
					offset += sprintf_s(buf + offset, BUF_SIZE - offset, GAME_BG " " RESET_COLOR);
				} break;

				case BLOCK_topLeft: {

					offset += sprintf_s(buf + offset, BUF_SIZE - offset, GAME_BG TOP_LEFT RESET_COLOR);
				} break;

				case BLOCK_topRight: {

					offset += sprintf_s(buf + offset, BUF_SIZE - offset, GAME_BG TOP_RIGHT RESET_COLOR);
				} break;

				case BLOCK_bar: {

					offset += sprintf_s(buf + offset, BUF_SIZE - offset, GAME_BG BAR RESET_COLOR);
				} break;

				case BLOCK_wall: {

					offset += sprintf_s(buf + offset, BUF_SIZE - offset, GAME_BG WALL RESET_COLOR);
				} break;

				case BLOCK_bottomLeft: {

					offset += sprintf_s(buf + offset, BUF_SIZE - offset, GAME_BG BOTTOM_LEFT RESET_COLOR);
				} break;

				case BLOCK_bottomRight: {

					offset += sprintf_s(buf + offset, BUF_SIZE - offset, GAME_BG BOTTOM_RIGHT RESET_COLOR);
				} break;

				case BLOCK_panel: {

					offset += sprintf_s(buf + offset, BUF_SIZE - offset, GAME_BG PANEL_GRAY PANEL RESET_COLOR);
				} break;

				case BLOCK_CURSOR: {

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

					offset += sprintf_s(buf + offset, BUF_SIZE - offset, GAME_BG"8"RESET_COLOR);
				} break;

				default: {
					fprintf(stderr, "Unknown character in grid:%d\n", (int) grid[y][x]);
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