#pragma once

#include "types.h"
#include "main/code_0201a04c.h"
#include "main/code_0201c9a8.h"

struct GuideWork;

extern u8 gCutSquidBgPaletteName[];
extern struct PictureFiles gCutSquidFontFiles;
extern struct PictureFiles gStuffCabbageSp00Files;

void CutSquidStart(void);
void CutSquidRelease(void);
void CutSquidLoad(void);
s32 CutSquidLoadScreen(void);
void CutSquidExit(void);
void CutSquidUpdate(void);
void CutSquidInit(void);
void StuffCabbageGuideExit(struct GuideWork *guide);
void AdvanceStuffCabbageGuide(void);
void StuffCabbageGuideInit(void);
void NopStuffCabbageState(void);
void AdvanceStuffCabbageSlideOut(void);
void AdvanceStuffCabbageRollDown(void);
void AdvanceStuffCabbageRollRight(void);
void AdvanceStuffCabbageRollLeft(void);
void AdvanceStuffCabbageRollUp(void);
