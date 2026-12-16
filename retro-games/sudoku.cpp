#include "programs.h"
#include "games.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <cstdlib>
#include <limits>
#include <cctype>

using namespace std;

const string SUDOKU = "sudoku.txt";

void saveSodu(int grid[9][9], int complete[9][9], bool stay[9][9], int hints) {
	ofstream file(SUDOKU);
	if (!file.is_open()) {
		cout << "Unable to save the file" << endl;
		return;
	}

	for (int i = 0;i < 9;i++) {
		for (int j = 0; j < 9;j++) {
			file << grid[i][j] << ";" << stay[i][j] << ";";
		}
	}
	file << endl;
	for (int i = 0;i < 9;i++) {
		for (int j = 0;j < 9;j++) {
			file << complete[i][j] << ";";
		}
	}
	file << endl;
	file << hints << ";";
	file << endl;
	file.close();
}

bool loadSodu(int grid[9][9], int complete[9][9], bool stay[9][9], int& hints) {
	ifstream file(SUDOKU);
	if (!file.is_open() || file.peek() == ifstream::traits_type::eof()) {
		cout << "Unable to open the file" << endl;
		return false;
	}

	string line;
	if (getline(file, line)) {
		stringstream ss(line);
		string value;
		string color;
		for (int i = 0; i < 9;i++) {
			for (int j = 0;j < 9;j++) {
				getline(ss, value, ';');
				grid[i][j] = stoi(value);
				getline(ss, color, ';');
				stay[i][j] = (bool)stoi(color);
			}
		}
	}

	if (getline(file, line)) {
		stringstream ss(line);
		string value;
		for (int i = 0;i < 9;i++) {
			for (int j = 0;j < 9;j++) {
				getline(ss, value, ';');
				complete[i][j] = stoi(value);
			}
		}

	}

	if (getline(file, line)) {
		stringstream ss(line);
		string hint;
		getline(ss, hint, ';');
		hints = stoi(hint);
	}
	file.close();
	return true;
}

void soduInstructions() {
	system("cls");
	char letters[9]{ 'A','B','C','D','E','F','G','H','I' };
	cout << "------------------" << endl;
	cout << "   INSTRUCTIONS   " << endl;
	cout << "------------------" << endl;
	cout << endl << "To choose a cell " << endl;
	cout << "Insert the coordinates" << endl;
	cout << "e.g.( A  4)." << endl << endl;
	int pos = 0;
	cout << "    1   2   3   4   5   6   7   8   9  " << endl;
	cout << "   |----------+-----------+-----------|" << endl;
	for (int i = 0;i < 3;i++) {
		for (int j = 0;j < 3;j++) {
			cout << " " << letters[pos];
			cout << " |.   .   . | .   .   . | .   .   . |" << endl;
			pos++;
		}
		cout << "   |----------+-----------+-----------|" << endl;
	}

	cout << endl << "(press enter to continue)" << endl;
	cin.get();
	system("cls");
	return;
}

void soduGrid(int grid[9][9], bool stay[9][9]) {
	char letters[9]{ 'A','B','C','D','E','F','G','H','I' };

	cout << "    1   2   3   4   5   6   7   8   9  " << endl;
	cout << "   |----------+-----------+-----------|" << endl;
	for (int i = 0; i < 9;i++) {
		cout << " " << letters[i] << " |";
		for (int j = 0;j < 9;j++) {
			if (grid[i][j] == 0) {
				cout << ".";
			}
			else {
				if (stay[i][j] == true) {
					cout << "\033[36m" << grid[i][j] << "\033[0m";
				}
				else {
					cout << grid[i][j];
				}
			}

			if ((j + 1) % 3 == 0) {
				cout << " | ";
			}
			else {
				cout << "   ";
			}
		}
		cout << endl;
		if ((i + 1) % 3 == 0) {
			cout << "   |----------+-----------+-----------|" << endl;

		}
	}
}

void soduGenerate(int grid[9][9], int complete[9][9]) {
	int row[9][9] = { 0 };
	int column[9][9] = { 0 };
	int box[9][9] = { 0 };

	int n;
	for (int i = 0; i < 9; i++) {
		for (int j = 0; j < 9;j++) {
			int tries = 0;
			while (true) {
				bool rowB = false;
				bool columnB = false;
				bool boxB = false;
				n = rand() % 9 + 1;
				for (int a = 0;a < 9;a++) {
					if (row[i][a] == n) {
						rowB = true;
					}
				}
				for (int a = 0; a < 9; a++) {
					if (column[a][j] == n) {
						columnB = true;
					}
				}
				int b;
				if (i < 3 && j < 3) b = 0;
				else if (i < 3 && j < 6 && j >= 3) b = 1;
				else if (i < 3 && j < 9 && j >= 6) b = 2;
				else if (i < 6 && i >= 3 && j < 3) b = 3;
				else if (i < 6 && i >= 3 && j < 6 && j >= 3) b = 4;
				else if (i < 6 && i >= 3 && j < 9 && j >= 6) b = 5;
				else if (i < 9 && i >= 6 && j < 3) b = 6;
				else if (i < 9 && i >= 6 && j < 6 && j >= 3) b = 7;
				else if (i < 9 && i >= 6 && j < 9 && j >= 6) b = 8;

				for (int a = 0; a < 9; a++) {
					if (box[b][a] == n) {
						boxB = true;
					}
				}

				if (!rowB && !columnB && !boxB) {
					grid[i][j] = n;
					row[i][j] = n;
					column[i][j] = n;
					for (int a = 0; a < 9; a++) {
						if (box[b][a] == 0) {
							box[b][a] = n;
							break;
						}
					}
					break;
				}
				tries++;
				if (tries > 50) {
					for (int a = 0; a < 9; a++) {
						for (int c = 0;c < 9;c++) {
							grid[a][c] = 0;
							row[a][c] = 0;
							column[a][c] = 0;
							box[a][c] = 0;
						}
					}
					i = 0;
					j = -1;
					break;
				}
			}
		}
	}
	for (int i = 0;i < 9;i++) {
		for (int j = 0;j < 9;j++) {
			complete[i][j] = grid[i][j];
		}
	}
}

void soduDelete(int grid[9][9], bool stay[9][9], int difficulty) {
	int eliminate = 0;

	int goal = 0;
	switch (difficulty) {
	case 1: {
		goal = 43;
		break;
	}
	case 2: {
		goal = 49;
		break;
	}
	case 3: {
		goal = 55;
		break;
	}
	}

	while (eliminate < goal) {
		for (int i = 0; i < 9;i++) {
			for (int j = 0;j < 9;j++) {
				int p = rand() % 2;
				if (p == 0 && grid[i][j]) {
					grid[i][j] = 0;
					eliminate++;
				}
				if (eliminate == goal) {
					for (int i = 0;i < 9;i++) {
						for (int j = 0;j < 9;j++) {
							if (grid[i][j] != 0) {
								stay[i][j] = true;
							}
						}
					}
					return;
				}
			}
		}
	}
}

void soduPlay(int grid[9][9], int complete[9][9], bool stay[9][9], int& hints) {
	char letters[9]{ 'A','B','C','D','E','F','G','H','I' };
	char cellC;
	int cell;
	int cellI;
	int option;
	while (true) {
		cout << "1. add number" << endl;
		cout << "2. delete number" << endl;
		cout << "3. hint" << endl;
		option = inputControl(1, 3);

		if (option == 3) {
			if (hints <= 0) {
				cout << "You have finished your hints" << endl;
				continue;
			}
		}

		if (option == 2) {
			bool first = true;
			for (int i = 0;i < 9;i++) {
				for (int j = 0;j < 9;j++) {
					if (grid[i][j] != 0 && stay[i][j] != true) {
						first = false;
						break;
					}
				}
			}
			if (first) {
				cout << "Can't delete a cell yet" << endl;
				continue;
			}
		}
		break;
	}
	while (true) {
		while (true) {
			cout << "select the cell(letter)" << endl;

			string letterInput;
			cin >> letterInput;
			cin.ignore(numeric_limits<streamsize>::max(), '\n');

			if (letterInput.length() != 1) {
				cout << "Insert a valid coordinate" << endl;
				continue;
			}
			cellC = letterInput[0];
			cellC = toupper(cellC);
			if (cellC != 'A' && cellC != 'B' && cellC != 'C' && cellC != 'D' && cellC != 'E' && cellC != 'F' && cellC != 'G' && cellC != 'H' && cellC != 'I') {
				cout << "Insert a valid coordinate" << endl;
				continue;
			}
			for (int i = 0;i < 9;i++) {
				if (cellC == letters[i]) {
					cell = i;
					break;
				}
			}

			break;
		}
		cout << "select the cell(number)" << endl;
		cellI = inputControl(1, 9);
		cellI--;
		if (option == 1) {
			if (grid[cell][cellI] != 0) {
				cout << "Cell already discovered" << endl;
				continue;
			}
		}
		else if (option == 2) {
			if (stay[cell][cellI] == true) {
				cout << "Can't delete this cell" << endl;
				continue;
			}
			if (grid[cell][cellI] == 0) {
				cout << "Can't delete this cell" << endl;
				continue;
			}
		}
		else if (option == 3) {
			if (grid[cell][cellI] != 0) {
				cout << "You already discovered that cell" << endl;
				continue;
			}
			else {
				grid[cell][cellI] = complete[cell][cellI];
				stay[cell][cellI] = true;
				hints--;
				break;
			}
		}
		break;
	}
	if (option == 1) {
		cout << "Insert the value: " << endl;
		grid[cell][cellI] = inputControl(1, 9);
		return;
	}
	else if (option == 2) {
		grid[cell][cellI] = 0;
		return;
	}
}

bool soduWin(int grid[9][9]) {

	for (int i = 0; i < 9; i++) {
		for (int j = 0;j < 9;j++) {
			if (grid[i][j] == 0) {
				return false;
			}
		}
	}

	int row[9];
	for (int i = 0;i < 9;i++) {
		for (int j = 0;j < 9;j++) {
			for (int p = 0;p < j;p++) {
				if (grid[i][j] == row[p]) {
					return false;
				}
			}
			row[j] = grid[i][j];
		}
	}

	int col[9];
	for (int j = 0;j < 9;j++) {
		for (int i = 0;i < 9;i++) {
			for (int p = 0;p < i;p++) {
				if (grid[i][j] == col[p]) {
					return false;
				}
			}
			col[i] = grid[i][j];
		}
	}

	int box[9][9] = { 0 };
	for (int i = 0;i < 9;i++) {
		for (int j = 0;j < 9;j++) {
			int b;
			if (i < 3 && j < 3) b = 0;
			else if (i < 3 && j < 6 && j >= 3) b = 1;
			else if (i < 3 && j < 9 && j >= 6) b = 2;
			else if (i < 6 && i >= 3 && j < 3) b = 3;
			else if (i < 6 && i >= 3 && j < 6 && j >= 3) b = 4;
			else if (i < 6 && i >= 3 && j < 9 && j >= 6) b = 5;
			else if (i < 9 && i >= 6 && j < 3) b = 6;
			else if (i < 9 && i >= 6 && j < 6 && j >= 3) b = 7;
			else if (i < 9 && i >= 6 && j < 9 && j >= 6) b = 8;

			for (int p = 0; p < 9; p++) {
				if (box[b][p] == grid[i][j]) {
					return false;
				}
			}

			for (int p = 0; p < 9; p++) {
				if (box[b][p] == 0) {
					box[b][p] = grid[i][j];
					break;
				}
			}
		}
	}
	return true;
}

void sudoku() {
	cout << "-----------------" << endl;
	cout << "      SUDOKU     " << endl;
	cout << "-----------------" << endl;
	cout << "1. New game" << endl;
	cout << "2. Load game" << endl;
	cout << "3. exit" << endl;
	int option = inputControl(1, 3);

	if (option == 3) {
		return;
	}
	int grid[9][9];
	int complete[9][9];
	bool stay[9][9] = { false };
	int difficulty = 0;
	bool win = false;
	int hints = 3;

	if (option == 2) {
		bool open = loadSodu(grid, complete, stay, hints);
		if (open == false) {
			cout << "No game saved" << endl;
			cout << "(press enter to continue)" << endl;
			cin.get();
			option = 1;
		}
	}

	if (option == 1) {
		system("cls");
		cout << "-----------------" << endl;
		cout << "      SUDOKU     " << endl;
		cout << "-----------------" << endl;
		cout << "1. Easy          " << endl;
		cout << "2. Medium        " << endl;
		cout << "3. Hard          " << endl;
		difficulty = inputControl(1, 3);
		soduGenerate(grid, complete);
		soduInstructions();

		switch (difficulty) {
		case 1: {
			soduDelete(grid, stay, 1);
			system("cls");
			soduGrid(grid, stay);
			cout << endl << "Hints: " << hints << endl << endl;
			while (!win) {
				soduPlay(grid, complete, stay, hints);
				system("cls");
				soduGrid(grid, stay);
				cout << "Hints: " << hints << endl;
				win = soduWin(grid);
				saveSodu(grid, complete, stay, hints);
			}
			cout << "YOU WIN!!!" << endl;
			ofstream(SUDOKU, ios::trunc).close();
			cout << endl << "(Press enter to exit)" << endl;
			cin.get();
			break;
		}
		case 2: {
			soduDelete(grid, stay, 2);
			system("cls");
			soduGrid(grid, stay);
			cout << endl << "Hints: " << hints << endl << endl;
			while (!win) {
				soduPlay(grid, complete, stay, hints);
				system("cls");
				soduGrid(grid, stay);
				cout << "Hints: " << hints << endl;
				win = soduWin(grid);
				saveSodu(grid, complete, stay, hints);
			}
			cout << "YOU WIN!!!" << endl;
			ofstream(SUDOKU, ios::trunc).close();
			cout << endl << "(Press enter to exit)" << endl;
			cin.get();
			break;
		}
		case 3: {
			soduDelete(grid, stay, 3);
			system("cls");
			soduGrid(grid, stay);
			cout << endl << "Hints: " << hints << endl << endl;
			while (!win) {
				soduPlay(grid, complete, stay, hints);
				system("cls");
				soduGrid(grid, stay);
				cout << "Hints: " << hints << endl;
				win = soduWin(grid);
				saveSodu(grid, complete, stay, hints);
			}
			cout << "YOU WIN!!!" << endl;
			ofstream(SUDOKU, ios::trunc).close();
			cout << endl << "(Press enter to exit)" << endl;
			cin.get();
			break;
		}
		}
	}
	else if (option == 2) {
		system("cls");
		soduGrid(grid, stay);
		cout << endl << "Hints: " << hints << endl << endl;
		while (!win) {
			soduPlay(grid, complete, stay, hints);
			system("cls");
			soduGrid(grid, stay);
			cout << "Hints: " << hints << endl;
			win = soduWin(grid);
			saveSodu(grid, complete, stay, hints);
		}
		cout << "YOU WIN!!!" << endl;
		ofstream(SUDOKU, ios::trunc).close();
		cout << endl << "(Press enter to exit)" << endl;
		cin.get();
	}
	return;
}