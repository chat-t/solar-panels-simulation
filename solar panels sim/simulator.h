#ifndef SIM_IMPLEMENTATION
#define SIM_IMPLEMENTATION

Zones zones;

void waitTillInput();
void initGrid(char grid[HEIGHT][WIDTH]);
void initZones(Zones* zones);
void processInput(char input, bool* pause, Zones* zones);
void insertZone(char grid[HEIGHT][WIDTH], Zone zone);
bool isFaulty(Zone zone, Zones zones);
int calculateTotalDemand(Zones* zones);
void detectZonePower(Zones* zones);

#endif