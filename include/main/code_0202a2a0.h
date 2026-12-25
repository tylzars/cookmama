#pragma once

#include "types.h"
#include "main/code_020194b8.h"
#include "cell_data_unpack.h"
#include "main/code_0201d884.h"
#include "main/code_0201c690.h"

struct InfoMenuWork;
struct Rect;
struct Unk0202ae20;
struct Unk0202ae20B;
struct Picture;

struct InfoMenuWork {
    /* 00 */ s32 pad_00[7];
    /* 1c */ s32 mStateFrames;
    /* 20 */ s32 mState;
    /* 24 */ struct Picture *mUnk_24;
    /* 28 */ struct Picture *mUnk_28;
    /* 2c */ struct Picture *mUnk_2c;
    /* 30 */ s32 pad_30[5];
    /* 44 */ struct Picture *mUnk_44;
    /* 48 */ struct Picture *mEyePicture;
    /* 4c */ struct Picture *mUnk_4c;
};

struct Rect {
    /* 00 */ s16 mLeft;
    /* 02 */ s16 mTop;
    /* 04 */ s16 mRight;
    /* 06 */ s16 mBottom;
};

struct Unk0202ae20 {
    /* 00 */ s32 mUnk_00;
    /* 04 */ u16 mUnk_04;
    /* 06 */ s16 mUnk_06;
    /* 08 */ s16 mUnk_08;
    /* 0a */ u8 pad_0a[0xa];
    /* 14 */ u16 mUnk_14;
    /* 16 */ u16 mUnk_16;
    /* 18 */ u16 mUnk_18;
    /* 1a */ u8 pad_1a[0x6];
    /* 20 */ struct Unk0202ae20B *mUnk_20;
};

struct Unk0202ae20B {
    /* 00 */ u8 pad_00[0x20];
    /* 20 */ NNSG2dCellDataBank *mUnk_20;
};

extern u8 gInfoUEyeNclrName[];
extern char gInfoD04Bg00NclrName[];
extern struct PictureFiles gInfoMenuEyePictures;

void CreateInfoMenuPictures(struct InfoMenuWork *task);
void AdvanceInfoMenu(void);
void AdvanceInfoMenuScroll(void);
void LoadInfoMenuPictures(void);
void LoadInfoMenuBackgrounds(void);
s32 InitInfoMenuDisplay(void);
void ExitInfoMenu(void);
void CheckInfoMenuExit(void);
void InitInfoMenu(void);
void InitInfoMenuMode1(void);
void InitInfoMenuMode0(void);
BOOL IsPicturePressed(void *picture, s32 blocked);
BOOL IsPictureDown(void *picture, s32 blocked);
void ClampU8(u8 *value, u32 low, u32 high);
void ClampS8(s8 *value, s32 low, s32 high);
void ClampU16(u16 *value, u32 low, u32 high);
void ClampS16(s16 *value, s32 low, s32 high);
void ClampS32(s32 *value, s32 low, s32 high);
BOOL DoRectsOverlap(struct Rect *first, struct Rect *second);
