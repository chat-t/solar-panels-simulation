#ifndef RENDERER_IMPLEMENTATION
#define RENDERER_IMPLEMENTATION

#define RGB_BG(r,g,b) "\033[48;2;" #r ";" #g ";" #b "m"
#define RGB_FG(r,g,b) "\033[38;2;" #r ";" #g ";" #b "m"
#define LIME				RGB_FG(255, 254, 215)
#define GREEN				RGB_FG(0,255,0)
#define CYAN				RGB_FG(0,255,255)
#define CYAN_BG				RGB_BG(0,255,255)
#define RED					RGB_FG(255,0,0)
#define GAME_BG				RGB_BG(0,0,0)
#define BLACK				RGB_FG(0,0,0)
#define DARK_GRAY_BG		RGB_BG(45,44,40)
#define PANEL_GRAY			RGB_FG(185,187,180)
#define RESIDENTIAL_BLUE	RGB_FG(101, 195, 246)
#define HOSPITAL_RED		RGB_FG(255,0,0)
#define WHITE_BG			RGB_BG(255,255,255)
#define DIRTY_YELLOW_FG     RGB_FG(205, 197, 10)
#define ORANGE_FG			RGB_FG(255, 165, 0)
#define FAKE_TRANSLUCENT	RGB_FG(76,76,76)
#define DIMMED "\033[2m"
#define BLINK "\033[6m"
#define BOLD "\033[1m"
#define RESET_COLOR "\033[0m"
#define RESET_DIM "\033[22m"
#define RESET_BLINK "\033[25m"
#define BG_BYTE_SIZE 20

#define SEVENTY_TWO_GREAT_SPACES "                                                                   "

#define EMPTY "."
#define TOP_LEFT "\xE2\x94\x8C"
#define TOP_RIGHT "\xE2\x94\x90"
#define BAR "\xE2\x94\x80"
#define WALL "\xE2\x94\x82"
#define BOTTOM_LEFT "\xE2\x94\x94"
#define BOTTOM_RIGHT "\xE2\x94\x98"
#define PANEL "#"
#define CLOUD "~"
#define CURSOR "\xE2\x96\x88"
#define GLYPH_SIZE 4

#define BUF_SIZE ((WIDTH * BG_BYTE_SIZE * GLYPH_SIZE) + 1025)

void printGrid(char grid[HEIGHT][WIDTH]);
const char* intToStr(int num);

#endif