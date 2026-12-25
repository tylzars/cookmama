#pragma once

#include "types.h"
#include "main/code_02018efc.h"
#include "main/code_0201a04c.h"
#include "main/code_0201c9a8.h"

struct PictureFileNames;
struct PictureFiles;
struct Picture;

extern u8 gTossPanBgPaletteName[];
extern struct PictureFiles gTossPanKsp00Files;
extern struct PictureFiles gTossPanSp10Files;
extern struct PictureFiles gTossPanMainFontFiles;
extern struct PictureFiles gTossPanFontFiles;
extern s32 gCookAmountVariant;
extern struct Picture *gCookAmountPictures[0x20];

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
