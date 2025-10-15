#include "SaveLoad.h"


void SaveGame(const char* filename, const GameStatus& gamestatus) {
	std::ofstream fOut(filename);
	if (!fOut) {
		std::cout << "Luu game that bai! " << '\n';
		std::cout << "Nhan phim bat ky de tiep tuc...";
		(void)_getch();
		return;
	}

	fOut << gamestatus.turn << '\n';
	for (int i = 0; i < BOARD_SIZE; i++) {
		for (int j = 0; j < BOARD_SIZE; j++) {
			int val = gamestatus.board[i][j].c;
			char c;
			if (val == 0) c = '.';
			else if (val == -1) c = 'X';
			else  c = 'O';
			fOut << c << " ";
		}
		fOut << '\n';
	}

	fOut.close();
}


void drawPieces(const GameStatus& gameStatus) {
	
	for (int i = 0; i < BOARD_SIZE; i++) {
		for (int j = 0; j < BOARD_SIZE; j++) {
			
			int cellX = LEFT + 2 + j * 4;
			int cellY = TOP + 1 + i * 2;
			gotoXY(cellX, cellY);

			if (gameStatus.board[i][j].c == -1) std::cout << "X";
			else if (gameStatus.board[i][j].c == 1) std::cout << "O";
		}
	}
	gotoXY(gameStatus.x, gameStatus.y);
}



bool LoadGame(const char* filename, GameStatus& gamestatus) {
	std::ifstream fIn(filename);
	if (!fIn) {
		std::cout << "Mo file that bai hoac khong ton tai du lieu game " << '\n';
		std::cout << "Nhan phim bat ky de tiep tuc...";
		(void)_getch();
		return false;
	}

	fIn >> gamestatus.turn;
	for (int i = 0; i < BOARD_SIZE; i++) {
		for (int j = 0; j < BOARD_SIZE; j++) {
			char c;
			fIn >> c;
			if (c == '.') gamestatus.board[i][j].c = 0;
			else if (c == 'X') gamestatus.board[i][j].c = -1;
			else if (c == 'O') gamestatus.board[i][j].c = 1;
		}
	}

	fIn.close();
	return true;
}