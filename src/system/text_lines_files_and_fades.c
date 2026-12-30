#include "system/text_lines_files_and_fades.h"
#include "display_init_mode_and_brightness.h"
#include "interrupt_handlers_and_enable_mask.h"
#include "terminate_by_endless_halt.h"
#include "file_read_and_seek.h"
#include "file_open_and_close.h"
#include "file_system_init.h"
#include "rom_table_preload.h"
#include "menu/clamp_press_helpers_and_info_menu.h"
#include "graphics/picture.h"
#include "graphics/text.h"
#include "system/sound_renderers_memory_and_picture_loading.h"
#include "system/task_list_save_and_start_up.h"
#include "system/changed_save_write_and_language.h"
#include "system/memory_and_string_wrappers.h"

struct TextTable gTextTables[2];

char gLanguageMark[4] = "*";

s8 gSubBrightness;
s8 gMainBrightness;
struct MemoryBlock *gFileTable;
s32 gFadingIn;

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
