#include "programs.h"
#include "games.h"
#include <iostream>
#include <cstdlib>
#include <ctime>

using namespace std;

int main() {
	srand(time(0));
	bool end = false;
	while (!end) {
		system("cls");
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