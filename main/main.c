#include <stdio.h>
#include "player.h"
#include "rule.h"
#include "display.h"
#include "board.h"
int main(void){
    int board[SIZE][SIZE];
    int current, x = 0, y = 0, i;

    initialize:
    current = BLACK;
    board_init(board);
    printf("welcome to gomoku,enter any key(except EOF)+enter to start game\n");

    char c=getchar();
    if(c!=EOF)  printf("game starts...\n");
    else printf("R U kidding me\n");

    while(1){
        //落子前播报
        display_board(board);
        if(current == BLACK)
            printf("Black's turn to move\n");
        else printf("White's turn to move\n");

        while(1){
            i=scanf("%d %d",&x,&y);
            if(i==2 && x<SIZE && x>=0 && y<SIZE && y>=0 && board_check(board,x,y)==1)    break;

            if(i!=2 || x>=SIZE || x<0 || y>=SIZE || y<0){
                printf("Invalid input,try again!\n");
            }

            else if(board_check(board,x,y)!=1){
                printf("Position is already occupied, try again!\n");
            }
        }
        
        board_place(board,x,y,current);

        //检查输赢
        if(check_win(board,x,y,current)!=1){
            switch_turn(&current);
        }
        else {
            if(current == BLACK){
                printf("Black wins!\n");
                break;
            }
            else {
                printf("White wins!\n");
                break;
            }
        }
   }

   //结束
   printf("Game ends,if you want to continue, please input 1\n");
   i=0;
   scanf("%d",&i);
   if(i==1) goto initialize;
   return 0;
}

//test