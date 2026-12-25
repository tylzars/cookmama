#pragma once

#include "types.h"
#include "main/code_020194b8.h"

struct Unk02070b6cY;
struct Unk02070d0cS;
struct Unk020713c0Y;
struct PictureFiles;
struct Picture;

struct Unk02070b6cY {
    /* 00 */ s32 pad_00[7];
    /* 1c */ struct Picture *mPictures[1];
};

struct Unk02070d0cS {
    /* 0 */ s16 mUnk_00;
    /* 2 */ u8 pad_02[0x2];
};

struct Unk020713c0Y {
    /* 00 */ s32 pad_00[9];
    /* 24 */ void (**mSauteWork)();
    /* 28 */ s32 mPieceIndex;
    /* 2c */ s32 mIngredientIndex;
};

extern s32 gSauteRecipeIndex;
extern char *gSauteSeasoningNames[][24][4];
extern void (*gSauteNextScene)();
extern s32 gSauteSeasoningCount;
extern s32 gSauteIngredientCount;
extern struct PictureFiles gSauteSp10Files;
extern struct PictureFiles gSauteUp10Files;
extern struct PictureFiles gSauteFontFiles;
extern struct PictureFiles gSauteBKsp00Files;
extern struct PictureFiles gSauteMainFontFiles;

void SautePieceInit(void);
void SauteShowCookMark(s32 index, s32 cookLevel);
void SauteWaitEnd(void);
void SautePlay(void);
void SauteWaitStart(void);
void SauteCreatePictures(void);
void SauteStart(void);
void SauteRelease(void);
