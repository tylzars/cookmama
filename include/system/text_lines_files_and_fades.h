#pragma once

#include "types.h"
#include "archive_register_load_and_async_end.h"
#include "screen_and_palette_unpack.h"
#include "graphics/shapes_display_and_picture_setup.h"

void CreateTextLine(s32 pictureKind, s16 x, s16 y, s16 priority, void *font, u8 *text, s32 revealDelay, s32 charWidth,
                    s32 centered, s32 textIndex);
s32 GetFontCellIndex(u8 *text);
s32 InitFileSystem(void);
NNSG2dBinaryFileHeader *LoadFile(char *path, s32 fromEnd);
NNSG2dBinaryFileHeader *StartFileLoad(char *path, s32 fromEnd);
NNSG2dBinaryFileHeader *FinishFileLoad(NNSG2dBinaryFileHeader *data);
void FreeFile(void *data);
void FreeFileAndClearPointer(s32 *dataSlot);
s32 FindFreeFileSlot(void);
s32 FindFileSlot(NNSG2dBinaryFileHeader *data);
void SetBrightness(s32 level);
void SetMainBrightness(s32 level);
void SetSubBrightness(s32 level);
void AdvanceFadeIn(void);
void ExitFadeIn(void);
BOOL IsFadingIn(void);
s32 AdvanceFadeOut(void);
s32 AdvanceScreenFadeIn(s32 screens);
