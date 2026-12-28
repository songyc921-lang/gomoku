#include "board.h"


//此函数由张益宁编写



void board_init(int board[SIZE][SIZE])
{
    memset(board,EMPTY,sizeof(int [SIZE][SIZE]));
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
    if(color == STONE_BLACK)
    {
        board[x][y] = STONE_BLACK;
    }
    else if(color == STONE_WHITE)
    {
        board[x][y] = STONE_WHITE;
    }
}

int board_check(int board[SIZE][SIZE],int x,int y){
    if(board[x][y]==EMPTY)
        return 1;
    else return 0;
} 
