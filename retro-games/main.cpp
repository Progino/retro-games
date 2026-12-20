#include "programs.h"
#include "games.h"
#include <iostream>
#include <cstdlib>
#include <ctime>
#include <vector>
#include <string>

using namespace std;

int main() {
	system("");
	srand(time(0));
	bool end = false;
	while (!end) {
		vector <string> s = { "Minesweeper", "Tic tac toe", "Sudoku","Battleship", "Exit"};
		int game = menu(s,"RETRO GAMES");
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
			system("cls");
			battleship();
			break;
		}
		case 5: {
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