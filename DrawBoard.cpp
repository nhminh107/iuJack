//
// Created by LENOVO on 10/10/2025.
//

#include "DrawBoard.h"
using namespace std;


void drawBoard(GameStatus gameStatus) {
    hideCursor();
    Sleep(100);
    system("cls");
    unhideCursor();

    gotoXY(LEFT, TOP);
    cout << char(201); // Góc trên trái
    for (int j = 0; j < BOARD_SIZE; j++) {
        cout << string(4 - 1, char(205)); // Vẽ đường ngang
        if (j < BOARD_SIZE - 1) cout << char(203); // Đường nối giữa các ô
    }
    cout << char(187); // Góc trên phải
    cout << endl;

    // Vẽ các hàng giữa
    for (int i = 0; i < BOARD_SIZE; i++) {
        gotoXY(LEFT, TOP + i * 2 + 1); // Di chuyển đến hàng
        for (int j = 0; j < BOARD_SIZE; j++) {
            cout << char(186); // Cột trái
            cout << string(4 - 1, ' '); // Vẽ khoảng trống cho ô
        }
        cout << char(186); // Cột phải
        cout << endl;

        // Vẽ đường nối giữa các hàng
        if (i < BOARD_SIZE - 1) {
            gotoXY(LEFT, TOP + i * 2 + 2);
            cout << char(204); // Góc dưới trái
            for (int j = 0; j < BOARD_SIZE; j++) {
                cout << string(4 - 1, char(205)); // Vẽ đường ngang
                if (j < BOARD_SIZE - 1) cout << char(206); // Đường nối giữa các ô
            }
            cout << char(185); // Góc dưới phải
            cout << endl;
        }
    }

    // Vẽ dòng cuối cùng
    gotoXY(LEFT, TOP + BOARD_SIZE * 2);
    cout << char(200); // Góc dưới trái
    for (int j = 0; j < BOARD_SIZE; j++) {
        cout << string(4 - 1, char(205)); // Vẽ đường ngang
        if (j < BOARD_SIZE - 1) cout << char(202); // Đường nối giữa các ô
    }
    cout << char(188); // Góc dưới phải
    cout << endl;


    int offsetX = 17;
    int offsetY = 0;
    printX(offsetX, offsetY);
    int x = 0;
    int y = 1;
    int width = 34;  // Chiều rộng của khung
    int height = 23; // Chiều cao của khung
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

    // Vẽ khung bên phải
    int z = 85;
    int t = 1;
    int width2 = 33;  // Chiều rộng của khung
    int height2 = 23; // Chiều cao của khung

    gotoXY(z, t);
    cout << char(213);  // Góc trên bên trái
    for (int i = 0; i < width2; i++) {
        cout << char(205);  // Đường ngang
    }
    cout << char(184) << endl;  // Góc trên bên phải

    for (int i = 0; i < height2; i++) {
        gotoXY(z, t + 1 + i);
        cout << char(179);  // Đường dọc bên trái
        gotoXY(z + width2 + 1, t + 1 + i);  // Cập nhật tọa độ cho đường dọc bên phải
        cout << char(179);  // Đường dọc bên phải
    }

    gotoXY(z, t + height2 + 1);  // Cập nhật tọa độ cho góc dưới bên trái
    cout << char(212);  // Góc dưới bên trái
    for (int i = 0; i < width2; i++) {
        cout << char(205);  // Đường ngang dưới
    }
    cout << char(190);  // Góc dưới bên phải
    gotoXY(gameStatus.x, gameStatus.y);
}


void printX(int offsetX, int offsetY) {
    gotoXY(offsetX - 2, 4 + offsetY); // Đặt vị trí con trỏ cho chữ X
    cout << char(219) << char(219) << "    " << char(219) << char(219) << endl;
    gotoXY(offsetX - 2, 5 + offsetY);
    cout << " " << char(219) << char(219) << "  " << char(219) << char(219) << endl;
    gotoXY(offsetX - 2, 6 + offsetY);
    cout << "   " << char(219) << char(219) << endl;
    gotoXY(offsetX - 2, 7 + offsetY);
    cout << " " << char(219) << char(219) << "  " << char(219) << char(219) << endl;
    gotoXY(offsetX - 2, 8 + offsetY);
    cout << char(219) << char(219) << "    " << char(219) << char(219) << endl;
}

void deleteX(int offsetX, int offsetY) {
    gotoXY(offsetX - 2, 4 + offsetY); // Đặt vị trí con trỏ cho chữ X
    cout << "        " << endl;
    gotoXY(offsetX - 2, 5 + offsetY);
    cout << "       " << endl;
    gotoXY(offsetX - 2, 6 + offsetY);
    cout << "     " << endl;
    gotoXY(offsetX - 2, 7 + offsetY);
    cout << "       " << endl;
    gotoXY(offsetX - 2, 8 + offsetY);
    cout << "        " << endl;
}

void printO(int offsetX, int offsetY) {
    gotoXY(80 + offsetX, 4 + offsetY); // Đặt vị trí con trỏ cho chữ O
    cout << "   " << char(219) << char(219) << char(219) << char(219) << char(219) << char(219) << endl;
    gotoXY(80 + offsetX, 5 + offsetY);
    cout << " " << char(219) << char(219) << "      " << char(219) << char(219) << endl;
    gotoXY(80 + offsetX, 6 + offsetY);
    cout << char(219) << char(219) << "        " << char(219) << char(219) << endl;
    gotoXY(80 + offsetX, 7 + offsetY);
    cout << " " << char(219) << char(219) << "      " << char(219) << char(219) << endl;
    gotoXY(80 + offsetX, 8 + offsetY);
    cout << "   " << char(219) << char(219) << char(219) << char(219) << char(219) << char(219) << endl;
}

void deleteO(int offsetX, int offsetY) {
    gotoXY(80 + offsetX, 4 + offsetY); // Đặt vị trí con trỏ cho chữ O
    cout << "         " << endl;
    gotoXY(80 + offsetX, 5 + offsetY);
    cout << "           " << endl;
    gotoXY(80 + offsetX, 6 + offsetY);
    cout << "            " << endl;
    gotoXY(80 + offsetX, 7 + offsetY);
    cout << "           " << endl;
    gotoXY(80 + offsetX, 8 + offsetY);
    cout << "         " << endl;
}