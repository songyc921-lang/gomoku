#include "set_step.h"
#include "board.h"



//本函数由张益宁编写，宋乐诚改写
int set_step(int step)
{   extern int board[SIZE][SIZE];
    extern List head;
    int count = 0;
    List p = (head->next);
    List first_removed;
    board_init(board);

    while (p != NULL)
    {
        if(p->num>=step)
            first_removed = p;

        else {
            if (p->num % 2 == 1)
                board_place(board, p->x, p->y, STONE_BLACK);
            else
                board_place(board, p->x, p->y, STONE_WHITE);
            count = p->num;    
        }
        p = p->next;
    }

    //链表也要重置！
    head->next = first_removed->next;
    first_removed->next = NULL;


    return count;
}
