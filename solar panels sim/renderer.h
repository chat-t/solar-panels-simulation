#ifndef RENDERER_IMPLEMENTATION
#define RENDERER_IMPLEMENTATION

#define clearScreen() printf("\033[H\033[J")
#define gotoxy(x,y) printf("\033[%d;%dH", (y), (x))
#define resetCursor() (gotoxy(1,1))

#define BLACK_BG "\033[48;2;0;0;0m"
#define DARK_GRAY_BG "\033[48;2;45;40;44m"
#define PANEL_GRAY "\033[38;2;185;187;180m"
#define RESIDENTIAL_GREEN "\033[38;2;0;255;0m"
#define HOSPITAL_BLUE "\033[38;2;101;195;246m"
#define RESET_COLOR "\033[0m"
#define BG_BYTE_SIZE 20

#define EMPTY " "
#define TOP_LEFT "\xE2\x94\x8C"
#define TOP_RIGHT "\xE2\x94\x90"
#define BAR "\xE2\x94\x80"
#define WALL "\xE2\x94\x82"
#define BOTTOM_LEFT "\xE2\x94\x94"
#define BOTTOM_RIGHT "\xE2\x94\x98"
#define PANEL "#"
#define CLOUD "~"
#define GLYPH_SIZE 4

#define BUF_SIZE ((WIDTH * BG_BYTE_SIZE * GLYPH_SIZE) + 1)

#define hideCursor() (printf("\033[?25l"))
#define showCursor() (printf("\033[?25h"))
#define enableAlternateConsole() (printf("\033[?1049h"))
#define disableAlternateConsole() (printf("\033[?1049l"))

void printGrid(char grid[HEIGHT][WIDTH]);
const char* intToStr(int num);

#endif