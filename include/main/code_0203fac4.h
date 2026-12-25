#pragma once

#include "types.h"
#include "main/code_020194b8.h"
#include "main/code_0201c690.h"

struct PictureFileNames;
struct Unk0203feccZ;
struct PictureFiles;
struct Unk0210bc6c;

struct Unk0203feccZ {
    /* 00 */ void (*mUpdateCallback)();
    /* 04 */ s32 pad_04[8];
    /* 24 */ s32 mFlags;
    /* 28 */ u16 mStateFrames;
    /* 2a */ u16 mShakeCount;
    /* 2c */ u16 mNoShakeCount;
    /* 2e */ u16 mPieceCount;
};

extern u8 gTossPanBgPaletteName[];
extern struct PictureFiles gTossPanKsp00Files;
extern struct PictureFiles gTossPanSp10Files;
extern struct PictureFiles gTossPanMainFontFiles;
extern struct PictureFiles gTossPanFontFiles;
extern s32 gCookAmountVariant;
extern struct Unk0210bc6c *gCookAmountPictures[0x20];

void TossPanCreatePictures(void);
s32 TossPanPrintTitle(void);
void TossPanWaitStart(void);
void TossPanStart(void);
void TossPanRelease(void);
void TossPanLoad(void);
s32 TossPanLoadScreen(void);
void TossPanExit(void);
void TossPanInit(void);
BOOL CookAmountIsInPan(s32 xPos, s32 yPos);
void CookAmountWaitEnd(void);
