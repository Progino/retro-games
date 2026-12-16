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

void createGrid(int grid[10][10]) {
	for (int i = 0;i < 10;i++) {
		for (int j = 0;j < 10;j++) {
			grid[i][j] = 0;
		}
	}
}

void printGrid(int grid[10][10]) {

	cout << "     1  2  3  4  5  6  7  8  9  10" << endl;
	cout << "   +------------------------------" << endl;
	char letters[10]{ 'A','B','C','D','E','F','G','H','I','J'};
	int l = 0;
	for (int i = 0;i < 10;i++) {
		cout << " " << letters[l] << " |";
		for (int j = 0;j < 10;j++) {
			if (grid[j][i] == 0) {
				cout << " . ";
			}
			else if (grid[j][i] == 1) {
				cout << " w ";
			}
			else if (grid[j][i] == 2) {
				cout << " X ";
			}
		}
		cout << endl;
		l++;
	}
}

void battleship() {
	

	vector <string> s = { "One player","Two player","Exit" };
	vector <string> l = { "New game","Load game","Exit" };
	string message = "";
	//int choice = menu(s, "BATTLESHIP");
	int choice = 5;
	int grid[10][10];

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
			createGrid(grid);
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
			createGrid(grid);
			//to do
		}
		else if (load == 2) {
			//to do
		}
	}
}
