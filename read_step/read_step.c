/* 
<definition of structure>:
typedef struct PointerToNode {
    int x, y, num;
    struct PointerToNode *next;
} Node,*List;
*/

//注意：有的编译器显示不出来中文注释，所以后面写了一遍英文（本土化翻译）
/*Note :
1.<<the name of "int" in the function is the same as the one in the structure
so I add"1" to "x" and "y" to avoid potential problems>>*/
/*Note:In the function the initial value of "step" is 0;
When there is an input,step++,then a node is made;
<so there is no node matching step 0>
*/

///PS：默认有哨兵节点("mo ren you shao bing jie dian" )
/*
head是表头节点（哨兵节点）的地址；(head is the address of "biao tou(shao bing) jie dian "
注意：链表倒置，后面加入的元素放在链表较前面的地方(Caution:the list is upside down,with the later ones attached beside the head
*/

#include "read_step.h"


//本函数由李明杰编写
int read_step(int step,int x1,int y1,List Head)

{
    Node*p = (Node*)malloc(sizeof(Node));
    p->x = x1;	p->y = y1;
    p ->num = step;
    p->next = Head->next;
    Head->next = p;
    return step;
}
