#ifndef MIAOU_H
#define MIAOU_H

#define MIAOU_SHIFT 3

static const char cipher[] = "kQm HVH XZr";
static char decode(char c)
{
    return (char)(c - MIAOU_SHIFT);
}

#endif
