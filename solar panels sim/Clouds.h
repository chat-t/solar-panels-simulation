#ifndef _CLOUDS_IMPLEMENTATION
#define _CLOUDS_IMPLEMENTATION

typedef struct {
	int width;
	int hight;
	int x;
	int y;
	bool active;
} Cloud;

extern Cloud Clouds[Max_Cloud_Number];
extern int aggressionlevel;
extern int Cloud_Grid[HEIGHT][WIDTH];

int RandRange(int min, int max);
int Cloud_Number(int aggressionlevel);
int minwidth(int aggressionlevel);
int maxwidth(int aggressionlevel);
int minheight(int aggressionlevel);
int maxheight(int aggressionlevel);
void CloudInit(Cloud* cloud, int aggressionlevel, bool scatter_clouds);
void aggressioncontrol(char input);
void Apply_Aggression(bool firstframe);
void MoveClouds();
void DrawClouds();
void Cloud_Grid_Built();
#endif