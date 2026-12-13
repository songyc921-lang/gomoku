#ifndef BOARD
#define BOARD

#include "publib.h"


#include <string.h>

void board_init(int board[SIZE][SIZE]);              // 清空棋盘
void board_place(int board[SIZE][SIZE], int x, int y, int color); // 落子


#endif