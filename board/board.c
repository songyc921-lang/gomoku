#include "board.h"


//此函数由张益宁编写
int board[SIZE][SIZE];      //棋盘


void board_init(int board[SIZE][SIZE])
{
    memset(board,EMPTY,sizeof(board));
    int i,t;
    for(i = 0;i < SIZE;i++)
    {
        for(t = 0;t < SIZE;t++)
        {
            if(*(board[i] + t))
            printf("board cleaning is wrong");
        }
    }
}
void board_place(int board[SIZE][SIZE], int x, int y, int color)
{
    if(color == BLACK)
    {
        board[x][y] == BLACK;
    }
    else if(color == WHITE)
    {
        board[x][y] == WHITE;
    }
}
