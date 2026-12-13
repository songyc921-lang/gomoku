#ifndef PLAYER
#define PLAYER

#include <stdio.h>
#include "publib.h"

typedef struct {
int color; 
char name[32];
} Player;







void player_input(int *x, int *y);

void switch_turn(int *current);


#endif