#pragma once

#include "types.h"
#include "screen_and_palette_unpack.h"
#include "graphics/shape_drawing.h"
#include "system/text_lines_files_and_fades.h"

struct TextParams {
    /* 00 */ s32 mPictureKind;
    /* 04 */ s16 mX;
    /* 06 */ s16 mY;
    /* 08 */ s16 mPriority;
    /* 0a */ s16 mRevealDelay;
    /* 0c */ s16 mCharWidth;
    /* 0e */ u8 pad_0e[0x2];
    /* 10 */ s32 mCentered;
    /* 14 */ s32 mBounces;
    /* 18 */ char *mString;
};

struct TextBounceWork;
struct TextClearWork;
struct TextRevealWork;
struct PictureFiles;
struct TextTable;
struct TextEntry;
struct TextChar;
struct Picture;

struct TextBounceWork {
    /* 00 */ s32 pad_00[3];
    /* 0c */ struct TextEntry *mText;
    /* 10 */ s32 mFinished;
    /* 14 */ s32 pad_14[2];
    /* 1c */ s16 mBounceFrames;
};

struct TextClearWork {
    /* 0 */ s32 pad_00[3];
    /* c */ struct TextEntry *mText;
};

struct TextRevealWork {
    /* 00 */ s32 pad_00[3];
    /* 0c */ struct TextEntry *mText;
    /* 10 */ s32 mFinished;
    /* 14 */ s32 pad_14[2];
    /* 1c */ s16 mRevealFrames;
    /* 1e */ u8 pad_1e[0x2];
    /* 20 */ s16 mNextChar;
};

struct TextChar {
    /* 00 */ u8 mFromY;
    /* 01 */ u8 mToY;
    /* 02 */ u8 mYPerMove;
    /* 03 */ u8 mMoveInterval;
    /* 04 */ u8 mBounceLegs;
    /* 05 */ u8 mUnk_05;
    /* 06 */ u16 mDelay;
    /* 08 */ u16 mDelayFrames;
    /* 0a */ u8 pad_0a[0x2];
    /* 0c */ s32 mIndex;
    /* 10 */ struct Picture *mPicture;
};

struct TextEntry {
    /* 00 */ u16 mStatus;
    /* 02 */ u16 mLoopsBounce;
    /* 04 */ s32 mPictureKind;
    /* 08 */ u16 mRevealDelay;
    /* 0a */ u16 mCharCount;
    /* 0c */ struct TextChar mChars[120];
};

struct TextTable {
    /* 0 */ struct TextEntry mEntries[20];
};

extern char gNumberString[];
extern struct TextTable gTextTables[];
extern struct PictureFiles *gFontFiles[];

s32 CreateText(s32 pictureKind, s16 x, s16 y, s16 priority, void *font, u8 *text, s32 revealDelay, s32 charWidth,
               s32 centered);
s32 CreateTextFromParams(struct TextParams *params, void *font);
void AdvanceTextBounce(void);
void SetupCharBounce(struct TextEntry *text, s32 index);
void ClearTextChars(struct TextClearWork *task);
void StartTextBounce(s32 pictureKind, s32 textIndex);
char *BuildNumberString(s32 number);
void InsertNumber(char *text, s32 number);
void AdvanceTextReveal(void);
void DeleteText(s32 pictureKind, s32 textIndex);
void DeleteAllTexts(void);
void DeleteTextsOfKind(s32 pictureKind);
void SetTextsVisible(s32 pictureKind, s32 visible);
void ResetTextModeAndAddFlags(s32 pictureKind, s32 textIndex, s32 flags);
s32 FindFreeTextEntry(s32 pictureKind);
struct PictureFiles *GetFontFiles(s32 target);
NNSG2dBinaryFileHeader *LoadNanrFile(char *path, void *cellAnims, s32 fromEnd);
NNSG2dBinaryFileHeader *LoadNcerFile(char *path, void *cells, s32 fromEnd);
