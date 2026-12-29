#include "utils.h"
#include "simulator.h"
#include "renderer.h"
#include "Clouds.h"


int RandRange(int min, int max)
{
	return(min + rand() % (max - min + 1));
}
int Cloud_Number(int aggressionlevel)
{
	return(aggressionlevel + 6);
}
int minwidth(int aggressionlevel)
{
	return((aggressionlevel * 2) + 6);
}
int maxwidth(int aggressionlevel)
{
	return((aggressionlevel * 4) + 10);
}
int minheight(int aggressionlevel)
{
	return(aggressionlevel + 1);
}
int maxheight(int aggressionlevel)
{
	return((aggressionlevel * 2) + 2);
}

Cloud Clouds[Max_Cloud_Number];

void CloudInit(Cloud* cloud, int aggressionlevel, bool scatter_clouds)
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

int aggressioncontrol(char input)
{
	switch (input)
	{
	case '+':
		if (aggressionlevel < 5)
		{
			aggressionlevel += 1;
			Apply_Aggression(false);
		}
		break;
	case '-':
		if (aggressionlevel > 1)
		{
			aggressionlevel -= 1;
			Apply_Aggression(false);
		}
		break;
	}
	return aggressionlevel;
}

void Apply_Aggression(bool firstframe)
{
	for (int i = 0; i < Max_Cloud_Number; i++)
	{
		if (i < Cloud_Number(aggressionlevel))
		{
			if (firstframe == true || Clouds[i].active == false)
			{
				CloudInit(&Clouds[i], aggressionlevel, firstframe);
				
			}
			else
			{
				Clouds[i].width = RandRange(minwidth(aggressionlevel), maxwidth(aggressionlevel));
				Clouds[i].hight = RandRange(minheight(aggressionlevel), maxheight(aggressionlevel));
				if (Clouds[i].y + Clouds[i].hight > HEIGHT)
				{
					Clouds[i].y = HEIGHT - Clouds[i].hight;
				}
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
		if (Clouds[i].active != true)
			continue;

		Clouds[i].x += 1;
		if (Clouds[i].x >= WIDTH)
			CloudInit(&Clouds[i], aggressionlevel, false);
	}
}

}

void Cloud_Grid_Built()
{
	for (int i = 0; i < HEIGHT; i++)
		for (int j = 0; j < WIDTH; j++)
			Cloud_Grid[i][j] = 0;

	for (int k = 0; k < Cloud_Number(aggressionlevel); k++)
	{
		if (Clouds[k].active != true)
			continue;

		for (int i = Clouds[k].y; i < Clouds[k].y + Clouds[k].hight; i++)
			for (int j = Clouds[k].x; j < Clouds[k].x + Clouds[k].width; j++)
			{
				if (i >= 0 && i < HEIGHT && j >= 0 && j < WIDTH)
					Cloud_Grid[i][j] = 1;
			}
	}
}


void DrawClouds()
{
	Cloud_Grid_Built();
	for (int i = 0; i < HEIGHT; i++)
		for (int j = 0; j < WIDTH; j++)
		{
			if (Cloud_Grid[i][j] == 1 && grid[i][j] == BLOCK_empty)
				grid[i][j] = BLOCK_CLOUD;
			else if (Cloud_Grid[i][j] == 0 && grid[i][j] == BLOCK_CLOUD)
				grid[i][j] = BLOCK_empty;
		}
}



