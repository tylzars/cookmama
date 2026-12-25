#pragma once

#include "types.h"
#include "main/code_020194b8.h"

struct PictureFiles;

extern void (*gInfoMenuNextScene)();
extern s32 gInfoMenuPick;
extern s32 gInfoMenuState;
extern s32 gInfoMenuSelectedRecipe;
extern s32 gInfoMenuCloseRequested;
extern s32 gInfoMenuFirstMixRecipe;
extern struct PictureFiles gInfoMenuFiles;

#define INFO_MENU_PICK_NONE 0
#define INFO_MENU_PICK_SEND_DEMO 1
#define INFO_MENU_PICK_INITIALIZE 2
#define INFO_MENU_PICK_SINGLE_STEP 3
void AdvanceInfoMenuButton(void);
