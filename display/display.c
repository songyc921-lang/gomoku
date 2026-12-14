#include "publib.h"

//此函数由宋乐诚编写
void display_board(int board[SIZE][SIZE]){
    int max = SIZE;
    int row,col;

    for(row=0;row<max;row++){
        for(col=0;col<max;col++){
            char c;
            if(board[row][col]==EMPTY)
                c = ' ';
            else if(board[row][col]==BLACK)
                c = 'X';
            else if(board[row][col]==WHITE)
                c = 'O';

            printf("%c ",c);
        }
        printf("\n");
    }
}

