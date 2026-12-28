#ifndef PUBLIB
#define PUBLIB

#include <stdio.h>
#include <stdlib.h>
#include <easyx.h>

typedef struct PointerToNode {
    int x, y, num;
    struct PointerToNode *next;
} Node,*List;




#define SIZE 9
#define EMPTY 0
#define STONE_BLACK 1
#define STONE_WHITE 2

#endif

/*各个头文件都在define SIZE啥的很麻烦，不好统一，直接搞个标准库更方便*/
