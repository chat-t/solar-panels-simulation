#include "utils.h"

const char* intToStr(int num) {
	char res[5];
	int i = 0;
	while (num > 0) {
		res[i++] = num % 10 + '0';
		num /= 10;
	}
	res[i] = '\0';
	return res;
}

void waitTillInput() {
	char ch = _getch();
}

int panelAtPos(int x, int y, Panel* panel, Panels* panels) {
	Panel tempPanel;
	tempPanel.nominalOutput = 0;
	for (int i = 0; i < panels->totalPanelCount; i++) {
		tempPanel = panels->panelArray[i];
		if (tempPanel.x == x && tempPanel.y == y) {
			*panel = tempPanel;
			return i;
		}
	}
	return -1;
}

void DevMsg(int type, char* fmt, ...) {

}

void clearPrint(int clearAt) {
	for (int i = clearAt; i <= 45; i++) {
		gotoxy(73, i); 
		printf(CLEAR_REMAINING_LINE);
	}
}

void print(bool side, int row, char* fmt, ...) {
	if (side) gotoxy(77, row);
	char msg[MSG_SIZE];
	va_list vlist;
	va_start(vlist, fmt);
	vsnprintf(msg, MSG_SIZE, fmt, vlist);
	va_end(vlist);
	strcat(msg, CLEAR_REMAINING_LINE);
	printf(msg);
	printf("\n");
}