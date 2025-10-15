//
// Created by LENOVO on 10/12/2025.
//

#include "FinishProcess.h"

int ProcessFinish(int pWhoWin, GameStatus &gameStatus) {
    switch (pWhoWin) {
        case -1:
            Sleep(1500);
            system("cls");
            PXWIN();
            break;
        case 1:
            Sleep(1500);
            system("cls");
            POWIN();
            break;
        case 0:
            Sleep(1500);
            system("cls");
            DRAW();
            break;
        case 2:
            gameStatus.turn = !gameStatus.turn; // Đổi lượt nếu không có gì xảy ra
            gameStatus.filledPlaces++;
            break;
    }
    gotoXY(gameStatus.x, gameStatus.y);
    return pWhoWin;
}

void PXWIN() {
    hideCursor();
    int x = 0;
    int y = 1;
    int width = 34 + BOARD_SIZE + 34 + 34 + 4;  // Chiều rộng của khung
    int height = 27; // Chiều cao của khung
    gotoXY(width / 2 - 1, height / 2);
    cout << "X WIN";
    gotoXY(x, y);
    cout << char(213);  // Góc trên bên trái
    for (int i = 0; i < width; i++) {
        cout << char(205);  // Đường ngang
    }
    cout << char(184) << endl;  // Góc trên bên phải
    for (int i = 0; i < height; i++) {
        gotoXY(x, y + 1 + i);
        cout << char(179);  // Đường dọc bên trái
        gotoXY(x + width + 1, y + 1 + i);  // Cập nhật tọa độ cho đường dọc bên phải
        cout << char(179);  // Đường dọc bên phải
    }
    gotoXY(x, y + height + 1);  // Cập nhật tọa độ cho góc dưới bên trái
    cout << char(212);  // Góc dưới bên trái
    for (int i = 0; i < width; i++) {
        cout << char(205);  // Đường ngang dưới
    }
    cout << char(190);  // Góc dưới bên phải

}

void POWIN() {
    hideCursor();
    int x = 0;
    int y = 1;
    int width = 34 + BOARD_SIZE + 34 + 34 + 4;  // Chiều rộng của khung
    int height = 27; // Chiều cao của khung
    gotoXY(width / 2 - 1, height / 2);
    cout << "O WIN";
    gotoXY(x, y);
    cout << char(213);  // Góc trên bên trái
    for (int i = 0; i < width; i++) {
        cout << char(205);  // Đường ngang
    }
    cout << char(184) << endl;  // Góc trên bên phải
    for (int i = 0; i < height; i++) {
        gotoXY(x, y + 1 + i);
        cout << char(179);  // Đường dọc bên trái
        gotoXY(x + width + 1, y + 1 + i);  // Cập nhật tọa độ cho đường dọc bên phải
        cout << char(179);  // Đường dọc bên phải
    }
    gotoXY(x, y + height + 1);  // Cập nhật tọa độ cho góc dưới bên trái
    cout << char(212);  // Góc dưới bên trái
    for (int i = 0; i < width; i++) {
        cout << char(205);  // Đường ngang dưới
    }
    cout << char(190);  // Góc dưới bên phải

}

void DRAW() {
    hideCursor();
    int x = 0;
    int y = 1;
    int width = 34 + BOARD_SIZE + 34 + 34 + 4;  // Chiều rộng của khung
    int height = 27; // Chiều cao của khung
    gotoXY(width / 2 - 1, height / 2);
    cout << "DRAW";
    gotoXY(x, y);
    cout << char(213);  // Góc trên bên trái
    for (int i = 0; i < width; i++) {
        cout << char(205);  // Đường ngang
    }
    cout << char(184) << endl;  // Góc trên bên phải
    for (int i = 0; i < height; i++) {
        gotoXY(x, y + 1 + i);
        cout << char(179);  // Đường dọc bên trái
        gotoXY(x + width + 1, y + 1 + i);  // Cập nhật tọa độ cho đường dọc bên phải
        cout << char(179);  // Đường dọc bên phải
    }
    gotoXY(x, y + height + 1);  // Cập nhật tọa độ cho góc dưới bên trái
    cout << char(212);  // Góc dưới bên trái
    for (int i = 0; i < width; i++) {
        cout << char(205);  // Đường ngang dưới
    }
    cout << char(190);  // Góc dưới bên phải

}