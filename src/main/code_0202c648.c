#include "main/code_0202c648.h"
#include "code_02000f2c.h"
#include "code_020023b4.h"
#include "code_0200386c.h"
#include "code_02006440.h"
#include "code_020082e8.h"
#include "code_02008ea4.h"
#include "code_020091a8.h"
#include "code_020097ac.h"
#include "code_020098f8.h"
#include "code_02009990.h"
#include "code_02009cc0.h"
#include "code_02009cfc.h"
#include "code_02076fc8.h"
#include "code_02077104.h"
#include "main/code_02000b44.h"
#include "main/code_0201a04c.h"
#include "main/code_02027e0c.h"
#include "main/code_0202ae20.h"
#include "main/code_0202bb04.h"
#include "main/code_0202d308.h"
#include "main/code_0202dfd8.h"
#include "main/code_0202ec14.h"
#include "main/code_02053788.h"
#include "registers.h"

#define SHAPE_FREE 4

#define SHAPE_LINE 1
#define SHAPE_RECT 2

struct TextTable gTextTables[2];

char gLanguageMark[4] = "*";
struct Shape *data_020e82a4;
s8 *data_020e82a8;
s8 gMainBrightness;
s8 gSubBrightness;
s32 gFadingIn;
struct MemoryBlock *gFileTable;
struct Shape gShapes[4];
struct FileSlot gFileSlots[40];

void CreateTextLine(s32 pictureKind, s16 x, s16 y, s16 priority, void *font, u8 *text, s32 revealDelay, s32 charWidth,
                    s32 centered, s32 textIndex) {
    s32 k = pictureKind - 3;
    s16 narrow = 0;
    u32 length;
    s32 i;
    s32 cellBase;
    s32 code;
    u8 *scan;
    u8 cell[8];

    if (charWidth > 8) {
        charWidth = 8;
    }
    if (text == NULL) {
        return;
    }
    StrlenWrapper((char *) text);
    length = StrlenWrapper((char *) text);
    for (i = 0; text[i] != 0; i++) {
        if (text[i] == 0x23 || text[i] == 0x7e || text[i] == 0x25) {
            length--;
        }
    }
    if (centered == 1) {
        scan = text;
        for (i = gTextTables[k].mEntries[textIndex].mCharCount;
             i < length + gTextTables[k].mEntries[textIndex].mCharCount; i++) {
            if (*(s8 *) scan == 0x69 || *(s8 *) scan == 0x20 || *(s8 *) scan == 0x2e || *(s8 *) scan == 0x27) {
                narrow += 2;
            }
            scan++;
        }
        x = narrow + (x - charWidth * length / 2 + charWidth / 2);
    }
    narrow = 0;
    cellBase = 0;
    for (i = gTextTables[k].mEntries[textIndex].mCharCount; i < length + gTextTables[k].mEntries[textIndex].mCharCount;
         i++) {
        if (i >= 0x78) {
            break;
        }
        code = *(s8 *) text;
        if (code == 0x23 || code == 0x7e || code == 0x25) {
            if (code == 0x23) {
                cellBase = 0;
            } else if (code == 0x7e) {
                cellBase = 0x142;
            } else {
                cellBase = 0xa1;
            }
            text++;
            i--;
            continue;
        }
        cell[0] = GetFontCellIndex(text);
        ClampU8(cell, 0, 0xa0);
        gTextTables[k].mEntries[textIndex].mChars[i].mPicture = CreatePicture(pictureKind, font, cell[0], -1, 0);
        if (*(s8 *) text == 0x69 || *(s8 *) text == 0x20 || *(s8 *) text == 0x2e || *(s8 *) text == 0x27) {
            narrow += 2;
        }
        PlacePicture(gTextTables[k].mEntries[textIndex].mChars[i].mPicture,
                     (s16) (x + charWidth * (i - gTextTables[k].mEntries[textIndex].mCharCount)) - narrow, y, priority);
        if (*(s8 *) text == 0x69 || *(s8 *) text == 0x20 || *(s8 *) text == 0x2e || *(s8 *) text == 0x27) {
            narrow += 2;
        }
        text++;
        gTextTables[k].mEntries[textIndex].mChars[i].mPicture->mImageIndex =
            cellBase + gTextTables[k].mEntries[textIndex].mChars[i].mPicture->mImageIndex;
        if (revealDelay >= 0) {
            gTextTables[k].mEntries[textIndex].mChars[i].mPicture->mAlpha = 0;
        }
    }
    gTextTables[k].mEntries[textIndex].mCharCount += (u16) length;
}

s32 GetFontCellIndex(u8 *text) {
    u32 code;

    code = *text;
    if (code >= 0x20 && code <= 0x7f) {
        return (code - 0x20) & 0xff;
    }
    if (code >= 0xbf && code <= 0xfc) {
        return ((code - 0xbf) & 0xff) + 0x60 & 0xff;
    }
    return 0x60;
}

s32 InitFileSystem(void) {
    s32 size;
    struct MemoryBlock *table;

    OS_EnableIrqMask(0x40000);
    FS_Init(3);
    size = FS_TryLoadTable(NULL, 0);
    table = AllocMemory(size, 0, 0x10);
    gFileTable = table;
    return FS_TryLoadTable(table, size);
}

NNSG2dBinaryFileHeader *LoadFile(char *path, s32 fromEnd) {
    NNSG2dBinaryFileHeader *data;

    data = StartFileLoad(path, fromEnd);
    if (data == NULL) {
        return NULL;
    }
    while (FinishFileLoad(data) == NULL) {
    }
    return data;
}

NNSG2dBinaryFileHeader *StartFileLoad(char *path, s32 fromEnd) {
    char *mark;
    s32 index;
    s32 size;
    char fullPath[260];

    FindFreeFileSlot();
    MemsetWrapper(fullPath, 0, 0x100);
    StrcpyWrapper(fullPath, path);
    mark = StrstrWrapper(fullPath, gLanguageMark);
    if (mark != NULL) {
        *mark = GetLanguage() + 0x30;
    }
    index = FindFreeFileSlot();
    if (index == -1) {
        OS_Terminate();
    }
    MemsetWrapper(&gFileSlots[index], 0, 0x50);
    FS_InitFile((FSFile *) &gFileSlots[index].mFile);
    if (FS_OpenFile((FSFile *) &gFileSlots[index].mFile, (char *) fullPath) != 0) {
        size = gFileSlots[index].mFile.mProp.p.mUnk_08 - gFileSlots[index].mFile.mProp.p.mUnk_04;
        if (fromEnd == 0) {
            gFileSlots[index].mData = AllocMemory(size, 0, 0x10);
        } else {
            gFileSlots[index].mData = AllocMemory(size, 0, -0x10);
        }
        FS_ReadFile(&gFileSlots[index].mFile, gFileSlots[index].mData, size);
        gFileSlots[index].mUsed = TRUE;
    }
    return gFileSlots[index].mData;
}

NNSG2dBinaryFileHeader *FinishFileLoad(NNSG2dBinaryFileHeader *data) {
    s32 index;
    s32 busy;

    index = FindFileSlot(data);
    if (index != -1) {
        busy = (gFileSlots[index].mFile.mStat & 1) ? 1 : 0;
        if (busy == 0) {
            FS_CloseFile(&gFileSlots[index].mFile);
            return data;
        }
    }
    return NULL;
}

void FreeFile(void *data) {
    s32 index;

    index = FindFileSlot(data);
    if (index == -1) {
        return;
    }
    if (gFileSlots[index].mData != NULL) {
        FreeMemory(gFileSlots[index].mData);
        gFileSlots[index].mData = NULL;
    }
    gFileSlots[index].mUsed = FALSE;
}

void FreeFileAndClearPointer(s32 *dataSlot) {
    s32 index;

    index = FindFileSlot((NNSG2dBinaryFileHeader *) (*dataSlot));
    if (index == -1) {
        return;
    }
    if (gFileSlots[index].mData != NULL) {
        FreeMemory(gFileSlots[index].mData);
        gFileSlots[index].mData = NULL;
    }
    *dataSlot = 0;
    gFileSlots[index].mUsed = FALSE;
}

s32 FindFreeFileSlot(void) {
    struct FileSlot *slot;
    s32 index;

    slot = gFileSlots;
    index = 0;
    do {
        if (slot->mUsed == FALSE) {
            return index;
        }
        index++;
        slot++;
    } while (index < 0x28);
    return -1;
}

s32 FindFileSlot(NNSG2dBinaryFileHeader *data) {
    s32 index;
    struct FileSlot *slot;

    slot = gFileSlots;
    index = 0;
    do {
        if (slot->mData == data) {
            return index;
        }
        index++;
        slot++;
    } while (index < 0x28);
    return -1;
}

void SetBrightness(s32 level) {
    SetMainBrightness(level);
    SetSubBrightness(level);
}

void SetMainBrightness(s32 level) {
    gMainBrightness = level;
    GXx_SetMasterBrightness_(&reg_GX_MASTER_BRIGHT, level);
}

void SetSubBrightness(s32 level) {
    gSubBrightness = level;
    GXx_SetMasterBrightness_(&reg_GXS_DB_MASTER_BRIGHT, level);
}

void AdvanceFadeIn(void) {
    struct FadeInWork *task;
    s32 subLevel;

    task = GetCurrentTask();
    if (task->mFadeFrames == 0) {
        gFadingIn = TRUE;
        task->mFadeFrames = 1;
        task->mExitFunc = ExitFadeIn;
    }
    if (task->mFadeInterval != 0) {
        task->mFadeFrames = task->mFadeFrames + 1;
        if (task->mFadeFrames % task->mFadeInterval != 0) {
            return;
        }
    }
    subLevel = gSubBrightness - 1;
    gMainBrightness = gMainBrightness - 1;
    gSubBrightness = subLevel;
    ClampS8(&gMainBrightness, -0x10, 0x10);
    ClampS8(&gSubBrightness, -0x10, 0x10);
    GXx_SetMasterBrightness_(&reg_GX_MASTER_BRIGHT, gMainBrightness);
    GXx_SetMasterBrightness_(&reg_GXS_DB_MASTER_BRIGHT, gSubBrightness);
    if (gMainBrightness <= 0) {
        task->mFinished = TRUE;
    }
}

void ExitFadeIn(void) {
    gFadingIn = FALSE;
    gMainBrightness = 0;
    gSubBrightness = 0;
}

BOOL IsFadingIn(void) {
    return gFadingIn;
}

s32 AdvanceFadeOut(void) {
    s32 mainLevel;
    s32 subLevel;
    s32 subNow;
    s32 lower;

    mainLevel = gMainBrightness;
    if (mainLevel < 0x10) {
        gMainBrightness = mainLevel + 1;
    }
    subLevel = gSubBrightness;
    if (subLevel < 0x10) {
        gSubBrightness = subLevel + 1;
    }
    ClampS8(&gMainBrightness, -0x10, 0x10);
    ClampS8(&gSubBrightness, -0x10, 0x10);
    GXx_SetMasterBrightness_(&reg_GX_MASTER_BRIGHT, gMainBrightness);
    GXx_SetMasterBrightness_(&reg_GXS_DB_MASTER_BRIGHT, gSubBrightness);
    subNow = gSubBrightness;
    lower = gMainBrightness;
    if (lower >= subNow) {
        lower = subNow;
    }
    return lower;
}

s32 AdvanceScreenFadeIn(s32 screens) {
    s32 brightness;
    s32 mainLevel;
    s32 subLevel;

    brightness = gMainBrightness;
    if (IsFadingIn() == 0) {
        if ((screens & FADE_SCREEN_MAIN) != 0) {
            mainLevel = gMainBrightness;
            if (mainLevel > 0) {
                gMainBrightness = mainLevel - 1;
            }
            ClampS8(&gMainBrightness, -0x10, 0x10);
            GXx_SetMasterBrightness_(&reg_GX_MASTER_BRIGHT, gMainBrightness);
            brightness = gMainBrightness;
        }
        if ((screens & FADE_SCREEN_SUB) != 0) {
            subLevel = gSubBrightness;
            if (subLevel > 0) {
                gSubBrightness = subLevel - 1;
            }
            ClampS8(&gSubBrightness, -0x10, 0x10);
            GXx_SetMasterBrightness_(&reg_GXS_DB_MASTER_BRIGHT, gSubBrightness);
            brightness = gSubBrightness;
        }
    }
    return brightness;
}

void InitShapePointers(void) {
    data_020e82a4 = gShapes;
    gShapesStart = gShapes;
    data_020e82a8 = &gMainBrightness;
}

void DrawAllShapes(void) {
    s32 index;
    struct Shape *shape;

    G3X_Reset();
    index = 0;
    *(volatile s32 *) 0x4000440 = index;
    *(volatile s32 *) 0x4000454 = index;
    *(volatile s32 *) 0x4000440 = 2;
    *(volatile s32 *) 0x4000454 = index;
    shape = gShapes;
    *(volatile s32 *) 0x4000444 = index;
    do {
        if (shape->mKind != 0) {
            DrawShape(shape);
        }
        index++;
        shape++;
    } while (index < 4);
    *(volatile s32 *) 0x4000448 = 1;
    SetupOrthoProjection();
}

static inline void SendVertex16(s16 x, s16 y, s16 z) {
    *(volatile u32 *) 0x400048c = (u32) ((u16) x | ((u16) y << 0x10));
    *(volatile s32 *) 0x400048c = (u16) z;
}

void DrawShape(struct Shape *shape) {
    s16 left;
    s16 top;
    s16 right;
    s16 bottom;

    if (IsShapeDrawable(shape) != 0) {
        *(volatile s32 *) 0x40004a4 = (shape->mAlpha << 0x10) | ((shape->mPolygonId << 0x18) | 0xc0);
        left = (shape->mLeft - 0x80 << 0xc) / 0x80;
        top = (0x60 - shape->mTop << 0xc) / 0x60;
        right = (shape->mRight - 0x80 << 0xc) / 0x80;
        bottom = (0x60 - shape->mBottom << 0xc) / 0x60;
        switch (shape->mKind) {
            case SHAPE_LINE:
                *(volatile s32 *) 0x4000500 = 0;
                *(volatile s32 *) 0x4000480 = shape->mTopLeftColor;
                SendVertex16(left, top, 0);
                *(volatile s32 *) 0x4000480 = shape->mTopRightColor;
                SendVertex16(right, bottom, 0);
                *(volatile s32 *) 0x4000480 = 0;
                SendVertex16(left, top, 1);
                *(volatile s32 *) 0x4000504 = 0;
                break;
            case SHAPE_RECT:
                *(volatile s32 *) 0x4000500 = 1;
                *(volatile s32 *) 0x4000480 = shape->mTopLeftColor;
                SendVertex16(left, top, 0);
                *(volatile s32 *) 0x4000480 = shape->mTopRightColor;
                SendVertex16(right, top, 0);
                *(volatile s32 *) 0x4000480 = shape->mBottomRightColor;
                SendVertex16(right, bottom, 0);
                *(volatile s32 *) 0x4000480 = shape->mBottomLeftColor;
                SendVertex16(left, bottom, 0);
                *(volatile s32 *) 0x4000504 = 0;
                break;
        }
    }
    if ((shape->mFlags & SHAPE_FREE) == 0) {
        return;
    }
    FreeShapeAndClearPointer(&shape);
}
