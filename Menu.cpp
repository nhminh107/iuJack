#include "Menu.h"
#include "GameStatus.h"
#include "ConsoleControl.h"
#include "DrawBoard.h"
#include "GamePlay.h"
#include <cstdlib>
#include <windows.h>
#include <mmsystem.h> 
#include <string>
#include <ctime>

// Struct để lưu thông tin mỗi ký tự trên khung
struct BorderChar {
    char ch;
    int color;
};

// Hàm lấy màu tại vị trí trên chu vi
int getColorAtPosition(int pos, int wavePosition, int perimeter, int waveLength, int frameCount) {
    int colors[] = { 12, 14, 10, 11, 9, 13, 3, 5, 6, 21, 15, 2, 6, 16,20};
    int colorCount = 15;


    int distance = abs(pos - wavePosition);
    if (distance > perimeter / 2) {
        distance = perimeter - distance;
    }

    if (distance < waveLength) {
        int colorIdx = (frameCount / 10 + distance / 3) % colorCount;
        return colors[colorIdx];
    }
    return 8;
}

// Hàm vẽ khung với dải màu chạy (tối ưu - chỉ vẽ phần thay đổi)
void drawAnimatedBorderOptimized(int frameCount, BorderChar prevBorder[][200], bool isFirstDraw) {
    const int borderWidth = 80;
    const int borderHeight = 25;

    CONSOLE_SCREEN_BUFFER_INFO csbi;
    GetConsoleScreenBufferInfo(GetStdHandle(STD_OUTPUT_HANDLE), &csbi);
    int consoleWidth = csbi.srWindow.Right - csbi.srWindow.Left + 1;
    int consoleHeight = csbi.srWindow.Bottom - csbi.srWindow.Top + 1;

    const int startX = (consoleWidth - borderWidth) / 2;
    const int startY = (consoleHeight - borderHeight) / 2;

    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);

    int perimeter = 2 * (borderWidth + borderHeight - 2);
    int wavePosition = frameCount % perimeter;
    int waveLength = 15;

    BorderChar currentBorder[200][200] = {};
    int currentPos = 0;

    // Tính màu cho từng vị trí trên khung
    // Cạnh trên
    currentBorder[0][0] = { (char)201, getColorAtPosition(currentPos++, wavePosition, perimeter, waveLength, frameCount) };
    for (int i = 1; i < borderWidth - 1; i++) {
        currentBorder[0][i] = { (char)205, getColorAtPosition(currentPos++, wavePosition, perimeter, waveLength, frameCount) };
    }
    currentBorder[0][borderWidth - 1] = { (char)187, getColorAtPosition(currentPos++, wavePosition, perimeter, waveLength, frameCount) };

    // Cạnh phải
    for (int i = 1; i < borderHeight - 1; i++) {
        currentBorder[i][borderWidth - 1] = { (char)186, getColorAtPosition(currentPos++, wavePosition, perimeter, waveLength, frameCount) };
    }

    // Cạnh dưới
    currentBorder[borderHeight - 1][borderWidth - 1] = { (char)188, getColorAtPosition(currentPos++, wavePosition, perimeter, waveLength, frameCount) };
    for (int i = borderWidth - 2; i > 0; i--) {
        currentBorder[borderHeight - 1][i] = { (char)205, getColorAtPosition(currentPos++, wavePosition, perimeter, waveLength, frameCount) };
    }
    currentBorder[borderHeight - 1][0] = { (char)200, getColorAtPosition(currentPos++, wavePosition, perimeter, waveLength, frameCount) };

    // Cạnh trái
    for (int i = borderHeight - 2; i > 0; i--) {
        currentBorder[i][0] = { (char)186, getColorAtPosition(currentPos++, wavePosition, perimeter, waveLength, frameCount) };
    }

    // Chỉ vẽ các ký tự có màu thay đổi
    for (int y = 0; y < borderHeight; y++) {
        for (int x = 0; x < borderWidth; x++) {
            if (currentBorder[y][x].ch != 0) {
                if (isFirstDraw || currentBorder[y][x].color != prevBorder[y][x].color) {
                    gotoXY(startX + x, startY + y);
                    SetConsoleTextAttribute(hConsole, currentBorder[y][x].color);
                    cout << currentBorder[y][x].ch;
                    prevBorder[y][x] = currentBorder[y][x];
                }
            }
        }
    }

    SetConsoleTextAttribute(hConsole, 7);
}

void showMenu(GameStatus& gameStatus) {
    int option = 0;
    const int totalOptions = 7;
    const char* options[] = { "Play with Computer", "Player vs Player","Load Game","Setting","Help","About","Exit Game" };

    CONSOLE_SCREEN_BUFFER_INFO csbi;
    GetConsoleScreenBufferInfo(GetStdHandle(STD_OUTPUT_HANDLE), &csbi);
    int consoleWidth = csbi.srWindow.Right - csbi.srWindow.Left + 1;
    int consoleHeight = csbi.srWindow.Bottom - csbi.srWindow.Top + 1;

    const int centerX = (consoleWidth - 25) / 2;
    const int centerY = consoleHeight / 2 - 3;

    int frameCount = 0;
    bool menuActive = true;
    int lastOption = -1;

    // Buffer để lưu trạng thái khung trước đó
    static BorderChar prevBorder[200][200] = {};

    // Vẽ lần đầu tiên
    system("cls");
    hideCursor();

    // Vẽ tiêu đề
    // ======= VẼ TIÊU ĐỀ CARO GAME MENU (căn giữa từng dòng) =======
    // ======= VẼ TIÊU ĐỀ CARO GAME MENU (CĂN GIỮA CHUẨN) =======
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    std::string titleLines[] = {
        " _____ ____  _      _____   _      _____ _      _    ",
        "/  __//  _ \\/ \\__/|/  __/  / \\__/|/  __// \\  /|/ \\ /\\",
        "| |  _| / \\|| |\\/|||  \\    | |\\/|||  \\  | |\\ ||| | ||",
        "| |_//| |-||| |  |||  /_   | |  |||  /_ | | \\||| \\_/|",
        "\\____\\\\_/ \\|\\_/  \\|\\____\\  \\_/  \\|\\____\\\\_/  \\|\\____/",
        "                                                      "
    };

    // Vị trí bắt đầu hiển thị (đặt cao hơn vùng menu)
    int titleY = (consoleHeight / 2) - 9;
    int colorList[] = { 12, 14, 10, 11, 9, 13 }; // Màu cầu vồng luân phiên
    int colorCount = 6;

    // Vẽ từng dòng của title, căn giữa tuyệt đối
    for (int i = 0; i < 6; i++) {
        int titleX = (consoleWidth - titleLines[i].length()) / 2;
        gotoXY(titleX, titleY + i);
        for (int j = 0; j < titleLines[i].length(); j++) {
            SetConsoleTextAttribute(hConsole, colorList[(i + j) % colorCount]);
            cout << titleLines[i][j];
        }
    }
    SetConsoleTextAttribute(hConsole, 7);


    // Vẽ hướng dẫn
    string guide1 = "Use W/S or Arrow Keys to navigate";
    string guide2 = "Press ENTER to select";
    gotoXY((consoleWidth - guide1.length()) / 2, centerY + totalOptions * 2 + 2);
    SetConsoleTextAttribute(hConsole, 8);
    cout << guide1;
    gotoXY((consoleWidth - guide2.length()) / 2, centerY + totalOptions * 2 + 3);
    cout << guide2;
    SetConsoleTextAttribute(hConsole, 7);

    bool isFirstDraw = true;

    while (menuActive) {
        // Vẽ khung với animation (tối ưu)
        drawAnimatedBorderOptimized(frameCount, prevBorder, isFirstDraw);
        isFirstDraw = false;

        // Vẽ lại menu options khi có thay đổi
        if (lastOption != option) {
            for (int i = 0; i < totalOptions; i++) {
                int optionX = (consoleWidth - strlen(options[i]) - 6) / 2;
                gotoXY(optionX, centerY + i * 2);

                if (i == option) {
                    SetConsoleTextAttribute(hConsole, 14);
                    cout << ">> " << options[i] << " <<";
                }
                else {
                    SetConsoleTextAttribute(hConsole, 7);
                    cout << "   " << options[i] << "   ";
                }
            }
            lastOption = option;
        }

        SetConsoleTextAttribute(hConsole, 7);
        frameCount++;

        // Kiểm tra input
        if (_kbhit()) {
            char command = _getch();
            if (command == -32 || command == 224) {
                command = _getch();
                if (command == 80) {
                    option = (option < totalOptions - 1) ? option + 1 : 0;
                }
                else if (command == 72) {
                    option = (option > 0) ? option - 1 : totalOptions - 1;
                }
            }
            else if (command == 'w' || command == 'W') {
                option = (option > 0) ? option - 1 : totalOptions - 1;
            }
            else if (command == 's' || command == 'S') {
                option = (option < totalOptions - 1) ? option + 1 : 0;
            }
            else if (command == 13) {
                system("cls");
                menuActive = false;

                if (option == 0) {
                    break;
                }
                else if (option == 1) {
                    drawBoard(gameStatus);
                    GameLoop(gameStatus);
                    break;
                }
                else if (option == 2) {
                    system("cls");
                    hideCursor();

                    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
                    CONSOLE_SCREEN_BUFFER_INFO csbi;
                    GetConsoleScreenBufferInfo(hConsole, &csbi);
                    int consoleWidth = csbi.srWindow.Right - csbi.srWindow.Left + 1;
                    int consoleHeight = csbi.srWindow.Bottom - csbi.srWindow.Top + 1;

                    const int boxWidth = 50;
                    const int boxHeight = 10;
                    const int startX = (consoleWidth - boxWidth) / 2;
                    const int startY = (consoleHeight - boxHeight) / 2;

                    static BorderChar prevBorder[200][200] = {};
                    bool isFirstDraw = true;
                    int frameCount = 0;
                    char filename[100] = "";
                    bool typing = true;

                    // Tiêu đề nhỏ
                    string title = "LOAD GAME FILE";
                    gotoXY((consoleWidth - title.length()) / 2, startY - 2);
                    SetConsoleTextAttribute(hConsole, 14);
                    cout << title;
                    SetConsoleTextAttribute(hConsole, 7);

                    while (typing) {
                        // --- Lưu vị trí con trỏ hiện tại ---
                        CONSOLE_SCREEN_BUFFER_INFO csbiBefore;
                        GetConsoleScreenBufferInfo(hConsole, &csbiBefore);
                        COORD oldPos = csbiBefore.dwCursorPosition;

                        // --- Vẽ animation ---
                        drawAnimatedBorderOptimized(frameCount, prevBorder, isFirstDraw);
                        isFirstDraw = false;
                        frameCount++;

                        // --- Khôi phục vị trí con trỏ sau khi vẽ ---
                        gotoXY(oldPos.X, oldPos.Y);

                        // Vẽ hộp nhập tên file
                        gotoXY(startX + 4, startY + boxHeight / 2);
                        SetConsoleTextAttribute(hConsole, 7);
                        cout << "Nhap ten file de tai: ";
                        SetConsoleTextAttribute(hConsole, 11);
                        cout << filename << " ";
                        SetConsoleTextAttribute(hConsole, 7);

                        // Xử lý nhập ký tự
                        if (_kbhit()) {
                            char c = _getch();
                            if (c == 13) { // Enter
                                typing = false;
                            }
                            else if (c == 27) { // ESC
                                system("cls");
                                frameCount = 0;
                                isFirstDraw = true;
                                menuActive = true;
                                break;
                            }
                            else if (c == 8 && strlen(filename) > 0) { // Backspace
                                filename[strlen(filename) - 1] = '\0';
                            }
                            else if (isprint(c) && strlen(filename) < 90) {
                                int len = strlen(filename);
                                filename[len] = c;
                                filename[len + 1] = '\0';
                            }
                        }

                        Sleep(80);
                    }

                    if (!typing) {
                        system("cls");
                        if (LoadGame(filename, gameStatus)) {
                            drawBoard(gameStatus);
                            drawPieces(gameStatus);
                            GameLoop(gameStatus);
                            break;
                        }
                        else {
                            cout << "Khong the tai file! Nhan phim bat ky de quay lai menu...";
                            _getch();
                            menuActive = true;
                            system("cls");
                            frameCount = 0;
                            isFirstDraw = true;
                        }
                    }
                }


                else if (option == 3) {
                    std::cout << "Setting chua duoc thuc hien. Nhan phim bat ky...";
                    _getch();
                    menuActive = true;
                    system("cls");
                    frameCount = 0;
                    isFirstDraw = true;
                }
                else if (option == 4) {
                    std::cout << "Help chua duoc thuc hien. Nhan phim bat ky...";
                    _getch();
                    menuActive = true;
                    system("cls");
                    frameCount = 0;
                    isFirstDraw = true;
                }
                else if (option == 5) {
                    std::cout << "About chua duoc thuc hien. Nhan phim bat ky...";
                    _getch();
                    menuActive = true;
                    system("cls");
                    frameCount = 0;
                    isFirstDraw = true;
                }
                else if (option == 6) {
                    return;
                }
            }
            else if (command == 27) {
                system("cls");
                return;
            }
        }

        Sleep(100); // Tăng delay lên 100ms để mượt hơn
    }
}