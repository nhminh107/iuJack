//
// Created by LENOVO on 10/10/2025.
//

#ifndef GAMEPLAY_H
#define GAMEPLAY_H
#include "ConsoleControl.h"
#include "DrawBoard.h"
#include <vector>
#include <conio.h>
#include <iostream>
#include <utility>
#include <string>
#include <vector>
#include "GameStatus.h"
#include "FinishProcess.h"
#include "SaveLoad.h"
#include "Menu.h"
using namespace std;


void MoveRight(GameStatus& gameStatus);
void MoveLeft(GameStatus& gameStatus);
void MoveDown(GameStatus& gameStatus);
void MoveUp(GameStatus& gameStatus);
void GameLoop(GameStatus& gameStatus);

#endif //GAMEPLAY_H
