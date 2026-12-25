#pragma once

#include "types.h"
#include "main/code_020194b8.h"
#include "main/code_0201c690.h"

struct PictureFileNames;
struct PictureFiles;
struct Picture;

extern struct PictureFiles gPanFryEggKsp00Files;
extern struct PictureFiles gPanFryEggSp10Files;
extern struct PictureFiles gPanFryEggMg001Sp00Files;
extern struct PictureFiles gPanFryEggMainFontFiles;
extern struct PictureFiles gPanFryEggFontFiles;

void PanFryEggCreatePictures(void);
void PanFryEggPrintTitleAndPictures(void);
void PanFryEggWaitStart(void);
void PanFryEggStart(void);
void PanFryEggRelease(void);
void PanFryEggLoad(void);
