#include "set_step.h"
#include "board.h"



//本函数由张益宁编写，宋乐诚修改
int set_step(int step)
{   extern int board[SIZE][SIZE];
    extern List head;
    int count = 0;
    List p = (head->next);
    List new;
    board_init(board);

    while (p != NULL)
    {
        if(p->num>step)
            new = p;

        else {
            if (p->num % 2 == 1)
                board_place(board, p->x, p->y, BLACK);
            else
                board_place(board, p->x, p->y, WHITE);
            count = p->num;    
        }
        p = p->next;
    }

    //链表也要重置！
    head->next = new->next;
    new->next = NULL;


    return count;
}
