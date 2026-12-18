#ifndef RENDERER_IMPLEMENTATION
#define RENDERER_IMPLEMENTATION


#define BLACK_BG "\033[48;2;0;0;0m"
#define DARK_GRAY_BG "\033[48;2;45;40;44m"
#define PANEL_GRAY "\033[38;2;185;187;180m"
#define RESIDENTIAL_BLUE "\033[38;2;101;195;246m"
#define HOSPITAL_RED "\033[38;2;255;0;0m"
#define WHITE_BG "\033[48;2;255;255;255m"
#define FAKE_TRANSLUCENT "\033[38;2;76;76;76m"
#define DIMMED "\033[2m"
#define BLINK "\033[6m"
#define RESET_COLOR "\033[0m"
#define RESET_DIM "\033[22m"
#define RESET_BLINK "\033[25m"
#define BG_BYTE_SIZE 20


#define EMPTY " "
#define TOP_LEFT "\xE2\x94\x8C"
#define TOP_RIGHT "\xE2\x94\x90"
#define BAR "\xE2\x94\x80"
#define WALL "\xE2\x94\x82"
#define BOTTOM_LEFT "\xE2\x94\x94"
#define BOTTOM_RIGHT "\xE2\x94\x98"
#define PANEL "#"
#define CURSOR "\xE2\x96\x88"
#define GLYPH_SIZE 4

#define BUF_SIZE ((WIDTH * BG_BYTE_SIZE * GLYPH_SIZE) + 1)

void printGrid(char grid[HEIGHT][WIDTH]);
const char* intToStr(int num);

#endif