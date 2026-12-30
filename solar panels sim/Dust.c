#include "utils.h"
#include "simulator.h"
#include "renderer.h"
#include "Clouds.h"
#include "Dust.h"

void Dust_Control(Panels* panels)
{
		panels->totalNominalOutput = 0;
	for (int i = 0; i < panels->totalPanelCount; i++)
	{

		if (panels->panelArray[i].dustLevel >= 0 && panels->panelArray[i].dustLevel <= 25)
		{
			if (rand() % 100 < 8)
				panels->panelArray[i].dustLevel += 1;

			panels->panelArray[i].panelCategory = 'C';
			panels->panelArray[i].nominalOutput = 12;
			grid[panels->panelArray[i].y][panels->panelArray[i].x] = BLOCK_panel;
		}
		else if (panels->panelArray[i].dustLevel > 25 && panels->panelArray[i].dustLevel <= 50)
		{
			if (rand() % 100 < 8)
				panels->panelArray[i].dustLevel += 1;

			panels->panelArray[i].panelCategory = 'D';
			panels->panelArray[i].nominalOutput = 10;
			grid[panels->panelArray[i].y][panels->panelArray[i].x] = BLOCK_panel_Dusty;
		}
		else if (panels->panelArray[i].dustLevel > 50 && panels->panelArray[i].dustLevel <= 75)
		{
			if (rand() % 100 < 8)
				panels->panelArray[i].dustLevel += 1;

			panels->panelArray[i].panelCategory = 'H';
			panels->panelArray[i].nominalOutput = 7;
			grid[panels->panelArray[i].y][panels->panelArray[i].x] = BLOCK_panel_hDusty;
		}
		else if (panels->panelArray[i].dustLevel > 75 && panels->panelArray[i].dustLevel < 100)
		{
			if (rand() % 100 < 40)
				panels->panelArray[i].dustLevel += 1;

			panels->panelArray[i].panelCategory = 'V';
			panels->panelArray[i].nominalOutput = 3;
			grid[panels->panelArray[i].y][panels->panelArray[i].x] = BLOCK_panel_vDusty;
		}
		else if (panels->panelArray[i].dustLevel >= 100.0)
		{
			panels->panelArray[i].panelCategory = 'F';
			panels->panelArray[i].nominalOutput = 0;
			grid[panels->panelArray[i].y][panels->panelArray[i].x] = BLOCK_panel_FAILED;
		}
		
		if (panels->panelArray[i].y>=0 && panels->panelArray[i].y <=HEIGHT && panels->panelArray[i].x >= 0  && panels->panelArray[i].x <= WIDTH &&Cloud_Grid[panels->panelArray[i].y][panels->panelArray[i].x] == 1)
		{
			panels->panelArray[i].nominalOutput = panels->panelArray[i].nominalOutput / 2;
		}

		panels->totalNominalOutput += panels->panelArray[i].nominalOutput;
	}
}

int Failure_Counter_Updated(int* supply, int* demand,float *Failure_Counter)
{
	float SupplyperDemand = (float)(*supply) / (float)(*demand);
	if (SupplyperDemand >= 0.7)
		*Failure_Counter = 20;
	else if (SupplyperDemand < 0.7)
		*Failure_Counter -= 0.25;
	else if (SupplyperDemand == 0.0)
		*Failure_Counter = 0.0;

	return (int)(*Failure_Counter);
}


