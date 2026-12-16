#include "programs.h"
#include <iostream>
#include <limits>
#include <vector>
#include <string>
#include <conio.h>
using namespace std;

int inputControl(int min, int max) {
	int input;
	while (true) {
		cin >> input;
		if (cin.fail()) {
			cin.clear();
			cin.ignore(numeric_limits<streamsize>::max(), '\n');
			cout << "Insert a valid action" << endl;
			continue;
		}
		else if (input < min || input > max) {
			cin.ignore(numeric_limits<streamsize>::max(), '\n');
			cout << "Insert a valid action" << endl;
			continue;
		}
		else {
			cin.ignore(numeric_limits<streamsize>::max(), '\n');
			return input;
		}
	}
}

int menu(vector <string> s, string t,string message) {
	int selected = 0;
	while (true) {
		if (t != "") {
			for (int i = 0; i < (t.length() + 4);i++) {
				cout << "-";
			}
			cout << endl;
			cout << "  " << t << endl;
			for (int i = 0; i < (t.length() + 4);i++) {
				cout << "-";
			}
		}
		cout << endl <<endl;
		for (int i = 0;i < s.size();i++) {
			if (i == selected) {
				cout << "\033[106;30m";
				cout << "  " << s[i] << "  ";
				cout << "\033[0m" << endl;
			}
			else {
				cout << " " << s[i] << endl;
			}
		}
		if (message != "") {
			cout << endl << "  " << message << endl;
		}

		int n = _getch();
		if (n == 13) {

			system("cls");
			return selected + 1;
		}
		if (n == 224) {
			n = _getch();
			if (n == 72) {
				if (selected > 0) {
					selected--;
				}
			}
			else if (n == 80) {
				if (selected < (s.size() - 1)) {
					selected++;
				}
			}
		}
		system("cls");
	}
}