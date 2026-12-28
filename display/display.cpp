#include "publib.h"

//此函数由宋乐诚编写
void display_board(int board[SIZE][SIZE]){
    int max = SIZE;
    int row,col;

    for(int i=0;i<SIZE;i++){
        if(i==0)
            printf("  ");
        printf("%d ",i);
    }
    printf("\n");

    for(row=0;row<max;row++){
        printf("%d ",row);

        for(col=0;col<max;col++){
            char c;
            if(board[row][col]==EMPTY)
                c = ' ';
            else if(board[row][col]==STONE_BLACK)
                c = 'X';
            else if(board[row][col]==STONE_WHITE)
                c = 'O';

            printf("%c ",c);
        }
        printf("%d",row);
        printf("\n");
    }
    for(int i=0;i<SIZE;i++){
        if(i==0)
            printf("  ");
        printf("%d ",i);
    }
    printf("\n");
}
