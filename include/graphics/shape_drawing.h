#pragma once

#include "types.h"
#include "archive_register_load_and_async_end.h"
#include "screen_and_palette_unpack.h"
#include "graphics/shapes_display_and_picture_setup.h"

#define FADE_SCREEN_MAIN 1
#define FADE_SCREEN_SUB 2

struct Shape;
struct FadeInWork;
struct MemoryBlock;
struct FileSlot;
struct Unk020e8fe6B;

struct FadeInWork {
    /* 00 */ s32 pad_00[4];
    /* 10 */ s32 mFinished;
    /* 14 */ void (*mExitFunc)();
    /* 18 */ s32 pad_18[1];
    /* 1c */ s16 mFadeFrames;
    /* 1e */ u8 pad_1e[0x4];
    /* 22 */ s16 mFadeInterval;
};

struct FileSlot {
    /* 00 */ s32 mUsed;
    /* 04 */ NNSG2dBinaryFileHeader *mData;
    /* 08 */ FSFile mFile;
};

struct Unk020e8fe6B {
    /* 0 */ u16 mUnk_00;
    /* 2 */ u8 pad_02[0x96a];
};

extern char gLanguageMark[];
extern struct Shape *data_020e82a4;
extern s8 *data_020e82a8;
extern struct Shape gShapes[];
extern s8 gMainBrightness;
extern s8 gSubBrightness;
extern s32 gFadingIn;
extern struct MemoryBlock *gFileTable;
extern struct FileSlot gFileSlots[];

void DrawShape(struct Shape *shape);
void DrawAllShapes(void);
void InitShapePointers(void);
