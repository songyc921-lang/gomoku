#include <stdio.h>
#include "player.h"
#include "rule.h"
#include "display.h"
#include "board.h"
#include "read_step.h"
#include "set_step.h"
int board[SIZE][SIZE];
List head;
int main(void){

    int current, x = 0, y = 0, i,step = 1;
    head = (List)malloc(sizeof(Node));
        head->x = SIZE+1;
        head->y = SIZE+1;
        head->num = 0;
        head->next = NULL;

    initialize:
    current = STONE_BLACK;
    board_init(board);
    printf("welcome to gomoku,press any key(except EOF)+enter to start game\nAnd you can enter '-1' TWICE to reverse to the particular round\n");

    char c=getchar();
    if(c!=EOF)  printf("Game starts...\n");
    else printf("There's no looking back! Game starts!\n");

    while(1){
        //落子前播报
        start:
        display_board(board);
        printf("Current round:%d\n",step);
        if(current == STONE_BLACK)
            printf("Black's turn to move\n");
        else printf("White's turn to move\n");

        while(1){
            i=scanf("%d %d",&x,&y);
            if(i==2 && x<SIZE && x>=0 && y<SIZE && y>=0 && board_check(board,x,y)==1)    break;

            else if(x==-1 && y==-1){
                if(step==1)
                    printf("You cannot reverse!");
                else{
                //实现悔棋功能
                reverse:
                    printf("Using reverse function, input the round you wanna reverse to.\nPresent round:%d\n",step);
                    int r;  scanf("%d",&r);
                    if(r<=0 || r>step){
                        printf("Invalid input,please try again!");
                        goto reverse;
                    }
                    set_step(r);
                    step = r;
                    goto start;
                }
            }

            else if(i!=2 || x>=SIZE || x<0 || y>=SIZE || y<0){
                printf("Invalid input,try again!\n");
            }

            else if(board_check(board,x,y)!=1){
                printf("Position is already occupied, try again!\n");
            }
        }
        
        board_place(board,x,y,current);
        step = read_step(step,x,y,head) + 1;

        //检查输赢
        if(check_win(board,x,y,current)!=1){
            switch_turn(&current);
        }
        else {
            if(current == STONE_BLACK){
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
