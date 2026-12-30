#ifndef SIM_IMPLEMENTATION
#define SIM_IMPLEMENTATION

Zones zones;

void waitTillInput();
void initGrid(char grid[HEIGHT][WIDTH]);
void initZones(Zones* zones);
void initPanels(Panels* panels);
void processInput(char input, bool* pause, Zones* zones, Panels* panels);
int calculateTotalRecievedPower(Zones* zones);
void insertZone(char grid[HEIGHT][WIDTH], Zone zone, int mode);
bool isFaulty(Zone zone, Zones zones);
int calculateTotalDemand(Zones* zones);
void detectZonePower(Zones* zones, Panels* panels);

#endif