#pragma once

#include "types.h"
#include "main/code_020194b8.h"

struct Unk02028818W;
struct Unk02028818X;
struct Unk02028818Y;

struct Unk02028818W {
    /* 0 */ s8 mUnk_00;
    /* 1 */ u8 pad_01[0x2];
};

struct Unk02028818X {
    /* 0 */ u8 pad_00[0x2];
    /* 2 */ struct Unk02028818W mUnk_02[1];
};

struct Unk02028818Y {
    /* 00 */ u8 pad_00[0xae];
    /* ae */ struct Unk02028818X mUnk_ae;
};

extern struct PictureFiles gInfoMenuPromptFontFiles;

void PrintInfoMenuPrompt(void);
