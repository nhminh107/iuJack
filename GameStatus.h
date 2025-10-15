// Created by LENOVO on 10/12/2025.
//

#ifndef GAMESTATUS_H
#define GAMESTATUS_H

#define BOARD_SIZE 12 // Kích thước ma trận bàn cờ
#define LEFT 36
#define TOP 1

struct Point {
    int x, y, c;
    int color;
};

struct GameStatus {
    Point board[BOARD_SIZE][BOARD_SIZE];
    int turn;
    int command;
    int x, y;
    int filledPlaces;
};

int TestBoard(const GameStatus& gameStatus);
int CheckBoard(GameStatus& gameStatus);
void ResetData(GameStatus& gameStatus);

#endif //GAMESTATUS_H
