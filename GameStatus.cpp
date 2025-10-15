//
// Created by LENOVO on 10/12/2025.
//
#include "GameStatus.h"
#include <utility>
using namespace std;
int TestBoard(const GameStatus &gameStatus) {
    if (gameStatus.filledPlaces == BOARD_SIZE * BOARD_SIZE) return 0; //full slots

    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j <= BOARD_SIZE - 5; j++) {
            if (gameStatus.board[i][j].c != 0 &&
                gameStatus.board[i][j].c == gameStatus.board[i][j + 1].c &&
                gameStatus.board[i][j].c == gameStatus.board[i][j + 2].c &&
                gameStatus.board[i][j].c == gameStatus.board[i][j + 3].c &&
                gameStatus.board[i][j].c == gameStatus.board[i][j + 4].c) {
                return (gameStatus.board[i][j].c == -1) ? -1 : 1;
            }
        }
    }

    // Kiểm tra hàng dọc
    for (int j = 0; j < BOARD_SIZE; j++) {
        for (int i = 0; i <= BOARD_SIZE - 5; i++) {
            if (gameStatus.board[i][j].c != 0 &&
                gameStatus.board[i][j].c == gameStatus.board[i + 1][j].c &&
                gameStatus.board[i][j].c == gameStatus.board[i + 2][j].c &&
                gameStatus.board[i][j].c == gameStatus.board[i + 3][j].c &&
                gameStatus.board[i][j].c == gameStatus.board[i + 4][j].c) {
                return (gameStatus.board[i][j].c == -1) ? -1 : 1;
            }
        }
    }

    // Kiểm tra đường chéo từ trái lên phải
    for (int i = 0; i <= BOARD_SIZE - 5; i++) {
        for (int j = 0; j <= BOARD_SIZE - 5; j++) {
            if (gameStatus.board[i][j].c != 0 &&
                gameStatus.board[i][j].c == gameStatus.board[i + 1][j + 1].c &&
                gameStatus.board[i][j].c == gameStatus.board[i + 2][j + 2].c &&
                gameStatus.board[i][j].c == gameStatus.board[i + 3][j + 3].c &&
                gameStatus.board[i][j].c == gameStatus.board[i + 4][j + 4].c) {
                return (gameStatus.board[i][j].c == -1) ? -1 : 1; // -1 nghĩa là lượt true thắng
            }
        }
    }

    // Kiểm tra đường chéo từ phải lên trái
    for (int i = 0; i <= BOARD_SIZE - 5; i++) {
        for (int j = 4; j < BOARD_SIZE; j++) {
            if (gameStatus.board[i][j].c != 0 &&
                gameStatus.board[i][j].c == gameStatus.board[i + 1][j - 1].c &&
                gameStatus.board[i][j].c == gameStatus.board[i + 2][j - 2].c &&
                gameStatus.board[i][j].c == gameStatus.board[i + 3][j - 3].c &&
                gameStatus.board[i][j].c == gameStatus.board[i + 4][j - 4].c) {
                return (gameStatus.board[i][j].c == -1) ? -1 : 1; // -1 nghĩa là lượt true thắng
            }
        }
    }
    return 2;
}

int CheckBoard(GameStatus &gameStatus) {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            // Kiểm tra tọa độ ô và xem ô có trống hay không
            if (gameStatus.board[i][j].x == gameStatus.x && gameStatus.board[i][j].y == gameStatus.y && gameStatus.board[i][j].c == 0) {
                // Cập nhật giá trị của ô tùy thuộc vào lượt chơi
                if (gameStatus.turn) {
                    gameStatus.board[i][j].c = -1; // X đánh (c = -1)
                }
                else {
                    gameStatus.board[i][j].c = 1; // O đánh (c = 1)
                }

                // Trả về giá trị của ô đã được đánh (X: -1, O: 1)
                return gameStatus.board[i][j].c;
            }
        }
    }
    return 0; // Trả về 0 nếu không có ô nào hợp lệ để đánh
}

void ResetData(GameStatus &gameStatus) {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            gameStatus.board[i][j].x = 4 * j + LEFT + 2; // Hoành độ màn hình bàn cờ
            gameStatus.board[i][j].y = 2 * i + TOP + 1; // Tung độ màn hình bàn cờ
            gameStatus.board[i][j].c = 0; // 0 nghĩa là chưa ai đánh dấu
        }
    }
    gameStatus.turn = true; // Lượt người thứ nhất
    gameStatus.command = -1; // Chưa có lệnh nào được nhập
    gameStatus.x = gameStatus.board[0][0].x; // Tọa độ hiện tại
    gameStatus.y = gameStatus.board[0][0].y; // Tọa độ hiện tại
    gameStatus.filledPlaces = 0;
}