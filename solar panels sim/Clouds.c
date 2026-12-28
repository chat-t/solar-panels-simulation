#include "utils.h"
#include "simulator.h"
#include "renderer.h"
#include "Clouds.h"
int Cloud_Grid[HEIGHT][WIDTH];
typedef struct {
	int width;
	int hight;
	int x;
	int y;
	bool active;
} Cloud;

int RandRange(int min, int max)
{
	return(min + rand() % (max - min + 1));
}
int Cloud_Number(int aggressionlevel)
{
	return(aggressionlevel+6);
}
int minwidth(int aggressionlevel)
{
	return((aggressionlevel*2)+6);
}
int maxwidth(int aggressionlevel)
{
	return((aggressionlevel*4)+10);
}
int minheight(int aggressionlevel)
{
	return(aggressionlevel+ 1);
}
int maxheight(int aggressionlevel)
{
	return((aggressionlevel*2)+2);
}

Cloud Clouds[Max_Cloud_Number];

void CloudInit(Cloud*cloud,int aggressionlevel,bool scatter_clouds)
{
	cloud->width = RandRange(minwidth(aggressionlevel), maxwidth(aggressionlevel));
	cloud->hight = RandRange(minheight(aggressionlevel), maxheight(aggressionlevel));
	cloud->y = RandRange(0, HEIGHT - (cloud->hight));
	if (scatter_clouds)
	{
		cloud->x = RandRange(-(cloud->width), WIDTH - 1);
	}
	else
	{
		cloud->x = -(cloud->width);
	}
	cloud->active = true;
}



void Apply_Aggression(bool firstframe)
{
}

void drawClouds()
{
	for (int k = 0;k < Cloud_Number;k++)
	{

		for(int i=Clouds[k].y;i<Clouds[k].y + Clouds[k].hight;i++)
			for (int j = Clouds[k].x;i < Clouds[k].x + Clouds[k].width;j++)
			{
				grid[i][j] = BLOCK_CLOUD;
			}
	}
}

int aggressionlevel = 2;
void aggressioncontrol(char input)
{
	switch (input)
	{
	case'+':
		if (aggressionlevel < 5)
			aggressionlevel += 1;
		break;
	case'-':
		if (aggressionlevel > 1)
			aggressionlevel -= 1;
		break;
	}
}
void Apply_Aggression(bool firstframe)
{
	for (int i = 0;i < Max_Cloud_Number;i++)
	{
		if (i < Cloud_Number(aggressionlevel))
		{
			if (firstframe == 1 || Clouds[i].active == false)
			{
				CloudInit(&Clouds[i], aggressionlevel, firstframe);
			}
			else
			{
				Clouds[i].width = RandRange(minwidth(aggressionlevel), maxwidth(aggressionlevel));
				Clouds[i].hight = RandRange(minheight(aggressionlevel), maxheight(aggressionlevel));
			}
		}
		else
			Clouds[i].active = false;
	}
}
void MoveClouds()
{
	for (int i = 0; i < Max_Cloud_Number; i++)
	{
		Clouds[i].x += 1;
		if (Clouds[i].x == WIDTH)
			Clouds[i].x = -(Clouds[i].width);
	}
}

void Cloud_Grid_Built()
{
	for (int i = 0; i < HEIGHT; i++)
		for (int j = 0; j < WIDTH; j++)
			Cloud_Grid[i][j] = 0;

	for (int k = 0; k < Cloud_Number(aggressionlevel); k++)
	{
		if (!Clouds[k].active) continue;

		for (int i = Clouds[k].y; i < Clouds[k].y + Clouds[k].hight; i++)
		{
			for (int j = Clouds[k].x; j < Clouds[k].x + Clouds[k].width; j++)
			{
				if (i >= 0 && i < HEIGHT && j >= 0 && j < WIDTH)
					Cloud_Grid[i][j] = 1;
			}
		}
	}
}





