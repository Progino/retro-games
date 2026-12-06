#include <iostream>
#include <string>
#include <cstdlib> 
#include <ctime>
#include <cctype>
#include <limits>
#include <chrono>
#include <fstream>
#include <sstream>
#define ROWS 10
#define COLUMNS 10

using namespace std;
using namespace std::chrono;

const string FILENAME = "minesweeper.txt";
const string TICONE = "ticTacToeOne.txt";
const string TICTWO = "ticTacToeTwo.txt";
const string SUDOKU = "sudoku.txt";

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

void saveGame(int l[ROWS][COLUMNS], char v[ROWS][COLUMNS], int time) {
	ofstream file(FILENAME);
	if (!file.is_open()) {
		cout << "Error: Could not save data to file!" << endl;
		return;
	}
	file << time << endl;
	for (int j = 0;j < ROWS;j++) {
		for (int i = 0;i < COLUMNS;i++) {
			file << l[j][i] << ",";
		}
	}
	file  << endl;
	for (int j = 0;j < ROWS;j++) {
		for (int i = 0;i < COLUMNS;i++) {
			file << (int)v[j][i] << ",";
		}
	}
	file <<endl;
	file.close();
}

int loadTime() {
	ifstream file(FILENAME);
	if (!file.is_open()) {
		return 0;
	}
	string time;
	if (getline(file, time)) {
		file.close();
		if (time.empty()) return 0;
		return stoi(time);
	}
	file.close();
	return 0;
}

void loadLogicGrid(int l[ROWS][COLUMNS]) {
	ifstream file(FILENAME);
	if (!file.is_open()) {
		return;
	}
	
	string line;
	getline(file, line);

	if (getline(file, line)) {
		stringstream ss(line);
		string cell;
		for (int j = 0; j < ROWS; j++) {
			for (int i = 0; i < COLUMNS; i++) {
				if (getline(ss, cell, ',')) {
					l[j][i] = stoi(cell);
				}
			}
		}
	}
	file.close();
}

void loadVisualGrid(char v[ROWS][COLUMNS]) {
	ifstream file(FILENAME);
	if (!file.is_open()) {
		return;
	}

	string line;
	getline(file, line);
	getline(file, line);

	if (getline(file, line)) {
		stringstream ss(line);
		string cell;
		for (int j = 0; j < ROWS; j++) {
			for (int i = 0; i < COLUMNS; i++) {
				if (getline(ss, cell, ',')) {
					v[j][i] = (char)stoi(cell);
				}
			}
		}
	}
	file.close();
}

string formatTimeStr(int totalSeconds) {
	int hours = totalSeconds / 3600;
	int minutes = (totalSeconds % 3600) / 60;
	int seconds = totalSeconds % 60;

	string hh = (hours < 10 ? "0" : "") + to_string(hours);
	string mm = (minutes < 10 ? "0" : "") + to_string(minutes);
	string ss = (seconds < 10 ? "0" : "") + to_string(seconds);

	return hh + ":" + mm + ":" + ss;
}

void printColoredCell(char c) {
	switch (c) {
	case '.': 
		cout << "\033[90m.\033[0m  "; 
		break;
	case '0': 
		cout << "0  ";
		break;
	case '1': 
		cout << "\033[34m1\033[0m  "; 
		break;
	case '2': 
		cout << "\033[32m2\033[0m  "; 
		break;
	case '3': 
		cout << "\033[31m3\033[0m  ";
		break;
	case '4': 
		cout << "\033[35m4\033[0m  "; 
		break;
	case '5': 
		cout << "\033[35m5\033[0m  "; 
		break;
	case '6': 
		cout << "\033[36m6\033[0m  "; 
		break;
	case '7': 
		cout << "\033[94m7\033[0m  ";
		break;
	case '8': 
		cout << "\033[95m8\033[0m  "; 
		break;
	case 'F': 
		cout << "\033[91mF\033[0m  "; 
		break;
	case 'X': 
		cout << "\033[101\033[mX\033[0m  ";
		break;
	default: 
		cout << c << "  "; 
		break;
	}
}

void printGrid(char v[ROWS][COLUMNS],bool fM,int minesP) {
	char coordinates[10]{ 'A','B','C','D','E','F','G','H','I','J' };

	int minesLeft = minesP;
	if (fM) {
		for (int j = 0; j < ROWS; j++) {
			for (int i = 0; i < COLUMNS; i++) {
				v[j][i] = '.';
			}
		}
	}

	cout << "     1  2  3  4  5  6  7  8  9  10" <<endl;
	cout << "    ------------------------------" << endl;
	for (int j = 0;j < ROWS;j++) {
		cout << " " << coordinates[j] << " | ";
		for (int i = 0;i < COLUMNS;i++) {
			printColoredCell(v[j][i]);
		}
		cout << endl;
	}
	cout << endl;
	cout << "            MINES LEFT: " << minesLeft << "            "<<endl << endl;
}

void printFinalGrid(char v[ROWS][COLUMNS], int l[ROWS][COLUMNS]) {
	char coordinates[10]{ 'A','B','C','D','E','F','G','H','I','J' };

	cout << "     1  2  3  4  5  6  7  8  9  10" << endl;
	cout << "    ------------------------------" << endl;
	for (int j = 0;j < ROWS;j++) {
		cout << " " << coordinates[j] << " |";
		for (int i = 0;i < COLUMNS;i++) {
			if (l[j][i] == -1) {
				v[j][i] = 'X';
			}
			printColoredCell(v[j][i]);
		}
		cout << endl;
	}
}

void addMines(int l[ROWS][COLUMNS],int cx,int cy,int minesP){

	for (int j = 0; j < ROWS; j++) {
		for (int i = 0; i < COLUMNS; i++) {
			l[j][i] = 0;
		}
	}

	int mines = 0;

	

	while (mines < minesP) {
		int randomRow = rand() % 10;
		int randomColumn = rand() % 10;

		if (!(randomRow >= cx -1 && randomRow <= cx + 1 && randomColumn >= cy - 1 && randomColumn <= cy + 1)){
			l[randomRow][randomColumn] = -1;
			mines++;
		}
	}

	for (int j = 0; j < ROWS; j++) {
		for (int i = 0; i < COLUMNS; i++) {
			int number = 0;
			if (l[j][i] == -1) {
				continue;
			}
			if (i>0 && l[j][i - 1] == -1) {
				number++;
			}
			if (i > 0 && j>0 && l[j-1][i-1] == -1) {
				number++;
			}
			if (j > 0 && l[j-1][i] == -1) {
				number++;
			}
			if (i < (COLUMNS -1) && j>0 && l[j - 1][i + 1] == -1) {
				number++;
			}
			if (i < (COLUMNS -1) && l[j][i + 1] == -1) {
				number++;
			}
			if (i < (COLUMNS - 1) && j<(ROWS-1) && l[j+1][i + 1] == -1) {
				number++;
			}
			if (j < (ROWS - 1) && l[j+1][i] == -1) {
				number++;
			}
			if (i > 0 && j < (ROWS - 1) && l[j+1][i - 1] == -1) {
				number++;
			}
			l[j][i] = number;
		}
	}
}

bool addFlag(char v[ROWS][COLUMNS], int cx, int cy) {
	bool occupied = false;
	if (v[cx][cy] == '.') {
		v[cx][cy] = 'F';
		return occupied;
	}
	else {
		cout << "Cell already discovered"<<endl;
		occupied = true;
		return occupied;
	}
}

bool revealCell(int l[ROWS][COLUMNS], char v[ROWS][COLUMNS], int cx, int cy, bool manualClick = false) {
	bool gameOver = false;
	

	if (v[cx][cy] == 'F') {
		return false;
	}
	
	if (v[cx][cy] >= '1' && v[cx][cy] <= '8') {
		if (manualClick) {
			goto checkNear;
		}
		else {
			return false;
		}
		
	}

	if (v[cx][cy] == '0') {
		return false;
	}


	if (l[cx][cy] == -1) {
		gameOver = true;
		v[cx][cy] = 'X';
		return gameOver;
	}
	else if (l[cx][cy] == 0) {
		v[cx][cy] = '0';
		if (cy > 0) {
			revealCell(l, v, cx, cy - 1);
		}
		if (cy > 0 && cx > 0) {
			revealCell(l, v, cx - 1, cy - 1);
		}
		if (cx > 0) {
			revealCell(l, v, cx-1, cy);
		}
		if (cx > 0 && cy < 9) {
			revealCell(l, v, cx - 1, cy + 1);
		}
		if (cy < 9){
			revealCell(l, v, cx, cy + 1);
		}
		if (cx < 9 && cy < 9) {
			revealCell(l, v, cx + 1, cy + 1);
		}
		if (cx < 9) {
			revealCell(l, v, cx + 1, cy);
		}
		if (cx < 9 && cy > 0) {
			revealCell(l, v, cx + 1, cy - 1);
		}
	}
	else if (l[cx][cy] < 8 && l[cx][cy] > 0) {
		v[cx][cy] = l[cx][cy] + '0';

		checkNear:

		int flags = 0;
		if (cy > 0 && v[cx][cy - 1] == 'F') {
			flags++;
		}
		if (cy > 0 && cx > 0 && v[cx - 1][cy - 1] == 'F') {
			flags++;
		}
		if (cx > 0 && v[cx - 1][cy] == 'F') {
			flags++;
		}
		if (cx > 0 && cy < 9 && v[cx - 1][cy + 1] == 'F') {
			flags++;
		}
		if (cy < 9 && v[cx][cy + 1] == 'F') {
			flags++;
		}
		if (cx < 9 && cy < 9 && v[cx + 1][cy + 1] == 'F') {
			flags++;
		}
		if (cx < 9 && v[cx + 1][cy] == 'F') {
			flags++;
		}
		if (cx < 9 && cy > 0 && v[cx + 1][cy - 1] == 'F') {
			flags++;
		}
		if (flags == l[cx][cy]) {
			if (cy > 0 && revealCell(l, v, cx, cy - 1)) {
				gameOver = true;
			}
			if (cy > 0 && cx > 0 && revealCell(l, v, cx - 1, cy - 1)) {
				gameOver = true;
			}
			if (cx > 0 && revealCell(l, v, cx - 1, cy)) {
				gameOver = true;
			}
			if (cx > 0 && cy < 9 && revealCell(l, v, cx - 1, cy + 1)) {
				gameOver = true;
			}
			if (cy < 9 && revealCell(l, v, cx, cy + 1)) {
				gameOver = true;
			}
			if (cx < 9 && cy < 9 && revealCell(l, v, cx + 1, cy + 1)) {
				gameOver = true;
			}
			if (cx < 9 && revealCell(l, v, cx + 1, cy)) {
				gameOver = true;
			}
			if (cx < 9 && cy > 0 && revealCell(l, v, cx + 1, cy - 1)) {
				gameOver = true;
			}
		}
	}
	else {
		v[cx][cy] = l[cx][cy]+'0';
	}
	return gameOver;
}

bool winControl(int l[ROWS][COLUMNS], char v[ROWS][COLUMNS],int minesP) {
	bool won = false;
	int flags = 0;
	int mines = 0;
	for (int j = 0; j < ROWS; j++) {
		for (int i = 0; i < COLUMNS; i++) {
			if (v[j][i] == 'F' && l[j][i]== -1) {
				flags++;
			}
			if (v[j][i] == '.') {
				mines++;
			}
		}
	}
	
	if (mines+flags == minesP) {
		won = true;
	}
	return won;
}

void minesweeper() {
	bool gameOver = false;
	bool won = false;
	bool firstMove = true;
	int discoveredCells = 0;
	char cellC;
	int cellCI;
	char coordinates[10]{ 'A','B','C','D','E','F','G','H','I','J' };
	int cellI;

	int logicGrid[ROWS][COLUMNS];
	char visualGrid[ROWS][COLUMNS];

	steady_clock::time_point start_time;

	int easyMines = 5;
	int mediumMines = 15;
	int hardMines = 25;
	int mines = easyMines;
	int time = 0;

	while (true) {
		cout << endl << "      MINESWEEPER" << endl;
		cout << "------------------------" << endl;
		cout << "1. New game" << endl << "2. Load game" << endl << "3. Exit" << endl;
		int loadOption = inputControl(1, 3);
		if (loadOption == 1) {
			system("cls");
		}
		if (loadOption == 2) {
			system("cls");
			time = loadTime();
			if (time == 0) {
				cout << "No game saved" << endl;
				continue;
			}
			loadLogicGrid(logicGrid);
			loadVisualGrid(visualGrid);

			mines = 0;
			for (int j = 0;j < ROWS;j++) {
				for (int i = 0;i < COLUMNS;i++) {
					if (logicGrid[j][i] == -1) mines++;
				}
			}
			if (mines == 0) mines = easyMines;


			firstMove = false;
			printGrid(visualGrid, firstMove, mines);
			start_time = steady_clock::now();
		}
		if (loadOption == 3) {
			return;

		}

		while (firstMove) {
			cout << "Select the difficulty: " << endl;
			cout << "1. Easy(5 mines)" << endl;
			cout << "2. Medium(15 mines)" << endl;
			cout << "3. Hard(25 mines)" << endl;
			int difficulty = inputControl(1, 3);
			switch (difficulty) {
			case 1:
				mines = easyMines;
				break;
			case 2:
				mines = mediumMines;
				break;
			case 3:
				mines = hardMines;
				break;
			}
			system("cls");
			break;
		}

		while (!gameOver && !won) {
			if (!firstMove) {
				auto current_time = steady_clock::now();
				int elapsed_now = duration_cast<seconds>(current_time - start_time).count() + time;
				cout << "Current Time: " << formatTimeStr(elapsed_now) << endl;
			}

			if (firstMove) {
				printGrid(visualGrid, firstMove, mines);
				while (true) {
					cout << "select the first cell(letter)" << endl;

					string letterInput;
					cin >> letterInput;
					cin.ignore(numeric_limits<streamsize>::max(), '\n');

					if (letterInput.length() != 1) {
						cout << "Insert a valid coordinate" << endl;
						continue;
					}
					cellC = letterInput[0];
					cellC = toupper(cellC);
					if (cellC != 'A' && cellC != 'B' && cellC != 'C' && cellC != 'D' && cellC != 'E' && cellC != 'F' && cellC != 'G' && cellC != 'H' && cellC != 'I' && cellC != 'J') {
						cout << "Insert a valid coordinate" << endl;
						continue;
					}
					break;
				}
				for (int k = 0;k < ROWS;k++) {
					if (cellC == coordinates[k]) {
						cellCI = k;
						break;
					}
				}
				cout << "select the first cell(number)" << endl;
				cellI = inputControl(1, 10);
				cellI--;

				addMines(logicGrid, cellCI, cellI, mines);
				firstMove = false;
				start_time = steady_clock::now();
				system("cls");
				gameOver = revealCell(logicGrid, visualGrid, cellCI, cellI);
				printGrid(visualGrid, firstMove, mines);
				saveGame(logicGrid, visualGrid, time);
			}
			else {
				cout << endl << "Add a flag or dig" << endl;
				cout << "1. dig" << endl << "2. flag" << endl;
				int decision = inputControl(1, 2);
				if (decision == 1) {
					while (true) {
						cout << endl << "select the cell(letter)" << endl;
						string letterInput;
						cin >> letterInput;
						cin.ignore(numeric_limits<streamsize>::max(), '\n');

						if (letterInput.length() != 1) {
							cout << "Insert a valid coordinate" << endl;
							continue;
						}
						cellC = letterInput[0];
						cellC = toupper(cellC);
						if (cellC != 'A' && cellC != 'B' && cellC != 'C' && cellC != 'D' && cellC != 'E' && cellC != 'F' && cellC != 'G' && cellC != 'H' && cellC != 'I' && cellC != 'J') {
							cout << "Insert a valid coordinate" << endl;
							continue;
						}
						break;
					}

					for (int k = 0;k < ROWS;k++) {
						if (cellC == coordinates[k]) {
							cellCI = k;
							break;
						}
					}
					cout << "select the cell(number)" << endl;
					cellI = inputControl(1, 10);
					cellI--;

					system("cls");
					gameOver = revealCell(logicGrid, visualGrid, cellCI, cellI, true);
					printGrid(visualGrid, firstMove, mines);

					if (gameOver) {
						system("cls");
						printFinalGrid(visualGrid, logicGrid);
						cout << endl << "Game over" << endl;
						saveGame(logicGrid, visualGrid, 0);
						return;
					}
					won = winControl(logicGrid, visualGrid, mines);

					if (won) {
						cout << endl << "You win" << endl;
						auto end_time = steady_clock::now();
						auto elapsed = duration_cast<seconds>(end_time - start_time).count();
						cout << "Time: " << formatTimeStr(elapsed) << endl;
						saveGame(logicGrid, visualGrid, 0);
						return;
					}
					int current_seconds = duration_cast<seconds>(steady_clock::now() - start_time).count() + time;
					saveGame(logicGrid, visualGrid, current_seconds);
				}
				else if (decision == 2) {
					bool occupied = true;
					while (occupied) {
						while (true) {
							cout << endl << "select the cell(letter)" << endl;
							string letterInput;
							cin >> letterInput;
							cin.ignore(numeric_limits<streamsize>::max(), '\n');

							if (letterInput.length() != 1) {
								cout << "Insert a valid coordinate" << endl;
								continue;
							}
							cellC = letterInput[0];
							cellC = toupper(cellC);
							if (cellC != 'A' && cellC != 'B' && cellC != 'C' && cellC != 'D' && cellC != 'E' && cellC != 'F' && cellC != 'G' && cellC != 'H' && cellC != 'I' && cellC != 'J') {
								cout << "Insert a valid coordinate" << endl;
								continue;
							}
							break;
						}

						for (int k = 0;k < ROWS;k++) {
							if (cellC == coordinates[k]) {
								cellCI = k;
								break;
							}
						}
						cout << "select the cell(number)" << endl;
						cellI = inputControl(1, 10);
						cellI--;

						occupied = addFlag(visualGrid, cellCI, cellI);
					}
					system("cls");
					printGrid(visualGrid, firstMove, mines);
					won = winControl(logicGrid, visualGrid, mines);

					if (won) {
						cout << endl << "You Win" << endl;
						auto end_time = steady_clock::now();
						auto elapsed = duration_cast<seconds>(end_time - start_time).count();
						cout << "Time: " << formatTimeStr(elapsed) << endl;
						saveGame(logicGrid, visualGrid, 0);
						return;
					}
					int current_seconds = duration_cast<seconds>(steady_clock::now() - start_time).count() + time;
					saveGame(logicGrid, visualGrid, current_seconds);
				}
			}

		}
	}
}

void saveTicOne(char g[3][3],int p) {
	ofstream file(TICONE);
	if (!file.is_open()) {
		cout << "Unable to save the file" << endl;
		return;
	}

	file << p <<";"<< endl;

	for (int i = 0;i < 3;i++) {
		for (int j = 0;j < 3;j++) {
			file << g[i][j] << ";";
		}
	}
	file << endl;
	file.close();
}

void saveTicTwo(string p1,string p2,char g[3][3],int p) {
	ofstream file(TICTWO);
	if (!file.is_open()) {
		cout << "Unable to save the file" << endl;
		return;
	}

	file << p <<";" << p1 << ";" << p2 << endl;
	for (int i = 0;i < 3; i++) {
		for (int j = 0;j < 3;j++) {
			file << g[i][j] << ";";
		}
	}
	file << endl;
	file.close();
}

bool loadTicOne(char g[3][3],int &p) {
	ifstream file(TICONE);
	if (!file.is_open() || file.peek() == ifstream::traits_type::eof()) {
		cout << "Unable to load the file" << endl;
		return false;
	}

	string line;
	if (getline(file, line)) {
		stringstream ss(line);
		string player;
		if (getline(ss, player, ';') && !player.empty()) {
			p = stoi(player);
		}		
	}

	if (getline(file, line)) {
		stringstream ss(line);
		string position;
		for (int i = 0;i < 3;i++) {
			for (int j = 0; j < 3;j++) {
				if (getline(ss, position, ';') && !position.empty()) {
					g[i][j] = position[0];
				}
			}
		}
	}
	file.close();
	return true;
}

bool loadTicTwo(string &p1,string &p2,char g[3][3],int &p) {
	ifstream file(TICTWO);
	if (!file.is_open() || file.peek() == ifstream::traits_type::eof()) {
		cout << "Unable to load the file" << endl;
		return false;
	}

	string line;
	if (getline(file, line)) {
		stringstream ss(line);
		string player;
		string player1;
		string player2;
		getline(ss, player, ';');
		p = stoi(player);
		getline(ss, player1, ';');
		p1 = player1;
		getline(ss, player2, ';');
		p2 = player2;
	}

	if (getline(file, line)) {
		stringstream ss(line);
		string position;
		for (int i = 0;i < 3;i++) {
			for (int j = 0;j < 3;j++) {
				if (getline(ss, position, ';') && !position.empty()) {
					g[i][j] = position[0];
				}
			}
		}
	}
	file.close();
	return true;
}

void ticGrid(char grid[3][3]) {
	cout << "-----------------" << endl;
	cout << "   TIC TAC TOE   " << endl;
	cout << "-----------------" << endl;
	for (int i = 0;i < 3;i++) {
		for (int j = 0;j < 3;j++){
			cout << "  ";
			if (grid[i][j] == '?') {
				cout << " ";
			}
			else {
				cout << grid[i][j];
			}
			cout << "  ";
			if(j < 2){
				cout << "|";
			}
		}
		cout << endl;
		if (i < 2) {
			cout << "-----+-----+-----";
		}
		cout << endl;
	}
}

void instructions() {
	system("cls");
	cout << "-----------------" << endl;
	cout << "   INSTRUCTIONS   " << endl;
	cout << "-----------------" << endl << endl;
	cout << "To select a cell" << endl;
	cout << "inesert a number from 1-9" << endl;
	cout << "Using this system" << endl<<endl;
	cout << "-----------------" << endl;
	cout << "  1  |  2  |  3  " << endl;
	cout << "-----+-----+-----" << endl;
	cout << "  4  |  5  |  6  " << endl;
	cout << "-----+-----+-----" << endl;
	cout << "  7  |  8  |  9  " << endl<<endl;
	cout << "(press enter to start)" << endl;
	cin.get();
	system("cls");
	return;
}

void ticGame(char grid[3][3], int player, string player1, string player2) {
	if (player == 1) {
		cout << player1 << "'s turn" << endl;
	}
	else if (player == 2) {
		cout << player2 << "'s turn" << endl;
	}
	while (true) {
		int position = inputControl(1, 9);
		if (player == 1) {
			switch (position) {
			case 1: {
				if (grid[0][0] != '?') {
					cout << "Cell already taken, choose another one" << endl;
					continue;
				}
				grid[0][0] = 'X';
				break;
			}
			case 2: {
				if (grid[0][1] != '?') {
					cout << "Cell already taken, choose another one" << endl;
					continue;
				}
				grid[0][1] = 'X';
				break;
			}
			case 3: {
				if (grid[0][2] != '?') {
					cout << "Cell already taken, choose another one" << endl;
					continue;
				}
				grid[0][2] = 'X';
				break;
			}
			case 4: {
				if (grid[1][0] != '?') {
					cout << "Cell already taken, choose another one" << endl;
					continue;
				}
				grid[1][0] = 'X';
				break;
			}
			case 5: {
				if (grid[1][1] != '?') {
					cout << "Cell already taken, choose another one" << endl;
					continue;
				}
				grid[1][1] = 'X';
				break;
			}
			case 6: {
				if (grid[1][2] != '?') {
					cout << "Cell already taken, choose another one" << endl;
					continue;
				}
				grid[1][2] = 'X';
				break;
			}
			case 7: {
				if (grid[2][0] != '?') {
					cout << "Cell already taken, choose another one" << endl;
					continue;
				}
				grid[2][0] = 'X';
				break;
			}
			case 8: {
				if (grid[2][1] != '?') {
					cout << "Cell already taken, choose another one" << endl;
					continue;
				}
				grid[2][1] = 'X';
				break;
			}
			case 9: {
				if (grid[2][2] != '?') {
					cout << "Cell already taken, choose another one" << endl;
					continue;
				}
				grid[2][2] = 'X';
				break;
			}
			}
		}
		else if (player == 2) {
			switch (position) {
			case 1: {
				if (grid[0][0] != '?') {
					cout << "Cell already taken, choose another one" << endl;
					continue;
				}
				grid[0][0] = 'O';
				break;
			}
			case 2: {
				if (grid[0][1] != '?') {
					cout << "Cell already taken, choose another one" << endl;
					continue;
				}
				grid[0][1] = 'O';
				break;
			}
			case 3: {
				if (grid[0][2] != '?') {
					cout << "Cell already taken, choose another one" << endl;
					continue;
				}
				grid[0][2] = 'O';
				break;
			}
			case 4: {
				if (grid[1][0] != '?') {
					cout << "Cell already taken, choose another one" << endl;
					continue;
				}
				grid[1][0] = 'O';
				break;
			}
			case 5: {
				if (grid[1][1] != '?') {
					cout << "Cell already taken, choose another one" << endl;
					continue;
				}
				grid[1][1] = 'O';
				break;
			}
			case 6: {
				if (grid[1][2] != '?') {
					cout << "Cell already taken, choose another one" << endl;
					continue;
				}
				grid[1][2] = 'O';
				break;
			}
			case 7: {
				if (grid[2][0] != '?') {
					cout << "Cell already taken, choose another one" << endl;
					continue;
				}
				grid[2][0] = 'O';
				break;
			}
			case 8: {
				if (grid[2][1] != '?') {
					cout << "Cell already taken, choose another one" << endl;
					continue;
				}
				grid[2][1] = 'O';
				break;
			}
			case 9: {
				if (grid[2][2] != '?') {
					cout << "Cell already taken, choose another one" << endl;
					continue;
				}
				grid[2][2] = 'O';
				break;
			}
			}
		}
		break;
	}

	return;
}

void ticGameBot(char grid[3][3], int player) {
	if (player == 1) {
		cout << "Your turn" << endl;
	}
	else if (player == 2) {
		cout << "bot's turn" << endl;
	}
	if (player == 1) {
		while (true) {
			int position = inputControl(1, 9);
			switch (position) {
			case 1: {
				if (grid[0][0] != '?') {
					cout << "Cell already taken, choose another one" << endl;
					continue;
				}
				grid[0][0] = 'X';
				return;
			}
			case 2: {
				if (grid[0][1] != '?') {
					cout << "Cell already taken, choose another one" << endl;
					continue;
				}
				grid[0][1] = 'X';
				return;
			}
			case 3: {
				if (grid[0][2] != '?') {
					cout << "Cell already taken, choose another one" << endl;
					continue;
				}
				grid[0][2] = 'X';
				return;
			}
			case 4: {
				if (grid[1][0] != '?') {
					cout << "Cell already taken, choose another one" << endl;
					continue;
				}
				grid[1][0] = 'X';
				return;
			}
			case 5: {
				if (grid[1][1] != '?') {
					cout << "Cell already taken, choose another one" << endl;
					continue;
				}
				grid[1][1] = 'X';
				return;
			}
			case 6: {
				if (grid[1][2] != '?') {
					cout << "Cell already taken, choose another one" << endl;
					continue;
				}
				grid[1][2] = 'X';
				return;
			}
			case 7: {
				if (grid[2][0] != '?') {
					cout << "Cell already taken, choose another one" << endl;
					continue;
				}
				grid[2][0] = 'X';
				return;
			}
			case 8: {
				if (grid[2][1] != '?') {
					cout << "Cell already taken, choose another one" << endl;
					continue;
				}
				grid[2][1] = 'X';
				return;
			}
			case 9: {
				if (grid[2][2] != '?') {
					cout << "Cell already taken, choose another one" << endl;
					continue;
				}
				grid[2][2] = 'X';
				return;
			}
			}
		}
	}
	else if(player == 2) {
		while (true) {
			int position = rand() % 9 + 1;
			switch (position) {
			case 1: {
				if (grid[0][0] != '?') {
					continue;
				}
				grid[0][0] = 'O';
				return;
			}
			case 2: {
				if (grid[0][1] != '?') {
					continue;
				}
				grid[0][1] = 'O';
				return;
			}
			case 3: {
				if (grid[0][2] != '?') {
					continue;
				}
				grid[0][2] = 'O';
				return;
			}
			case 4: {
				if (grid[1][0] != '?') {
					continue;
				}
				grid[1][0] = 'O';
				return;
			}
			case 5: {
				if (grid[1][1] != '?') {
					continue;
				}
				grid[1][1] = 'O';
				return;
			}
			case 6: {
				if (grid[1][2] != '?') {
					continue;
				}
				grid[1][2] = 'O';
				return;
			}
			case 7: {
				if (grid[2][0] != '?') {
					continue;
				}
				grid[2][0] = 'O';
				return;
			}
			case 8: {
				if (grid[2][1] != '?') {
					continue;
				}
				grid[2][1] = 'O';
				return;
			}
			case 9: {
				if (grid[2][2] != '?') {
					continue;
				}
				grid[2][2] = 'O';
				return;
			}
			}
		}
	}
}

bool ticWon(char grid[3][3], int player){
	bool won = false;
	if (player == 1) {
		if (grid[0][0] == 'X' && grid[0][1] == 'X' && grid[0][2] == 'X'){
			won = true;
			return won;
		}
		if (grid[1][0] == 'X' && grid[1][1] == 'X' && grid[1][2] == 'X'){
			won = true;
			return won;
		}
		if (grid[2][0] == 'X' && grid[2][1] == 'X' && grid[2][2] == 'X'){
			won = true;
			return won;
		}
		if (grid[0][0] == 'X' && grid[1][0] == 'X' && grid[2][0] == 'X'){
			won = true;
			return won;
		}
		if (grid[0][1] == 'X' && grid[1][1] == 'X' && grid[2][1] == 'X'){
			won = true;
			return won;
		}
		if (grid[0][2] == 'X' && grid[1][2] == 'X' && grid[2][2] == 'X'){
			won = true;
			return won;
		}
		if (grid[0][0] == 'X' && grid[1][1] == 'X' && grid[2][2] == 'X'){
			won = true;
			return won;
		}
		if (grid[0][2] == 'X' && grid[1][1] == 'X' && grid[2][0] == 'X'){
			won = true;
			return won;
		}
	}
	else if (player == 2) {
		if (grid[0][0] == 'O' && grid[0][1] == 'O' && grid[0][2] == 'O') {
			won = true;
			return won;
		}
		if (grid[1][0] == 'O' && grid[1][1] == 'O' && grid[1][2] == 'O') {
			won = true;
			return won;
		}
		if (grid[2][0] == 'O' && grid[2][1] == 'O' && grid[2][2] == 'O') {
			won = true;
			return won;
		}
		if (grid[0][0] == 'O' && grid[1][0] == 'O' && grid[2][0] == 'O') {
			won = true;
			return won;
		}
		if (grid[0][1] == 'O' && grid[1][1] == 'O' && grid[2][1] == 'O') {
			won = true;
			return won;
		}
		if (grid[0][2] == 'O' && grid[1][2] == 'O' && grid[2][2] == 'O') {
			won = true;
			return won;
		}
		if (grid[0][0] == 'O' && grid[1][1] == 'O' && grid[2][2] == 'O') {
			won = true;
			return won;
		}
		if (grid[0][2] == 'O' && grid[1][1] == 'O' && grid[2][0] == 'O') {
			won = true;
			return won;
		}
	}
	return won;
}

bool ticPar(char grid[3][3]) {
	if (grid[0][0] != '?' && grid[0][1] != '?' && grid[0][2] != '?' && grid[1][0] != '?' && grid[1][1] != '?' && grid[1][2] != '?' && grid[2][0] != '?' && grid[2][1] != '?' && grid[2][2] != '?') {
		cout << "It's a tie" << endl;
		return true;
	}
	else {
		return false;
	}
}

void ticTacToe() {
	char grid[3][3];
	for (int j = 0; j < 3; j++) {
		for (int i = 0; i < 3; i++) {
			grid[j][i] = '?';
		}
	}
	cout << "-----------------" << endl;
	cout << "   TIC TAC TOE   " << endl;
	cout << "-----------------" << endl;
	cout << "1. One player    " << endl;
	cout << "2. Two players   " << endl;
	cout << "3. exit" << endl;
	int mode = inputControl(1, 3);
	switch (mode) {
	case 1: {
		system("cls");
		cout << "1. New game" << endl;
		cout << "2. Load game" << endl;
		int load = inputControl(1, 2);
		if (load == 1) {
			bool won = false;
			bool full = false;
			instructions();
			int player = 1;
			while (!full) {
				ticGrid(grid);
				ticGameBot(grid, player);
				won = ticWon(grid, player);
				if (won) {
					system("cls");
					if (player == 1) {
						cout << endl << "You win!" << endl << endl;
					}
					else if (player == 2) {
						cout << endl << "The bot won" << endl << endl;
					}
					ofstream(TICONE, ios::trunc).close();
					break;
				}
				system("cls");
				full = ticPar(grid);
				if (full) {
					ofstream(TICONE, ios::trunc).close();
					break;
				}
				if (player == 1) {
					player = 2;
				}
				else if (player == 2) {
					ticGrid(grid);
					cout << endl << endl << "(press enter to continue)" << endl;
					cin.get();
					system("cls");
					player = 1;
				}
				saveTicOne(grid, player);
				system("cls");

			}
			ticGrid(grid);
			cout << endl << "(Press enter to exit)" << endl;
			cin.get();
			system("cls");
			return;
		}
		else if (load == 2) {
			bool won = false;
			bool full = false;
			int player = 1;
			if (!loadTicOne(grid, player)) {
				cout << "(press enter to exit)" << endl;
				cin.get();
				system("cls");
				return;
			}
			while (!full) {
				ticGrid(grid);
				ticGameBot(grid, player);
				won = ticWon(grid, player);
				if (won) {
					system("cls");
					if (player == 1) {
						cout << endl << "You win!" << endl << endl;
					}
					else if (player == 2) {
						cout << endl << "The bot won" << endl << endl;
					}
					ofstream(TICONE, ios::trunc).close();
					break;
				}
				system("cls");
				full = ticPar(grid);
				if (full) {
					ofstream(TICONE, ios::trunc).close();
					break;
				}
				if (player == 1) {
					player = 2;
				}
				else if (player == 2) {
					ticGrid(grid);
					cout << endl << endl << "(press enter to continue)" << endl;
					cin.get();
					system("cls");
					player = 1;
				}
				saveTicOne(grid, player);
				system("cls");

			}
			ticGrid(grid);
			cout << endl << "(Press enter to exit)" << endl;
			cin.get();
			system("cls");
			return;
		}
	}
	case 2: {
		system("cls");
		cout << "1. New game" << endl;
		cout << "2. Load game" << endl;
		cout << "3. exit" << endl;
		int load = inputControl(1, 2);
		if (load == 3) {
			return;
		}
		else if (load == 1) {
			system("cls");
			string player1;
			string player2;
			bool won = false;
			bool full = false;
			cout << "Enter player 1 name: ";
			getline(cin, player1);
			cout << "Enter player 2 name: ";
			getline(cin, player2);
			instructions();
			int player = 1; //1 player one, 2 player two
			while (!full) {
				ticGrid(grid);
				ticGame(grid, player, player1, player2);
				won = ticWon(grid, player);
				system("cls");
				if (won) {
					if (player == 1) {
						cout << endl << player1 << " won!!!" << endl << endl;
					}
					else if (player == 2) {
						cout << endl << player2 << " won!!!" << endl << endl;
					}
					ofstream(TICTWO, ios::trunc).close();
					break;
				}
				if (player == 1) {
					player = 2;
				}
				else if (player == 2) {
					player = 1;
				}
				full = ticPar(grid);
				if (full) {
					ofstream(TICTWO, ios::trunc).close();
					break;
				}
				saveTicTwo(player1, player2, grid, player);
			}
			ticGrid(grid);
			cout << endl << "(Press enter to exit)" << endl;
			cin.get();
			system("cls");
			return;
		}
		else if (load == 2) {
			system("cls");
			string player1;
			string player2;
			bool won = false;
			bool full = false;
			int player = 1;
			if (!loadTicTwo(player1, player2, grid, player)) {
				cout << "(Press enter to exit)" << endl;
				cin.get();
				system("cls");
				return;
			}
			while (!full) {
				ticGrid(grid);
				ticGame(grid, player, player1, player2);
				won = ticWon(grid, player);
				system("cls");
				if (won) {
					if (player == 1) {
						cout << endl << player1 << " won!!!" << endl << endl;
					}
					else if (player == 2) {
						cout << endl << player2 << " won!!!" << endl << endl;
					}
					ofstream(TICTWO, ios::trunc).close();
					break;
				}
				if (player == 1) {
					player = 2;
				}
				else if (player == 2) {
					player = 1;
				}
				full = ticPar(grid);
				if(full) {
					ofstream(TICTWO, ios::trunc).close();
					break;
				}
				saveTicTwo(player1, player2, grid, player);
			}
			ticGrid(grid);
			cout << endl << "(Press enter to exit)" << endl;
			cin.get();
			system("cls");
			return;
		}
	}
	case 3: {
		return;
	}
	}
}

void saveSodu(int grid[9][9],int complete[9][9], bool stay[9][9],int hints) {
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
			file << complete[i][j]<<";";
		}
	}
	file << endl;
	file << hints<<";";
	file << endl;
	file.close();
}

bool loadSodu(int grid[9][9],int complete[9][9],bool stay[9][9],int &hints) {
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

	if(getline(file,line)){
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
			cout <<" "<< letters[pos];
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

void soduGrid(int grid[9][9],bool stay[9][9]) {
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

void soduDelete(int grid[9][9],bool stay[9][9], int difficulty) {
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

void soduPlay(int grid[9][9],int complete[9][9],bool stay[9][9],int &hints) {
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
		
		if(option == 3){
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
		bool open = loadSodu(grid,complete, stay,hints);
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
		soduGenerate(grid,complete);
		soduInstructions();

		switch (difficulty) {
		case 1: {
			soduDelete(grid, stay, 1);
			system("cls");
			soduGrid(grid, stay);
			cout <<endl<< "Hints: " << hints <<endl<< endl;
			while (!win) {
				soduPlay(grid,complete, stay,hints);
				system("cls");
				soduGrid(grid, stay);
				cout << "Hints: " << hints << endl;
				win = soduWin(grid);
				saveSodu(grid,complete, stay,hints);
			}
			cout << "YOU WIN!!!" << endl;
			ofstream(SUDOKU, ios::trunc).close();
			cout << endl<<"(Press enter to exit)"<<endl;
			cin.get();
			break;
		}
		case 2: {
			soduDelete(grid, stay, 2);
			system("cls");
			soduGrid(grid, stay);
			cout <<endl<< "Hints: " << hints <<endl<< endl;
			while (!win) {
				soduPlay(grid,complete, stay,hints);
				system("cls");
				soduGrid(grid, stay);
				cout << "Hints: " << hints << endl;
				win = soduWin(grid);
				saveSodu(grid,complete, stay,hints);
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
			cout <<endl<< "Hints: " << hints <<endl<< endl;
			while (!win) {
				soduPlay(grid,complete, stay,hints);
				system("cls");
				soduGrid(grid, stay);
				cout << "Hints: " << hints << endl;
				win = soduWin(grid);
				saveSodu(grid,complete, stay,hints);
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
		cout <<endl<< "Hints: " << hints<<endl << endl;
		while (!win) {
			soduPlay(grid,complete, stay,hints);
			system("cls");
			soduGrid(grid, stay);
			cout << "Hints: " << hints << endl;
			win = soduWin(grid);
			saveSodu(grid,complete, stay,hints);
		}
		cout << "YOU WIN!!!" << endl;
		ofstream(SUDOKU, ios::trunc).close();
		cout << endl << "(Press enter to exit)" << endl;
		cin.get();
	}
	return;
}

int main() {
	srand(time(0));
	bool end = false;
	while (!end) {
		cout << "-----------------" << endl;
		cout << "   RETRO GAMES   " << endl;
		cout << "-----------------" << endl;
		cout << "1. minesweeper" << endl;
		cout << "2. tic tac toe" << endl;
		cout << "3. sudoku     " << endl;
		cout << "4. exit       " << endl;
		int game = inputControl(1, 4);
		switch (game) {
		case 1: {
			system("cls");
			minesweeper();
			break;
		}
		case 2: {
			system("cls");
			ticTacToe();
			break;
		}
		case 3: {
			system("cls");
			sudoku();
			break;
		}
		case 4: {
			cout <<endl <<  "Thanks for playing!" << endl;
			cout << "(press enter to exit)" << endl;
			cin.get();
			end = true;
			break;
		}
		}
	}
	return 0;
}