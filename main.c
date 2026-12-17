
#ifndef MIAOU_H
#define MIAOU_H
 
#define MIAOU_SHIFT 3
 
static const char cipher[] = "kQm HVH XZr";



//===============================================


#include <stdio.h>
#include "miaou.h"

static unsigned char i = 4;
 
static unsigned int digit(unsigned char z)
{
      
//===============================================
 unsigned int k = *(cipher + 9) - z;
 
    return (k << 4) / 128;
}
 
int main(void)
{

//===============================================
        unsigned char z = '0';
 
    printf("The escape code is '");
 
    for (; i < sizeof(cipher) - 2;)
    {
        if (i < 7)

//===============================================
{
            int z = i % 8;
            printf("%c", decode(*(cipher + z)));
            ++i;
        }
        else
        {

//===============================================
        }
    }
 
    printf("-I%u#2026'.\n", digit(z));
    return 0;
}









//
// Lorem ipsum dolor sit amet consectetur adipiscing
// elit quisque faucibus ex sapien vitae pellentesque
// sem placerat in id cursus mi.
