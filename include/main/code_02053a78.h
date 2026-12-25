#pragma once

#include "types.h"

struct Unk020546d8U;
struct PictureFiles;

struct Unk020546d8U {
    /* 0 */ s16 mLeft;
    /* 2 */ s16 mTop;
    /* 4 */ s16 mRight;
    /* 6 */ s16 mBottom;
};

extern struct Unk020546d8U gDeepFryServeRect;
extern struct PictureFiles gDeepFrySp00Files;

void DeepFryPlay(void);
