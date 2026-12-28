#include "player.h"


//本函数由赵遵渊同学编写。
/* Reads a legal position: 0 <= x < SIZE and 0 <= y < SIZE.
 * On end of input both values are set to -1 so the caller can stop. */
void player_input(int *x, int *y)   //这里的x，y必须是整型指针，因为其他文件和函数中可能会用到并修改。
{
    int r;
    int ch;

    for (;;)
    {
        printf("请输入落子坐标 x,y:");
        r = scanf("%d %d", x, y);
        if (r == 2 && *x >= 0 && *x < SIZE && *y >= 0 && *y < SIZE) //为什么r == 2?因为scan了两次，两次都成功了就是2
        {
            return;
        }
        printf("坐标输入错误\n");
        if (r == EOF)
        {
            break;
        }
        ch = getchar();
        while (ch != '\n' && ch != EOF)
        {
            ch = getchar();
        }
        if (ch == EOF)
        {
            break;
        }
    }
    *x = -1;
    *y = -1;
}

void switch_turn(int *current)  //current指的是目前轮到了谁
{
    if (*current == STONE_BLACK)
    {
        *current = STONE_WHITE;
    }
    else if (*current == STONE_WHITE)
    {
        *current = STONE_BLACK;
    }
}
