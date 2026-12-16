#include "programs.h"
#include "games.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <cstdlib>
#include <string>
using namespace std;

const string TICONE = "ticTacToeOne.txt";
const string TICTWO = "ticTacToeTwo.txt";

void saveTicOne(char g[3][3], int p) {
	ofstream file(TICONE);
	if (!file.is_open()) {
		cout << "Unable to save the file" << endl;
		return;
	}

	file << p << ";" << endl;

	for (int i = 0;i < 3;i++) {
		for (int j = 0;j < 3;j++) {
			file << g[i][j] << ";";
		}
	}
	file << endl;
	file.close();
}

void saveTicTwo(string p1, string p2, char g[3][3], int p) {
	ofstream file(TICTWO);
	if (!file.is_open()) {
		cout << "Unable to save the file" << endl;
		return;
	}

	file << p << ";" << p1 << ";" << p2 << endl;
	for (int i = 0;i < 3; i++) {
		for (int j = 0;j < 3;j++) {
			file << g[i][j] << ";";
		}
	}
	file << endl;
	file.close();
}

bool loadTicOne(char g[3][3], int& p) {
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

bool loadTicTwo(string& p1, string& p2, char g[3][3], int& p) {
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
		for (int j = 0;j < 3;j++) {
			cout << "  ";
			if (grid[i][j] == '?') {
				cout << " ";
			}
			else {
				cout << grid[i][j];
			}
			cout << "  ";
			if (j < 2) {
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
	cout << "Using this system" << endl << endl;
	cout << "-----------------" << endl;
	cout << "  1  |  2  |  3  " << endl;
	cout << "-----+-----+-----" << endl;
	cout << "  4  |  5  |  6  " << endl;
	cout << "-----+-----+-----" << endl;
	cout << "  7  |  8  |  9  " << endl << endl;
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
	else if (player == 2) {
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

bool ticWon(char grid[3][3], int player) {
	bool won = false;
	if (player == 1) {
		if (grid[0][0] == 'X' && grid[0][1] == 'X' && grid[0][2] == 'X') {
			won = true;
			return won;
		}
		if (grid[1][0] == 'X' && grid[1][1] == 'X' && grid[1][2] == 'X') {
			won = true;
			return won;
		}
		if (grid[2][0] == 'X' && grid[2][1] == 'X' && grid[2][2] == 'X') {
			won = true;
			return won;
		}
		if (grid[0][0] == 'X' && grid[1][0] == 'X' && grid[2][0] == 'X') {
			won = true;
			return won;
		}
		if (grid[0][1] == 'X' && grid[1][1] == 'X' && grid[2][1] == 'X') {
			won = true;
			return won;
		}
		if (grid[0][2] == 'X' && grid[1][2] == 'X' && grid[2][2] == 'X') {
			won = true;
			return won;
		}
		if (grid[0][0] == 'X' && grid[1][1] == 'X' && grid[2][2] == 'X') {
			won = true;
			return won;
		}
		if (grid[0][2] == 'X' && grid[1][1] == 'X' && grid[2][0] == 'X') {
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
	}
	case 3: {
		return;
	}
	}
}