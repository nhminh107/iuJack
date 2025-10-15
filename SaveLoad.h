#ifndef SAVE_LOAD_
#define SAVE_LOAD_


#include "GameStatus.h"
#include "ConsoleControl.h"
#include "DrawBoard.h"

#include <fstream>
#include <iostream>
#include <conio.h>

void SaveGame(const char* filename, const GameStatus& gamestatus);
bool LoadGame(const char* filename, GameStatus& gamestatus);
void drawPieces(const GameStatus& gameStatus);


#endif