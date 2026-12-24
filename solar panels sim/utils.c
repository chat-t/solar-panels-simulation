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

void panelAtPos(int x, int y,Panel* panel ,Panels* panels) {
	for (int i = 0; i < panels->size; i++) {
		Panel tempPanel = panels->items[i];
		if (tempPanel.x == x && tempPanel.y == y) {
			*panel = tempPanel;
			return;
		}
	}
}

void DevMsg(char* msg) {

}

void print(char* msg) {

}