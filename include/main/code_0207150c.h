#pragma once

#include "types.h"
#include "main/code_0201a04c.h"
#include "main/code_0201c9a8.h"

struct PictureFileNames;

extern char gSauteSpNcbrFormat[];
extern char gSauteSpNcerFormat[];
extern char gSauteSpNanrFormat[];
extern char gSauteSpNclrFormat[];
extern char gSauteUpNcgrFormat[];
extern char gSauteUpNcerFormat[];
extern char gSauteUpNclrFormat[];
extern u8 gSauteBgPaletteName[];

void SauteLoad(void);
s32 SauteLoadScreen(void);
