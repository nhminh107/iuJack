//
// Created by LENOVO on 10/10/2025.
//

#ifndef CONSOLECONTROL_H
#define CONSOLECONTROL_H

#include <windows.h>


void gotoXY(int x, int y);
void hideCursor();
void unhideCursor();
void setConsoleWindow(int width, int height);
void FixConsoleWindow();

#endif //CONSOLECONTROL_H
