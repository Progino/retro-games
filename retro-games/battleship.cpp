#include "programs.h"
#include "games.h"
#include <iostream>
#include <vector>
#include <conio.h>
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

void positionShipsPlayer(int grid[10][10]) {
	//ship <=> <=> <==> <===>
	system("cls");
	int ship = 1;
	int x = 0;
	int y = 0;
	bool first = true;
	bool orizontal = true;
	while (true) {
		system("cls");
		cout << "----------------------------------" << endl;
		cout << "           ADD THE SHIPS          " << endl;
		cout << "----------------------------------" << endl << endl;

		cout << "     1  2  3  4  5  6  7  8  9  10" << endl;
		cout << "   +------------------------------" << endl;
		char letters[10]{ 'A','B','C','D','E','F','G','H','I','J' };
		int l = 0;
		if (ship == 1 && first) {
			x = 1;
			y = 0;
			first = false;
		}

		for (int i = 0;i < 10;i++) {
			cout << " " << letters[l] << " |";
			for (int j = 0;j < 10;j++) {
				if (ship == 1 && ship == 2) {
					if (j == x - 1 && i == y && orizontal) {
						cout << " < ";
					}
					else if (j == x && i == y && orizontal) {
						cout << " = ";
					}
					else if (j == x + 1 && i == y && orizontal) {
						cout << " > ";
					}
					else if (j == x && i == y + 1 && !orizontal) {
						cout << " v ";
					}
					else if (j == x && i == y && !orizontal) {
						cout << " | ";
					}
					else if (j == x && i == y - 1 && !orizontal) {
						cout << " ^ ";
					}
					else {
						cout << " . ";
					}
				}
			}
			cout << endl;
			l++;
		}
		int input = _getch();

		if (input == 13) {
			ship++;
			//to save in the grid
			continue;
		}
		if (ship == 1 && ship == 2) {
			if (input == 224) {
				input = _getch();
				if (input == 75) {
					if (x > 1 && orizontal) {
						x--;
					}
					else if (x > 0 && !orizontal) {
						x--;
					}
					continue;
				}
				else if (input == 77) {
					if (x < 8 && orizontal) {
						x++;
					}
					else if (x < 9 && !orizontal) {
						x++;
					}
					continue;
				}
				else if (input == 72) {
					if (y > 0 && orizontal) {
						y--;
					}
					else if (y > 1 && !orizontal) {
						y--;
					}
					continue;
				}
				else if (input == 80) {
					if (y < 9 && orizontal) {
						y++;
					}
					else if (y < 8 && !orizontal) {
						y++;
					}
					continue;
				}
			}
			else if (input == 32) {
				if (orizontal && y > 0 && y < 9) {
					orizontal = false;
					continue;
				}
				else if (!orizontal && x > 0 && x < 9) {
					orizontal = true;
					continue;
				}
			}
		}
	}
}

void battleship() {
	

	vector <string> l = { "New game","Load game","Exit" };
	string message = "";
	int choice = menu(l, "BATTLESHIP");
	
	int grid[10][10];
	system("cls");
	int load = 0;
	while (true) {
		load = menu(l, "BATTLESHIP", message);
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
		positionShipsPlayer(grid);
		
	}
	else if (load == 2) {
		//to do
	}
}
