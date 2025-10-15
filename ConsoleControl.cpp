//
// Created by LENOVO on 10/10/2025.
//

#include "ConsoleControl.h"

void gotoXY(int x, int y) {
    COORD coord;
    coord.X = x;
    coord.Y = y;
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), coord);
}

void hideCursor() {
    HWND consoleWindow = GetConsoleWindow();
    CONSOLE_CURSOR_INFO cursorInfo;
    cursorInfo.dwSize = 0;
    cursorInfo.bVisible = FALSE;
    SetConsoleCursorInfo(consoleWindow, &cursorInfo);
}

void unhideCursor() {
    HWND consoleWindow = GetConsoleWindow();
    CONSOLE_CURSOR_INFO cursorInfo;
    cursorInfo.dwSize = sizeof(cursorInfo);
    cursorInfo.bVisible = TRUE;
    SetConsoleCursorInfo(consoleWindow, &cursorInfo);
}

void setTextColor(int color) {
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    SetConsoleTextAttribute(hConsole, color);
}

void FixConsoleWindow() {
    HWND consoleWindow = GetConsoleWindow();
    LONG style = GetWindowLong(consoleWindow, GWL_STYLE);
    style = style & ~(WS_MAXIMIZEBOX) & ~(WS_THICKFRAME);
    SetWindowLong(consoleWindow, GWL_STYLE, style);
}

void setConsoleWindow(int width, int height) {
    HWND consoleWindow = GetConsoleWindow();
    RECT r;
    GetWindowRect(consoleWindow, &r);
    MoveWindow(consoleWindow, r.left, r.top, width, height, TRUE);
}