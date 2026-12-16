#include "programs.h"
#include "games.h"
#include <iostream>
#include <vector>
using namespace std;

const string BATTLESHIP = "battleship.txt";

void save() {

}

void load() {

}

void battleship() {
	vector <string> s = { "One player","Two player","Exit" };
	vector <string> l = { "New game","Load game","Exit" };
	string message = "";
	int choice = menu(s, "BATTLESHIP");

	if (choice == 3) {
		system("cls");
		return;
	}
	else if (choice == 1) {
		system("cls");
		int load = 0;
		while (true) {
			load = menu(l, "ONE PLAYER", message);
			message = "";

			if (load == 3) {
				system("cls");
				return;
			}

			if (load == 2) {
				//if file empty
				message = "No game saved";
				continue;
			}
			break;
		}
		if (load == 1) {
			//to do
		}
		else if (load == 2) {
			//to do
		}
	}
	else if (choice == 2) {
		system("cls");
		int load = 0;
		while (true) {
			load = menu(l, "TWO PLAYER", message);
			message = "";

			if (load == 3) {
				system("cls");
				return;
			}

			if (load == 2) {
				//if file empty
				message = "No game saved";
				continue;
			}
			break;
		}
		if (load == 1) {
			//to do
		}
		else if (load == 2) {
			//to do
		}
	}
}
