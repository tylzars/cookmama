#pragma once

#include "types.h"
#include "main/code_020194b8.h"
#include "main/code_0201c690.h"

struct PourWork;
struct PictureFileNames;
struct PictureFiles;

extern s32 gPourPotRunning;
extern s32 gPourMidPieceCount;
extern void (*gPourPotNextScene)();
extern struct PictureFiles gPourPotFiles[];
extern struct PictureFiles gPourPotSp00Files;
extern struct PictureFiles gPourPotYaji00Files;
extern struct PictureFiles gPourPotFontFiles;

void StartPourPotControl(void);
void CreatePourPotPictures(struct PourWork *work);
void AdvancePourPot(void);
void PourPotLoad(void);
void PourPotLoadBg(void);
s32 PourPotInitDisplay(void);
void PourPotExit(void);
void PourPotUpdate(void);
