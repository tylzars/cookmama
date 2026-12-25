#pragma once

#include "types.h"
#include "code_02008ea4.h"
#include "code_02076fc8.h"
#include "main/code_0202bb04.h"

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
s32 AdvanceScreenFadeIn(s32 screens);
s32 AdvanceFadeOut(void);
BOOL IsFadingIn(void);
void ExitFadeIn(void);
void AdvanceFadeIn(void);
void SetSubBrightness(s32 level);
void SetMainBrightness(s32 level);
void SetBrightness(s32 level);
s32 FindFileSlot(NNSG2dBinaryFileHeader *data);
s32 FindFreeFileSlot(void);
void FreeFileAndClearPointer(s32 *dataSlot);
void FreeFile(void *data);
NNSG2dBinaryFileHeader *FinishFileLoad(NNSG2dBinaryFileHeader *data);
NNSG2dBinaryFileHeader *StartFileLoad(char *path, s32 fromEnd);
NNSG2dBinaryFileHeader *LoadFile(char *path, s32 fromEnd);
s32 InitFileSystem(void);
s32 GetFontCellIndex(u8 *text);
void CreateTextLine(s32 pictureKind, s16 x, s16 y, s16 priority, void *font, u8 *text, s32 revealDelay, s32 charWidth,
                    s32 centered, s32 textIndex);
