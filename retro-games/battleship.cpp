#include "programs.h"
#include "games.h"
#include <iostream>
#include <vector>
#include <conio.h>
#include <sstream>
#include <fstream>
#include <cctype>
#include <ctime>
#include <string>
using namespace std;

const string BATTLESHIP = "battleship.txt";
const string BATTLESHIP2 = "battleship2.txt";

void saveGrids(int gridP[10][10],int discoveredP[10][10],int gridB[10][10],int discoveredB[10][10]) {
	ofstream file(BATTLESHIP);
	if (!file.is_open()) {
		return;
	}

	for (int i = 0;i < 10;i++) {
		for (int j = 0;j < 10;j++) {
			file << gridP[j][i] << ";";
		}
	}
	file << endl;
	for (int i = 0;i < 10;i++) {
		for (int j = 0;j < 10;j++) {
			file << discoveredP[j][i] << ";";
		}
	}
	file << endl;
	for (int i = 0;i < 10;i++) {
		for (int j = 0;j < 10;j++) {
			file << gridB[j][i] << ";"; 
		}
	}
	file << endl;
	for (int i = 0;i < 10;i++) {
		for (int j = 0;j < 10;j++) {
			file << discoveredB[j][i] << ";";
		}
	}
	file.close();
}

void loadGrids(int gridP[10][10], int discoveredP[10][10], int gridB[10][10], int discoveredB[10][10]) {
	ifstream file(BATTLESHIP);
	if (!file.is_open()) {
		return;
	}
	string line;
	if(getline(file,line)){
		stringstream ss(line);
		string cell;
		for (int i = 0; i < 10;i++) {
			for (int j = 0;j < 10;j++) {
				getline(ss, cell, ';');
				gridP[j][i] = stoi(cell);
			}
		}
	}
	if (getline(file, line)) {
		stringstream ss(line);
		string cell;
		for (int i = 0; i < 10;i++) {
			for (int j = 0;j < 10;j++) {
				getline(ss, cell, ';');
				discoveredP[j][i] = stoi(cell);
			}
		}
	}
	if (getline(file, line)) {
		stringstream ss(line);
		string cell;
		for (int i = 0; i < 10;i++) {
			for (int j = 0;j < 10;j++) {
				getline(ss, cell, ';');
				gridB[j][i] = stoi(cell);
			}
		}
	}
	if (getline(file, line)) {
		stringstream ss(line);
		string cell;
		for (int i = 0; i < 10;i++) {
			for (int j = 0;j < 10;j++) {
				getline(ss, cell, ';');
				discoveredB[j][i] = stoi(cell);
			}
		}
	}
	file.close();
}

void saveTwo(int gridP1[10][10], int gridP2[10][10], int discoveredP1[10][10], int discoveredP2[10][10], string p1, string p2) {
	ofstream file(BATTLESHIP2);
	if (!file.is_open()) {
		return;
	}
	file << p1 << ";" << p2 << ";" << endl;
	for (int i = 0;i < 10;i++) {
		for (int j = 0;j < 10;j++) {
			file << gridP1[j][i] << ";";
		}
	}
	file << endl;
	for (int i = 0;i < 10;i++) {
		for (int j = 0;j < 10;j++) {
			file << gridP2[j][i] << ";";
		}
	}
	file << endl;for (int i = 0;i < 10;i++) {
		for (int j = 0;j < 10;j++) {
			file << discoveredP1[j][i] << ";";
		}
	}
	file << endl;for (int i = 0;i < 10;i++) {
		for (int j = 0;j < 10;j++) {
			file << discoveredP2[j][i] << ";";
		}
	}
	file.close();
}

void loadTwo(int gridP1[10][10], int gridP2[10][10], int discoveredP1[10][10], int discoveredP2[10][10], string &p1, string &p2) {
	ifstream file(BATTLESHIP2);
	if (!file.is_open()) {
		return;
	}

	string line;
	if (getline(file, line)) {
		stringstream ss(line);
		getline(ss, p1, ';');
		getline(ss, p2, ';');
	}
	if (getline(file, line)) {
		stringstream ss(line);
		string cell;
		for (int i = 0;i < 10;i++) {
			for (int j = 0;j < 10;j++) {
				getline(ss, cell, ';');
				gridP1[j][i] = stoi(cell);
			}
		}
	}
	if (getline(file, line)) {
		stringstream ss(line);
		string cell;
		for (int i = 0;i < 10;i++) {
			for (int j = 0;j < 10;j++) {
				getline(ss, cell, ';');
				gridP2[j][i] = stoi(cell);
			}
		}
	}
	if (getline(file, line)) {
		stringstream ss(line);
		string cell;
		for (int i = 0;i < 10;i++) {
			for (int j = 0;j < 10;j++) {
				getline(ss, cell, ';');
				discoveredP1[j][i] = stoi(cell);
			}
		}
	}
	if (getline(file, line)) {
		stringstream ss(line);
		string cell;
		for (int i = 0;i < 10;i++) {
			for (int j = 0;j < 10;j++) {
				getline(ss, cell, ';');
				discoveredP2[j][i] = stoi(cell);
			}
		}
	}
	file.close();
}

void createGrid(int grid[10][10]) {
	for (int i = 0;i < 10;i++) {
		for (int j = 0;j < 10;j++) {
			grid[i][j] = 0;
		}
	}
}

void printGridB(int grid[10][10]) {

	cout << "     1  2  3  4  5  6  7  8  9  10" << endl;
	cout << "   +------------------------------" << endl;
	char letters[10]{ 'A','B','C','D','E','F','G','H','I','J'};
	int l = 0;
	// 2 <, 3 >, 4 ^, 5 v, 6 =, 7 |
	for (int i = 0;i < 10;i++) {
		cout << " " << letters[l] << " |";
		for (int j = 0;j < 10;j++) {
			if (grid[j][i] == 0) {
				cout << " . ";
			}
			else if (grid[j][i] == 1) {
				cout << " X ";
			}
			else if (grid[j][i] == 2) {
				cout << "\033[96m" << " < " << "\033[0m";
			}
			else if (grid[j][i] == 3) {
				cout << "\033[96m" << " > " << "\033[0m";
			}
			else if (grid[j][i] == 4) {
				cout << "\033[96m" << " ^ " << "\033[0m";
			}
			else if (grid[j][i] == 5) {
				cout << "\033[96m" << " v " << "\033[0m";
			}
			else if (grid[j][i] == 6) {
				cout << "\033[96m" << " = " << "\033[0m";
			}
			else if (grid[j][i] == 7) {
				cout << "\033[96m" << " | " << "\033[0m";
			}
		}
		cout << endl;
		l++;
	}
}

void printDiscovered(int grid[10][10], int discovered[10][10]) {
	char letters[10]{ 'A','B','C','D','E','F','G','H','I','J' };
	cout << "     1  2  3  4  5  6  7  8  9  10" << endl;
	cout << "   +------------------------------" << endl;
	int l = 0;
	for (int i = 0;i < 10;i++) {
		cout << " " << letters[l] << " |";
		for (int j = 0;j < 10;j++) {
			if (discovered[j][i] == 1) {
				if (grid[j][i] == 0) {
					cout << " X ";
				}
				else if (grid[j][i] == 1) {
					cout << " X ";
				}
				else if (grid[j][i] == 2) {
					cout << "\033[96m" << " < " << "\033[0m";
				}
				else if (grid[j][i] == 3) {
					cout << "\033[96m" << " > " << "\033[0m";
				}
				else if (grid[j][i] == 4) {
					cout << "\033[96m" << " ^ " << "\033[0m";
				}
				else if (grid[j][i] == 5) {
					cout << "\033[96m" << " v " << "\033[0m";
				}
				else if (grid[j][i] == 6) {
					cout << "\033[96m" << " = " << "\033[0m";
				}
				else if (grid[j][i] == 7) {
				cout << "\033[96m" << " | " << "\033[0m";
				}
			}
			else {
				cout << " . ";
			}
		}
		cout << endl;
		l++;
	}
	return;
}

void positionShipsPlayer(int grid[10][10]) {
	//ship <=> <=> <==> <===>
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

		if (ship == 2 && first) {
			x = 1;
			y = 0;
			bool exit = false;
			for (int i = 0;i < 10;i++) {
				for (int j = 0;j < 9;j++) {
					if (grid[x][y] != 0 || grid[x - 1][y] != 0 || grid[x + 1][y] != 0) {
						x++;
					}
					else {
						exit = true;
						break;
					}
				}
				if (exit) {
					break;
				}
				y++;
				x = 1;
			}
			first = false;
		}

		if (ship == 3 && first) {
			x = 1;
			y = 0;
			bool exit = false;
			for (int i = 0;i < 10;i++) {
				for (int j = 0;j < 8;j++) {
					if (grid[x][y] != 0 || grid[x - 1][y] != 0 || grid[x + 1][y] != 0 || grid[x + 2][y] != 0) {
						x++;
					}
					else {
						exit = true;
						break;
					}
				}
				if (exit) {
					break;
				}
				y++;
				x = 1;
			}
			first = false;
		}

		if (ship == 4 && first) {
			x = 2;
			y = 0;
			bool exit = false;
			for (int i = 0;i < 10;i++) {
				for (int j = 0;j < 8;j++) {
					if (grid[x][y] != 0 || grid[x - 1][y] != 0 || grid[x - 2][y] || grid[x + 1][y] != 0 || grid[x + 2][y] != 0) {
						x++;
					}
					else {
						exit = true;
						break;
					}
				}
				if (exit) {
					break;
				}
				y++;
				x = 2;
			}
			first = false;
		}

		for (int i = 0;i < 10;i++) {
			cout << " " << letters[l] << " |";
			for (int j = 0;j < 10;j++) {
				if (ship == 1 || ship == 2) {
					if (j == x - 1 && i == y && orizontal) {
						cout << "\033[96m" << " < " << "\033[0m";
					}
					else if (j == x && i == y && orizontal) {
						cout << "\033[96m" << " = " << "\033[0m";
					}
					else if (j == x + 1 && i == y && orizontal) {
						cout << "\033[96m" << " > " << "\033[0m";
					}
					else if (j == x && i == y + 1 && !orizontal) {
						cout << "\033[96m" << " v " << "\033[0m";
					}
					else if (j == x && i == y && !orizontal) {
						cout << "\033[96m" << " | " << "\033[0m";
					}
					else if (j == x && i == y - 1 && !orizontal) {
						cout << "\033[96m" << " ^ " << "\033[0m";
					}
					else if (grid[j][i] == 2) {
						cout << "\033[96m" << " < " << "\033[0m";
					}
					else if (grid[j][i] == 3) {
						cout << "\033[96m" << " > " << "\033[0m";
					}
					else if (grid[j][i] == 4) {
						cout << "\033[96m" << " ^ " << "\033[0m";
					}
					else if (grid[j][i] == 5) {
						cout << "\033[96m" << " v " << "\033[0m";
					}
					else if (grid[j][i] == 6) {
						cout << "\033[96m" << " = " << "\033[0m";
					}
					else if (grid[j][i] == 7) {
						cout << "\033[96m" << " | " << "\033[0m";
					}
					else {
						cout << " . ";
					}
				}
				else if (ship == 3) {
					if (j == x - 1 && i == y && orizontal) {
						cout << "\033[96m" << " < " << "\033[0m";
					}
					else if (j == x && i == y && orizontal) {
						cout << "\033[96m" << " = " << "\033[0m";
					}
					else if (j == x + 1 && i == y && orizontal) {
						cout << "\033[96m" << " = " << "\033[0m";
					}
					else if (j == x + 2 && i == y && orizontal) {
						cout << "\033[96m" << " > " << "\033[0m";
					}
					else if (j == x && i == y + 2 && !orizontal) {
						cout << "\033[96m" << " v " << "\033[0m";
					}
					else if (j == x && i == y && !orizontal) {
						cout << "\033[96m" << " | " << "\033[0m";
					}
					else if (j == x && i == y + 1 && !orizontal) {
						cout << "\033[96m" << " | " << "\033[0m";
					}
					else if (j == x && i == y - 1 && !orizontal) {
						cout << "\033[96m" << " ^ " << "\033[0m";
					}
					else if (grid[j][i] == 2) {
						cout << "\033[96m" << " < " << "\033[0m";
					}
					else if (grid[j][i] == 3) {
						cout << "\033[96m" << " > " << "\033[0m";
					}
					else if (grid[j][i] == 4) {
						cout << "\033[96m" << " ^ " << "\033[0m";
					}
					else if (grid[j][i] == 5) {
						cout << "\033[96m" << " v " << "\033[0m";
					}
					else if (grid[j][i] == 6) {
						cout << "\033[96m" << " = " << "\033[0m";
					}
					else if (grid[j][i] == 7) {
						cout << "\033[96m" << " | " << "\033[0m";
					}
					else {
						cout << " . ";
					}
				}
				else if (ship == 4) {
					if (j == x - 2 && i == y && orizontal) {
						cout << "\033[96m" << " < " << "\033[0m";
					}
					else if (j == x && i == y && orizontal) {
						cout << "\033[96m" << " = " << "\033[0m";
					}
					else if (j == x + 1 && i == y && orizontal) {
						cout << "\033[96m" << " = " << "\033[0m";
					}
					else if (j == x - 1 && i == y && orizontal) {
						cout << "\033[96m" << " = " << "\033[0m";
					}
					else if (j == x + 2 && i == y && orizontal) {
						cout << "\033[96m" << " > " << "\033[0m";
					}
					else if (j == x && i == y + 2 && !orizontal) {
						cout << "\033[96m" << " v " << "\033[0m";
					}
					else if (j == x && i == y && !orizontal) {
						cout << "\033[96m" << " | " << "\033[0m";
					}
					else if (j == x && i == y + 1 && !orizontal) {
						cout << "\033[96m" << " | " << "\033[0m";
					}
					else if (j == x && i == y - 1 && !orizontal) {
						cout << "\033[96m" << " | " << "\033[0m";
					}
					else if (j == x && i == y - 2 && !orizontal) {
						cout << "\033[96m" << " ^ " << "\033[0m";
					}
					else if (grid[j][i] == 2) {
						cout << "\033[96m" << " < " << "\033[0m";
					}
					else if (grid[j][i] == 3) {
						cout << "\033[96m" << " > " << "\033[0m";
					}
					else if (grid[j][i] == 4) {
						cout << "\033[96m" << " ^ " << "\033[0m";
					}
					else if (grid[j][i] == 5) {
						cout << "\033[96m" << " v " << "\033[0m";
					}
					else if (grid[j][i] == 6) {
						cout << "\033[96m" << " = " << "\033[0m";
					}
					else if (grid[j][i] == 7) {
						cout << "\033[96m" << " | " << "\033[0m";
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
			if (ship == 1 || ship == 2) {
				if (orizontal) {
					if (grid[x][y] != 0 || grid[x - 1][y] != 0 || grid[x + 1][y] != 0) {
						continue;
					}
					grid[x][y] = 6;
					grid[x - 1][y] = 2;
					grid[x + 1][y] = 3;
				}
				else if (!orizontal) {
					if (grid[x][y] != 0 || grid[x][y + 1] != 0 || grid[x][y - 1] != 0) {
						continue;
					}
					grid[x][y] = 7;
					grid[x][y + 1] = 5;
					grid[x][y - 1] = 4;
					orizontal = true;
				}
			}
			else if (ship == 3) {
				if (orizontal) {
					if (grid[x][y] != 0 || grid[x - 1][y] != 0 || grid[x + 1][y] != 0 || grid[x + 2][y] != 0) {
						continue;
					}
					grid[x][y] = 6;
					grid[x - 1][y] = 2;
					grid[x + 1][y] = 6;
					grid[x + 2][y] = 3;
				}
				else if (!orizontal) {
					if (grid[x][y] != 0 || grid[x][y + 1] != 0 || grid[x][y + 2] != 0 || grid[x][y - 1] != 0) {
						continue;
					}
					grid[x][y] = 7;
					grid[x][y + 1] = 7;
					grid[x][y + 2] = 5;
					grid[x][y - 1] = 4;
					orizontal = true;
				}
			}
			else if (ship == 4) {
				if (orizontal) {
					if (grid[x][y] != 0 || grid[x - 1][y] != 0 || grid[x - 2][y] != 0 || grid[x + 1][y] != 0 || grid[x + 2][y] != 0) {
						continue;
					}
					grid[x][y] = 6;
					grid[x - 2][y] = 2;
					grid[x - 1][y] = 6;
					grid[x + 1][y] = 6;
					grid[x + 2][y] = 3;

					cout << endl << "Added all ships" << endl;
					cout << "(Press enter to continue)" << endl;
					cin.get();
					system("cls");
					return;
				}
				else if (!orizontal) {
					if (grid[x][y] != 0 || grid[x][y + 1] != 0 || grid[x][y + 2] != 0 || grid[x][y - 1] != 0 || grid[x][y - 2] != 0) {
						continue;
					}
					grid[x][y] = 7;
					grid[x][y + 1] = 7;
					grid[x][y - 1] = 7;
					grid[x][y + 2] = 5;
					grid[x][y - 2] = 4;

					cout <<endl << "Added all ships" << endl;
					cout << "(Press enter to continue)" << endl;
					cin.get();
					system("cls");
					return;
				}
			}
			ship++;
			first = true;
			continue;
		}
		if (ship == 1 || ship == 2) {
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
		else if (ship == 3) {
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
					if (x < 7 && orizontal) {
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
					else if (y < 7 && !orizontal) {
						y++;
					}
					continue;
				}
			}
			else if (input == 32) {
				if (orizontal && y > 0 && y < 8) {
					orizontal = false;
					continue;
				}
				else if (!orizontal && x > 0 && x < 8) {
					orizontal = true;
					continue;
				}
			}
		}
		else if (ship == 4) {
			if (input == 224) {
				input = _getch();
				if (input == 75) {
					if (x > 2 && orizontal) {
						x--;
					}
					else if (x > 0 && !orizontal) {
						x--;
					}
					continue;
				}
				else if (input == 77) {
					if (x < 7 && orizontal) {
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
					else if (y > 2 && !orizontal) {
						y--;
					}
					continue;
				}
				else if (input == 80) {
					if (y < 9 && orizontal) {
						y++;
					}
					else if (y < 7 && !orizontal) {
						y++;
					}
					continue;
				}
			}
			else if (input == 32) {
				if (orizontal && y > 1 && y < 8) {
					orizontal = false;
					continue;
				}
				else if (!orizontal && x > 1 && x < 8) {
					orizontal = true;
					continue;
				}
			}
		}
	}
}

void positionShipsBot(int grid[10][10]) {
	//ship 1 <=>
	bool orizontal = rand() % 2;
	int x = 0;
	int y = 0;
	if (orizontal) {
		x = rand() % 8 + 1;
		y = rand() % 10;
		grid[x][y] = 6;
		grid[x - 1][y] = 2;
		grid[x + 1][y] = 3;
	}
	else if (!orizontal) {
		x = rand() % 10;
		y = rand() % 8 + 1;
		grid[x][y] = 7;
		grid[x][y - 1] = 4;
		grid[x][y + 1] = 5;
	}
	//shp 2 <=>
	orizontal = rand() % 2;

	if (orizontal) {
		while (true) {
			x = rand() % 8 + 1;
			y = rand() % 10;

			if (grid[x][y] != 0 || grid[x - 1][y] != 0 || grid[x + 1][y] != 0) {
				continue;
			}
			grid[x][y] = 6;
			grid[x - 1][y] = 2;
			grid[x + 1][y] = 3;
			break;
		}
	}
	else if(!orizontal){
		while (true) {
			x = rand() % 10;
			y = rand() % 8 + 1;

			if (grid[x][y] != 0 || grid[x][y - 1] != 0 || grid[x][y + 1] != 0) {
				continue;
			}
			grid[x][y] = 7;
			grid[x][y - 1] = 4;
			grid[x][y + 1] = 5;
			break;
		}
	}

	//ship 3 <==>
	orizontal = rand() % 2;

	if (orizontal) {
		while (true) {
			x = rand() % 7 + 1;
			y = rand() % 10;

			if (grid[x][y] != 0 || grid[x - 1][y] != 0 || grid[x + 1][y] != 0 || grid[x + 2][y] != 0) {
				continue;
			}
			grid[x][y] = 6;
			grid[x - 1][y] = 2;
			grid[x + 1][y] = 6;
			grid[x + 2][y] = 3;
			break;
		}
	}
	else if (!orizontal) {
		while (true) {
			x = rand() % 10;
			y = rand() % 7 + 1;

			if (grid[x][y] != 0 || grid[x][y - 1] != 0 || grid[x][y + 1] != 0 || grid[x][y + 2] != 0) {
				continue;
			}
			grid[x][y] = 7;
			grid[x][y + 1] = 7;
			grid[x][y - 1] = 4;
			grid[x][y + 2] = 5;
			break;
		}
	}
	//ship 4 <===>
	orizontal = rand() % 2;

	if (orizontal) {
		while (true) {
			x = rand() % 6 + 2;
			y = rand() % 10;

			if (grid[x][y] != 0 || grid[x - 1][y] != 0 || grid[x - 2][y] != 0 || grid[x + 1][y] != 0 || grid[x + 2][y] != 0) {
				continue;
			}
			grid[x][y] = 6;
			grid[x - 2][y] = 2;
			grid[x - 1][y] = 6;
			grid[x + 1][y] = 6;
			grid[x + 2][y] = 3;
			break;
		}
	}
	else if (!orizontal) {
		while (true) {
			x = rand() % 10;
			y = rand() % 6 + 2;

			if (grid[x][y] != 0 || grid[x][y - 1] != 0 || grid[x][y - 2] != 0 || grid[x][y + 1] != 0 || grid[x][y + 2] != 0) {
				continue;
			}
			grid[x][y] = 7;
			grid[x][y + 1] = 7;
			grid[x][y - 1] = 7;
			grid[x][y - 2] = 4;
			grid[x][y + 2] = 5;
			break;
		}
	}
	return;
}

bool playerTurn(int grid[10][10], int discovered[10][10]) {
	cout << "-------------" << endl;
	cout << "  YOUR TURN  " << endl;
	cout << "-------------" << endl << endl;
	printDiscovered(grid, discovered);
	char letters[10]{ 'A','B','C','D','E','F','G','H','I','J' };
	char cellC;
	int cell = 0;
	while (true) {
		while (true) {
			cout << endl << " Insert the cell coordinate(letter)" << endl;
			cin >> cellC;
			bool found = false;
			for (int i = 0;i < 10;i++) {
				if (cellC == letters[i] || toupper(cellC) == letters[i]) {
					found = true;
				}
			}
			if (found) {
				break;
			}
			cout << " Insert a valid coordinate" << endl << endl;
		}
		cellC = toupper(cellC);
		switch (cellC) {
		case 'A':
			cell = 0;
			break;
		case 'B':
			cell = 1;
			break;
		case 'C':
			cell = 2;
			break;
		case 'D':
			cell = 3;
			break;
		case 'E':
			cell = 4;
			break;
		case 'F':
			cell = 5;
			break;
		case 'G':
			cell = 6;
			break;
		case 'H':
			cell = 7;
			break;
		case 'I':
			cell = 8;
			break;
		case 'J':
			cell = 9;
			break;
		}
		cout << endl << " Insert the cell coordinate(number)" << endl;
		int cellI = inputControl(1, 10) - 1;
		if (discovered[cellI][cell] == 1) {
			cout << endl << "Cell already discovered" << endl<<endl;
			continue;
		}
		discovered[cellI][cell] = 1;
		if (grid[cellI][cell] == 0) {
			grid[cellI][cell] = 1;
			return false;
		}
		else if (grid[cellI][cell] == 2 || grid[cellI][cell] == 3 || grid[cellI][cell] == 4 || grid[cellI][cell] == 5 || grid[cellI][cell] == 6 || grid[cellI][cell] == 7) {
			return true;
		}
	}
}

bool twoPlayersTurn(int grid[10][10], int discovered[10][10], string name) {
	cout << "--------------------" << endl;
	cout << "   "<<name<<"'s turn  " << endl;
	cout << "--------------------" << endl << endl;
	printDiscovered(grid, discovered);
	char letters[10]{ 'A','B','C','D','E','F','G','H','I','J' };
	char cellC;
	int cell = 0;
	while (true) {
		while (true) {
			cout << endl << " Insert the cell coordinate(letter)" << endl;
			cin >> cellC;
			bool found = false;
			for (int i = 0;i < 10;i++) {
				if (cellC == letters[i] || toupper(cellC) == letters[i]) {
					found = true;
				}
			}
			if (found) {
				break;
			}
			cout << " Insert a valid coordinate" << endl << endl;
		}
		cellC = toupper(cellC);
		switch (cellC) {
		case 'A':
			cell = 0;
			break;
		case 'B':
			cell = 1;
			break;
		case 'C':
			cell = 2;
			break;
		case 'D':
			cell = 3;
			break;
		case 'E':
			cell = 4;
			break;
		case 'F':
			cell = 5;
			break;
		case 'G':
			cell = 6;
			break;
		case 'H':
			cell = 7;
			break;
		case 'I':
			cell = 8;
			break;
		case 'J':
			cell = 9;
			break;
		}
		cout << endl << " Insert the cell coordinate(number)" << endl;
		int cellI = inputControl(1, 10) - 1;
		if (discovered[cellI][cell] == 1) {
			cout << endl << "Cell already discovered" << endl << endl;
			continue;
		}
		discovered[cellI][cell] = 1;
		if (grid[cellI][cell] == 0) {
			grid[cellI][cell] = 1;
			return false;
		}
		else if (grid[cellI][cell] == 2 || grid[cellI][cell] == 3 || grid[cellI][cell] == 4 || grid[cellI][cell] == 5 || grid[cellI][cell] == 6 || grid[cellI][cell] == 7) {
			return true;
		}
	}
}

bool botTurn(int grid[10][10], int discovered[10][10],bool &hit,string &lastMove) {
	int cellI, cellC;
	if (hit) {
		cellC = stoi(lastMove.substr(0, 1));
		cellI = stoi(lastMove.substr(1, 1));
		int a = cellC;
		int b = cellI;
		int tries = 20;
		while (tries > 0) {
			cellC = a;
			cellI = b;
			int p = rand() % 8 + 1;
			switch (p) {
			case 1: {
				if (cellI > 0 && cellC > 0) {
					cellI--;
					cellC--;
					if (discovered[cellI][cellC] == 1) {
						tries--;
						continue;
					}
				}
				else {
					continue;
				}
				break;
			}
			case 2: {
				if (cellC > 0) {
					cellC--;
					if (discovered[cellI][cellC] == 1) {
						tries--;
						continue;
					}
				}
				else {
					continue;
				}
				break;
			}
			case 3: {
				if (cellC > 0 && cellI < 9) {
					cellC--;
					cellI++;
					if (discovered[cellI][cellC] == 1) {
						tries--;
						continue;
					}
				}
				else {
					continue;
				}
				break;
			}
			case 4: {
				if (cellI < 9) {
					cellI++;
					if (discovered[cellI][cellC] == 1) {
						tries--;
						continue;
					}
				}
				else {
					continue;
				}
				break;
			}
			case 5: {
				if (cellI < 9 && cellC < 9) {
					cellI++;
					cellC++;
					if (discovered[cellI][cellC] == 1) {
						tries--;
						continue;
					}
				}
				else{
					continue;
				}
				break;
			}
			case 6: {
				if (cellC < 9) {
					cellC++;
					if (discovered[cellI][cellC] == 1) {
						tries--;
						continue;
					}
				}
				else {
					continue;
				}
				break;
			}
			case 7: {
				if (cellC < 9 && cellI > 0) {
					cellC++;
					cellI--;
					if (discovered[cellI][cellC] == 1) {
						tries--;
						continue;
					}
				}
				else {
					continue;
				}
				break;
			}
			case 8: {
				if (cellI > 0) {
					cellI--;
					if (discovered[cellI][cellC] == 1) {
						tries--;
						continue;
					}
				}
				else {
					continue;
				}
				break;
			}
			}
			break;
		}
		if (tries == 0) {
			while (true) {
				cellC = rand() % 10;
				cellI = rand() % 10;
				if (discovered[cellI][cellC] == 1) {
					continue;
				}
				break;
			}
		}
	}
	else {
		while (true) {
			cellC = rand() % 10;
			cellI = rand() % 10;
			if (discovered[cellI][cellC] == 1) {
				continue;
			}
			break;
		}
	}
	discovered[cellI][cellC] = 1;
	if (grid[cellI][cellC] == 0) {
		grid[cellI][cellC] = 1;
		hit = false;
		lastMove = "";
		return false;
	}
	else if (grid[cellI][cellC] == 2 || grid[cellI][cellC] == 3 || grid[cellI][cellC] == 4 || grid[cellI][cellC] == 5 || grid[cellI][cellC] == 6 || grid[cellI][cellC] == 7) {
		hit = true;
		lastMove = to_string(cellC) + to_string(cellI);
		return true;
	}
}

bool winControlB(int grid[10][10],int discovered[10][10]) {
	for (int i = 0;i < 10;i++) {
		for (int j = 0;j < 10;j++) {
			if (grid[j][i] >= 2 && grid[j][i] <= 7) {
				if (discovered[j][i] != 1) {
					return false;
				}
			}
		}
	}
	return true;
}

void instructionsB() {
	cout << "--------------" << endl;
	cout << " INSTRUCTIONS " << endl;
	cout << "--------------" << endl << endl;

	cout << "To move around the ships" << endl;
	cout << "you use arrows keys." << endl;
	cout << "To rotate them you use space" << endl;
	cout << "and for placing them simply press enter" << endl;
	cout << endl << "(Press enter to start the game)" << endl;
	cin.get();
}

void battleship() {
	srand(time(0));

	vector <string> l = { "New game","Load game","Exit" };
	vector <string> s = { "One player","Two player","Exit" };
	string message = "";


	system("cls");
	int load = 0;

	int multi = menu(s, "BATTLESHIP", message);
	switch (multi) {
	case 1: {
		int gridP[10][10];
		int discoveredP[10][10];
		int gridB[10][10];
		int discoveredB[10][10];
		string lastMove = "";
		bool hit = false;
		while (true) {
			load = menu(l, "ONE PLAYER", message);
			message = "";

			if (load == 3) {
				system("cls");
				return;
			}

			if (load == 2) {
				ifstream file(BATTLESHIP);
				if (!file.is_open() || file.peek() == ifstream::traits_type::eof()) {
					message = "No game saved";
					continue;
				}
				file.close();
			}
			break;
		}
		if (load == 1) {
			createGrid(gridB);
			createGrid(gridP);
			createGrid(discoveredP);
			createGrid(discoveredB);
			system("cls");
			instructionsB();
			system("cls");
			positionShipsPlayer(gridP);
			positionShipsBot(gridB);
			bool won = false;
			while (true) {
				while (true) {
					system("cls");
					bool ship = playerTurn(gridB, discoveredP);
					system("cls");
					printDiscovered(gridB, discoveredP);
					won = winControlB(gridB, discoveredP);
					if (won) {
						system("cls");
						printGridB(gridB);
						cout << endl << "YOU WIN" << endl;
						ofstream(BATTLESHIP, ios::trunc).close();
						break;
					}
					saveGrids(gridP, discoveredP, gridB, discoveredB);
					if (ship) {
						continue;
					}
					cout << endl << "(Press enter to continue)";
					cin.get();
					break;
				}
				if (won) {
					break;
				}
				while (true) {
					system("cls");
					bool ship = botTurn(gridP, discoveredB, hit, lastMove);
					cout << "------------" << endl;
					cout << "  BOT TURN  " << endl;
					cout << "------------" << endl << endl;
					printDiscovered(gridP, discoveredB);
					won = winControlB(gridP, discoveredB);
					if (won) {
						system("cls");
						printGridB(gridP);
						cout << endl << "THE BOT WINS" << endl;
						cout << endl << " his board:" << endl << endl;
						ofstream(BATTLESHIP, ios::trunc).close();
						printGridB(gridB);
						break;
					}
					saveGrids(gridP, discoveredP, gridB, discoveredB);
					cout << endl << "(Press enter to continue)";
					cin.get();
					if (ship) {
						continue;
					}
					break;
				}
				if (won) {
					break;
				}
			}
			ofstream file(BATTLESHIP, ios::trunc);
			file.close();
			cout << endl << "(Press enter to exit)" << endl;
			cin.get();
			system("cls");
			return;
		}
		else if (load == 2) {
			loadGrids(gridP, discoveredP, gridB, discoveredB);
			bool won = false;
			while (true) {
				while (true) {
					system("cls");
					bool ship = playerTurn(gridB, discoveredP);
					system("cls");
					printDiscovered(gridB, discoveredP);
					won = winControlB(gridB, discoveredP);
					if (won) {
						system("cls");
						printGridB(gridB);
						cout << endl << "YOU WIN" << endl;
						ofstream(BATTLESHIP, ios::trunc).close();
						break;
					}
					saveGrids(gridP, discoveredP, gridB, discoveredB);
					cout << endl << "(Press enter to continue)";
					cin.get();
					if (ship) {
						continue;
					}
					break;
				}
				if (won) {
					break;
				}
				while (true) {
					system("cls");
					bool ship = botTurn(gridP, discoveredB, hit, lastMove);
					cout << "------------" << endl;
					cout << "  BOT TURN  " << endl;
					cout << "------------" << endl << endl;
					printDiscovered(gridP, discoveredB);
					won = winControlB(gridP, discoveredB);
					if (won) {
						system("cls");
						printGridB(gridP);
						cout << endl << "THE BOT WINS" << endl;
						cout << endl << " His board:" << endl << endl;
						ofstream(BATTLESHIP, ios::trunc).close();
						printGridB(gridB);
						break;
					}
					saveGrids(gridP, discoveredP, gridB, discoveredB);
					cout << endl << "(Press enter to continue)";
					cin.get();
					if (ship) {
						continue;
					}
					break;
				}
				if (won) {
					break;
				}
			}
			ofstream file(BATTLESHIP, ios::trunc);
			file.close();
			cout << endl << "(Press enter to exit)" << endl;
			cin.get();
			system("cls");
			return;
		}
	}
	case 2: {
		int gridP1[10][10];
		int gridP2[10][10];
		int discoveredP1[10][10];
		int discoveredP2[10][10];
		bool win = false;
		while (true) {
			load = menu(l, "TWO PLAYER", message);
			message = "";

			if (load == 3) {
				system("cls");
				return;
			}

			if (load == 2) {
				ifstream file(BATTLESHIP2);
				if (!file.is_open() || file.peek() == ifstream::traits_type::eof()) {
					message = "No game saved";
					continue;
				}
				file.close();
			}
			break;
		}
		switch (load) {
		case 1: {
			createGrid(gridP1);
			createGrid(gridP2);
			createGrid(discoveredP1);
			createGrid(discoveredP2);
			system("cls");
			cout << "----------------" << endl;
			cout << "  SELECT NAMES  " << endl;
			cout << "----------------" << endl << endl;
			string p1;
			string p2;
			cout << "First player name: ";
			getline(cin, p1);
			cout << endl << "Second player name: ";
			getline(cin, p2);
			system("cls");
			instructionsB();
			system("cls");
			cout << p1 << " cover your screen from " << p2 << endl;
			cout << endl << "(Press enter to start placing the ships)" << endl;
			cin.get();
			positionShipsPlayer(gridP1);
			system("cls");
			cout << "Pass the computer to " << p2 << endl;
			cout << endl << "(Press enter to start placing the ships)" << endl;
			cin.get();
			positionShipsPlayer(gridP2);
			while (true) {
				while (true) {
					system("cls");
					bool ship = false;
					ship = twoPlayersTurn(gridP2, discoveredP1, p1);
					system("cls");
					saveTwo(gridP1, gridP2, discoveredP1, discoveredP2, p1, p2);
					win = winControlB(gridP2, discoveredP1);
					if (win) {
						cout << p1 << " WON!" << endl;
						ofstream(BATTLESHIP2, ios::trunc).close();
						break;
					}
					if (ship) {
						continue;
					}
					break;
				}
				if (win) {
					break;
				}
				printDiscovered(gridP2, discoveredP1);
				cout << endl << "(Press enter for next turn)" << endl;
				cin.get();
				while (true) {
					bool ship = false;
					system("cls");
					ship = twoPlayersTurn(gridP1, discoveredP2, p2);
					system("cls");
					saveTwo(gridP1, gridP2, discoveredP1, discoveredP2, p1, p2);
					win = winControlB(gridP1, discoveredP2);
					if (win) {
						cout << p2 << " WON!" << endl;
						ofstream(BATTLESHIP2, ios::trunc).close();
						break;
					}
					if (ship) {
						continue;
					}
					break;
				}
				if (win) {
					break;
				}
				printDiscovered(gridP1, discoveredP2);
				cout << endl << "(Press enter for next turn)" << endl;
				cin.get();
			}
			cout << endl << "(Press enter to reveal the grids)" << endl;
			cin.get();
			system("cls");
			cout << "-------------------" << endl;
			cout << "   " << p1 << "'s grid" << endl;
			cout << "-------------------" << endl << endl;
			printGridB(gridP1);
			cout << endl;
			cout << "-------------------" << endl;
			cout << "   " << p2 << "'s grid" << endl;
			cout << "-------------------" << endl << endl;
			printGridB(gridP2);
			cout << endl << endl << "(Press enter to exit)" << endl;
			cin.get();
			system("cls");
			return;
		}
		case 2: {
			string p1, p2;
			loadTwo(gridP1, gridP2, discoveredP1, discoveredP2, p1, p2);
			while (true) {
				while (true) {
					system("cls");
					bool ship = false;
					ship = twoPlayersTurn(gridP2, discoveredP1, p1);
					system("cls");
					saveTwo(gridP1, gridP2, discoveredP1, discoveredP2, p1, p2);
					win = winControlB(gridP2, discoveredP1);
					if (win) {
						cout << p1 << " WON!" << endl;
						ofstream(BATTLESHIP2, ios::trunc).close();
						break;
					}
					if (ship) {
						continue;
					}
					break;
				}
				if (win) {
					break;
				}
				printDiscovered(gridP2, discoveredP1);
				cout << endl << "(Press enter for next turn)" << endl;
				cin.get();
				while (true) {
					bool ship = false;
					system("cls");
					ship = twoPlayersTurn(gridP1, discoveredP2, p2);
					system("cls");
					saveTwo(gridP1, gridP2, discoveredP1, discoveredP2, p1, p2);
					win = winControlB(gridP1, discoveredP2);
					if (win) {
						cout << p2 << " WON!" << endl;
						ofstream(BATTLESHIP2, ios::trunc).close();
						break;
					}
					if (ship) {
						continue;
					}
					break;
				}
				if (win) {
					break;
				}
				printDiscovered(gridP1, discoveredP2);
				cout << endl << "(Press enter for next turn)" << endl;
				cin.get();
			}
			cout << endl << "(Press enter to reveal the grids)" << endl;
			cin.get();
			system("cls");
			cout << "-------------------" << endl;
			cout << "   " << p1 << "'s grid" << endl;
			cout << "-------------------" << endl << endl;
			printGridB(gridP1);
			cout << endl;
			cout << "-------------------" << endl;
			cout << "   " << p2 << "'s grid" << endl;
			cout << "-------------------" << endl << endl;
			printGridB(gridP2);
			cout << endl << endl << "(Press enter to exit)" << endl;
			cin.get();
			system("cls");
			return;
		}
		}
	}
	}
}
