#include "utils.h"
#include "renderer.h"

void printGrid(char grid[HEIGHT][WIDTH]) {
	resetCursor();
	for (int y = 0; y < HEIGHT; y++) {
		char buf[BUF_SIZE];
		int offset = 0;
		int prevOffset = 0;
		for (int x = 0; x < WIDTH; x++) {
			switch (grid[y][x]) {
				case BLOCK_empty: {
					prevOffset = offset;
					offset += sprintf_s(buf + offset, BUF_SIZE - offset, BLACK_BG" "RESET_COLOR);
				}break;

				case BLOCK_topLeft: {
					prevOffset = offset;
					offset += sprintf_s(buf + offset, BUF_SIZE - offset, BLACK_BG"%s"RESET_COLOR, TOP_LEFT);
				} break;

				case BLOCK_topRight: {
					prevOffset = offset;
					offset += sprintf_s(buf + offset, BUF_SIZE - offset, BLACK_BG"%s"RESET_COLOR, TOP_RIGHT);
				} break;

				case BLOCK_bar: {
					prevOffset = offset;
					offset += sprintf_s(buf + offset, BUF_SIZE - offset, BLACK_BG"%s"RESET_COLOR, BAR);
				} break;

				case BLOCK_wall: {
					prevOffset = offset;
					offset += sprintf_s(buf + offset, BUF_SIZE - offset, BLACK_BG"%s"RESET_COLOR, WALL);
				} break;

				case BLOCK_bottomLeft: {
					prevOffset = offset;
					offset += sprintf_s(buf + offset, BUF_SIZE - offset, BLACK_BG"%s"RESET_COLOR, BOTTOM_LEFT);
				} break;

				case BLOCK_bottomRight: {
					prevOffset = offset;
					offset += sprintf_s(buf + offset, BUF_SIZE - offset, BLACK_BG"%s"RESET_COLOR, BOTTOM_RIGHT);
				} break;

				case BLOCK_panel: {
					prevOffset = offset;
					offset += sprintf_s(buf + offset, BUF_SIZE - offset, BLACK_BG PANEL_GRAY"%s"RESET_COLOR, PANEL);
				} break;

				case BLOCK_CURSOR: {
					prevOffset = offset;
					offset += sprintf_s(buf + offset, BUF_SIZE - offset, BLINK FAKE_TRANSLUCENT"%s"RESET_COLOR, CURSOR);
				} break;

				case 'R': {
					prevOffset = offset;
					offset += sprintf_s(buf + offset, BUF_SIZE - offset, BLACK_BG RESIDENTIAL_BLUE"R"RESET_COLOR);
				} break;

				case 'H': {
					prevOffset = offset;
					offset += sprintf_s(buf + offset, BUF_SIZE - offset, BLACK_BG HOSPITAL_RED"H"RESET_COLOR);
				} break;

				case 'I': {
					prevOffset = offset;
					offset += sprintf_s(buf + offset, BUF_SIZE - offset, BLACK_BG PANEL_GRAY"I"RESET_COLOR);
				} break;

				case 'W': {
					prevOffset = offset;
					offset += sprintf_s(buf + offset, BUF_SIZE - offset, BLACK_BG"W"RESET_COLOR);
				} break;

				case '0': {
					prevOffset = offset;
					offset += sprintf_s(buf + offset, BUF_SIZE - offset, BLACK_BG"0"RESET_COLOR);
				} break;
				case '1': {
					prevOffset = offset;
					offset += sprintf_s(buf + offset, BUF_SIZE - offset, BLACK_BG"1"RESET_COLOR);
				} break;
				case '2': {
					prevOffset = offset;
					offset += sprintf_s(buf + offset, BUF_SIZE - offset, BLACK_BG"2"RESET_COLOR);
				} break;
				case '3': {
					prevOffset = offset;
					offset += sprintf_s(buf + offset, BUF_SIZE - offset, BLACK_BG"3"RESET_COLOR);
				} break;
				case '4': {
					prevOffset = offset;
					offset += sprintf_s(buf + offset, BUF_SIZE - offset, BLACK_BG"4"RESET_COLOR);
				} break;
				case '5': {
					prevOffset = offset;
					offset += sprintf_s(buf + offset, BUF_SIZE - offset, BLACK_BG"5"RESET_COLOR);
				} break;
				case '6': {
					prevOffset = offset;
					offset += sprintf_s(buf + offset, BUF_SIZE - offset, BLACK_BG"6"RESET_COLOR);
				} break;
				case '7': {
					prevOffset = offset;
					offset += sprintf_s(buf + offset, BUF_SIZE - offset, BLACK_BG"7"RESET_COLOR);
				} break;
				case '8': {
					prevOffset = offset;
					offset += sprintf_s(buf + offset, BUF_SIZE - offset, BLACK_BG"8"RESET_COLOR);
				} break;
				case '9': {
					prevOffset = offset;
					offset += sprintf_s(buf + offset, BUF_SIZE - offset, BLACK_BG"8"RESET_COLOR);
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