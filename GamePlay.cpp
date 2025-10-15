//
// Created by LENOVO on 10/10/2025.
//

#include "GamePlay.h"
using namespace std;
void MoveRight(GameStatus &gameStatus) {
    if (gameStatus.x < gameStatus.board[BOARD_SIZE - 1][BOARD_SIZE - 1].x) {
        gameStatus.x += 4;
        gotoXY(gameStatus.x, gameStatus.y);
    }
}

void MoveLeft(GameStatus &gameStatus) {
    if (gameStatus.x > gameStatus.board[0][0].x) {
        gameStatus.x -= 4;
        gotoXY(gameStatus.x, gameStatus.y);
    }
}

void MoveDown(GameStatus &gameStatus) {
    if (gameStatus.y < gameStatus.board[BOARD_SIZE - 1][BOARD_SIZE - 1].y) {
        gameStatus.y += 2;
        gotoXY(gameStatus.x, gameStatus.y);
    }
}

void MoveUp(GameStatus &gameStatus) {
    if (gameStatus.y > gameStatus.board[0][0].y) {
        gameStatus.y -= 2;
        gotoXY(gameStatus.x, gameStatus.y);
    }
}


void GameLoop(GameStatus &gameStatus) {
    bool stopGetch = false;
    while (true) {
        // Lấy giá trị từ bàn phím
        if (!stopGetch) gameStatus.command = _getch();

        if (gameStatus.command == 27) { // Nếu nhấn ESC
            system("cls");
            cout << "Ban co muon luu game khong? (Y/N) hoac nhan 'B' de quay lai game:  ";
           
            bool waitingForInput = true;
            while (waitingForInput) {
                char choice;
                cin >> choice;
                if (choice == 'Y' || choice == 'y') {
                    char filename[100];
                    std::cout << "Nhap tap tin muon luu tro choi! " << '\n';
                    std::cin >> filename;
                    SaveGame(filename, gameStatus);
                    cout << "Da luu game!";
                    return;
                }
                else if (choice == 'N' || choice == 'n') return;
                else if (choice == 'B' || choice == 'b') {
                    waitingForInput = false;//quay lai game
                    drawBoard(gameStatus);
                    drawPieces(gameStatus);
                    GameLoop(gameStatus);
                }
                else cout << "Vui long nhap lai!\n";
            }
        }


        bool validEnter = true;

        // Xử lý di chuyển bằng phím W, A, S, D
        if (gameStatus.command == 224) { // Mã đầu tiên của phím mũi tên
            gameStatus.command = _getch(); // Nhận mã phím mũi tên
            switch (gameStatus.command) {
            case 72:  // Mũi tên lên
                MoveUp(gameStatus); // Di chuyển lên
                break;
            case 80:  // Mũi tên xuống
                MoveDown(gameStatus); // Di chuyển xuống
                break;
            case 75:  // Mũi tên trái
                MoveLeft(gameStatus);
                break;
            case 77:
                MoveRight(gameStatus);
                break;
            }
        }
        else if (gameStatus.command == 'a' || gameStatus.command == 'A') MoveLeft(gameStatus);
        else if (gameStatus.command == 'w' || gameStatus.command == 'W') MoveUp(gameStatus);
        else if (gameStatus.command == 's' || gameStatus.command == 'S') MoveDown(gameStatus);
        else if (gameStatus.command == 'd' || gameStatus.command == 'D') MoveRight(gameStatus);
        else if (gameStatus.command == 13) { //Enter
            switch (CheckBoard(gameStatus)) {
            case -1:
				deleteX(17,0);
				printO(17, 0);
                gotoXY(gameStatus.x, gameStatus.y);
                cout << "X";
                break;
            case 1:
				deleteO(17, 0);
				printX(17, 0);
                gotoXY(gameStatus.x, gameStatus.y);
                cout << "O";
                break;
            case 0:
                validEnter = false;
                break;
            }

            if (validEnter) {
                int result = ProcessFinish(TestBoard(gameStatus), gameStatus);
                if (result != 2) {
                    hideCursor();
                    stopGetch = true;
                }
                validEnter = true;
            }
        }

        else if (gameStatus.command == 'T' || gameStatus.command == 't') {
            char filename[100];
            gotoXY(0, BOARD_SIZE * 2 + 2);
            std::cout << "Nhap tap tin muon luu tro choi! " << '\n';
            std::cin >> filename;
            SaveGame(filename, gameStatus);
            cout << "Luu game thanh cong!\n";
            return;
        }
    }
}
