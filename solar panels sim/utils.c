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
	for (int i = 0; i < panels->size; i++) {
		tempPanel = panels->items[i];
		if (tempPanel.x == x && tempPanel.y == y) {
			*panel = tempPanel;
			return i;
		}
	}
	return -1;
}

void DevMsg(char* msg) {

}

void print(char* msg) {

}