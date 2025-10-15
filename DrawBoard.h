//
// Created by LENOVO on 10/10/2025.
//

#ifndef DRAWBOARD_H
#define DRAWBOARD_H
#include <iostream>
#include "ConsoleControl.h"
#include "GameStatus.h"

void drawBoard(GameStatus gameStatus);
void printX(int offsetX, int offsetY);
void printO(int offsetX, int offsetY);
void deleteX(int offsetX, int offsetY);
void deleteO(int offsetX, int offsetY);

#endif //DRAWBOARD_H
