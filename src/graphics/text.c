#include "graphics/text.h"
#include "cell_and_animation_bank_unpack.h"
#include "cell_bank_file_unpack.h"
#include "screen_and_palette_unpack.h"
#include "system/task_and_memory_block.h"
#include "wireless/wireless_session.h"
#include "cooking/recipes_and_cooking_progress.h"
#include "menu/step_select.h"
#include "graphics/picture.h"
#include "graphics/shapes_display_and_picture_setup.h"
#include "graphics/shape_drawing.h"
#include "system/text_lines_files_and_fades.h"
#include "system/sound_playback.h"
#include "system/game_init_scene_change_and_save_data.h"
#include "system/changed_save_write_and_language.h"
#include "system/task_list_save_and_start_up.h"
#include "system/memory_and_string_wrappers.h"
#include "system/touch.h"
#include "steps/cut.h"
#include "system/random_font_files_and_number_text.h"
#include "graphics/vram_pool.h"

#define TEXT_CHAR_BOUNCE_DONE 4

#define TEXT_USED 1
#define TEXT_ALL_SHOWN 2

struct PictureFiles *gFontFiles[3];

NNSG2dBinaryFileHeader *LoadNcerFile(char *path, void *cells, s32 fromEnd) {
    NNSG2dBinaryFileHeader *data;

    data = LoadFile(path, fromEnd);
    if (data == NULL) {
        return NULL;
    }
    UnpackCellBankFile(data, cells);
    return data;
}

NNSG2dBinaryFileHeader *LoadNanrFile(char *path, void *cellAnims, s32 fromEnd) {
    NNSG2dBinaryFileHeader *data;

    data = LoadFile(path, fromEnd);
    if (data == NULL) {
        return NULL;
    }
    UnpackAnimBankFileWrapper(data, cellAnims);
    return data;
}

struct PictureFiles *GetFontFiles(s32 target) {
    return gFontFiles[target];
}

s32 FindFreeTextEntry(s32 pictureKind) {
    s32 index;
    struct TextEntry *text;
    s32 k = pictureKind - 3;

    for (index = 1; index < 0x14; index++) {
        text = &gTextTables[k].mEntries[index];
        if (text->mStatus == 0 && text->mChars[0].mMoveInterval == 0) {
            return index;
        }
    }
    return -1;
}

void ResetTextModeAndAddFlags(s32 pictureKind, s32 textIndex, s32 flags) {
    s32 index;
    s32 tableIndex = pictureKind - 3;

    if (textIndex < 0) {
        return;
    }
    for (index = 0; index < gTextTables[tableIndex].mEntries[textIndex].mCharCount; index++) {
        SetPictureObjMode(gTextTables[tableIndex].mEntries[textIndex].mChars[index].mPicture, 0);
        gTextTables[tableIndex].mEntries[textIndex].mChars[index].mPicture->mFlags |= flags;
    }
}

void SetTextsVisible(s32 pictureKind, s32 visible) {
    s32 textIndex;
    s32 charIndex;
    s32 tableIndex = pictureKind - 3;
    u16 alphas[2] = {0, 0x1f};

    for (textIndex = 0; textIndex < 0x14; textIndex++) {
        if (gTextTables[tableIndex].mEntries[textIndex].mStatus != 0) {
            for (charIndex = 0; charIndex < gTextTables[tableIndex].mEntries[textIndex].mCharCount; charIndex++) {
                gTextTables[tableIndex].mEntries[textIndex].mChars[charIndex].mPicture->mAlpha = alphas[visible];
            }
        }
    }
}

char gNumberString[16] = "????????????";

void DeleteTextsOfKind(s32 pictureKind) {
    s32 kindEnd;
    s32 tableIndex;
    s32 index;
    struct TextEntry *text;

    kindEnd = pictureKind + 1;
    tableIndex = pictureKind - 3;
    if (pictureKind >= kindEnd) {
        return;
    }
    index = 0;
    text = gTextTables[tableIndex].mEntries;
    do {
        DeleteText(pictureKind, index);
        index++;
        text->mStatus = 0;
        text++;
    } while (index < 0x14);
}

void DeleteAllTexts(void) {
    DeleteTextsOfKind(PICTURE_KIND_MAIN);
    DeleteTextsOfKind(PICTURE_KIND_SUB);
}

void DeleteText(s32 pictureKind, s32 textIndex) {
    s32 index;
    s32 tableIndex = pictureKind - 3;

    if (gTextTables[tableIndex].mEntries[textIndex].mStatus == 0) {
        return;
    }
    for (index = 0; index < gTextTables[tableIndex].mEntries[textIndex].mCharCount; index++) {
        FreePictureAndClearPointer((&gTextTables[tableIndex].mEntries[textIndex].mChars[index].mPicture));
    }
    gTextTables[tableIndex].mEntries[textIndex].mStatus = 0;
    MemsetWrapper(&gTextTables[tableIndex].mEntries[textIndex], 0, 0x96c);
}

void AdvanceTextReveal(void) {
    struct TextRevealWork *task;
    struct TextEntry *text;
    s32 delay;
    s32 frames;
    s32 index;
    s32 count;
    s32 nextIndex;

    task = GetCurrentTask();
    text = task->mText;
    if (text->mStatus == 0) {
        task->mFinished = TRUE;
        return;
    }
    task->mRevealFrames = task->mRevealFrames + 1;
    delay = text->mRevealDelay;
    frames = task->mRevealFrames;
    if (frames < delay) {
        return;
    }
    index = task->mNextChar;
    task->mNextChar = index + 1;
    text->mChars[(s16) index].mPicture->mAlpha = 0x1f;
    count = text->mCharCount;
    nextIndex = task->mNextChar;
    if (nextIndex >= count) {
        task->mFinished = TRUE;
        text->mStatus = TEXT_ALL_SHOWN;
    }
}

void InsertNumber(char *text, s32 number) {
    s32 tail = 0;
    u32 length;
    u32 index;
    u32 from;
    u32 digit;
    u32 digitCount;
    char *digitText;
    char copy[240];

    length = StrlenWrapper(text);
    MemsetWrapper(copy, 0, 0xf0);
    for (from = 0; from < length; from++) {
        copy[from] = text[from];
    }
    for (index = 0; index < length; index++) {
        if (copy[index] == 'n') {
            digitText = BuildNumberString(number);
            digitCount = StrlenWrapper(digitText);
            for (digit = 0; digit < digitCount; digit++) {
                text[index + digit] = digitText[digit];
            }
            from = index + 1;
            index += digit;
            for (; from < length; from++) {
                text[index + tail] = copy[from];
                tail++;
            }
            return;
        }
    }
}

char *BuildNumberString(s32 number) {
    s32 digit;
    char *digits[10] = {"0", "1", "2", "3", "4", "5", "6", "7", "8", "9"};
    char *buffer = gNumberString;
    s32 divisor = 1;

    while (number / divisor > 0) {
        divisor = divisor * 10;
    }
    divisor = divisor / 10;
    MemsetWrapper(buffer, 0, 4);
    if (number == 0) {
        StrcatWrapper(buffer, digits[0]);
    } else if (number > 0) {
        while (TRUE) {
            digit = number / divisor;
            StrcatWrapper(buffer, digits[digit % 10]);
            if (divisor <= 1) {
                break;
            }
            divisor = divisor / 10;
        }
    }
    return buffer;
}

void StartTextBounce(s32 pictureKind, s32 textIndex) {
    s32 index;
    s32 tableIndex = pictureKind - 3;

    for (index = 0; index < gTextTables[tableIndex].mEntries[textIndex].mCharCount; index++) {
        SetupCharBounce(&gTextTables[tableIndex].mEntries[textIndex], index);
    }
    gTextTables[tableIndex].mEntries[textIndex].mLoopsBounce = 1;
    AddTaskWithArg(AdvanceTextBounce, 0x10, &gTextTables[tableIndex].mEntries[textIndex])->mExitCallback =
        ClearTextChars;
}

void ClearTextChars(struct TextClearWork *task) {
    MemsetWrapper(task->mText->mChars, 0, 0x960);
}

void SetupCharBounce(struct TextEntry *text, s32 index) {
    struct TextChar *textChar;
    struct RandomState *random;
    u16 roll;
    struct RandomState *delayRandom;
    struct RandomState *intervalRandom;
    struct RandomState *coinRandom;
    s32 leadDelay;

    textChar = &text->mChars[index];
    textChar->mFromY = textChar->mPicture->mY;
    textChar->mToY = textChar->mPicture->mY - 6;
    textChar->mYPerMove = 1;
    textChar->mDelayFrames = 0;
    textChar->mUnk_05 = 1;
    textChar->mIndex = index;
    if (textChar->mBounceLegs != 0) {
        if (index == 0) {
            if (text->mChars[text->mCharCount - 1].mBounceLegs == TEXT_CHAR_BOUNCE_DONE) {
                random = GetRandomState();
                random->mValue = random->mMultiplier * random->mValue + random->mIncrement;
                roll = (u32) ((random->mValue >> 0x10) * 0xa) >> 0x10;
                if (roll % 3 == 0) {
                    delayRandom = GetRandomState();
                    delayRandom->mValue = delayRandom->mMultiplier * delayRandom->mValue + delayRandom->mIncrement;
                    textChar->mDelay = (u16) ((u32) ((delayRandom->mValue >> 0x10) * 0x3c) >> 0x10) + 0x10;
                    intervalRandom = GetRandomState();
                    intervalRandom->mValue =
                        intervalRandom->mMultiplier * intervalRandom->mValue + intervalRandom->mIncrement;
                    if ((u16) ((u32) ((intervalRandom->mValue >> 0x10) * 3) >> 0x10) != 0) {
                        textChar->mMoveInterval = 2;
                    } else {
                        coinRandom = GetRandomState();
                        coinRandom->mValue = coinRandom->mMultiplier * coinRandom->mValue + coinRandom->mIncrement;
                        textChar->mMoveInterval = (u16) ((u32) ((coinRandom->mValue >> 0x10) * 2) >> 0x10) + 1;
                    }
                    textChar->mDelayFrames = 0;
                    textChar->mBounceLegs = 0;
                    return;
                }
            }
            textChar->mDelay = 0;
        } else {
            leadDelay = text->mChars[0].mDelay;
            if (leadDelay != 0) {
                textChar->mDelay = leadDelay + (index << 2);
                textChar->mMoveInterval = text->mChars[0].mMoveInterval;
                textChar->mDelayFrames = 0;
                textChar->mBounceLegs = 0;
                return;
            }
        }
        textChar->mDelay = 0;
        return;
    }
    textChar->mDelay = (index << 2) + 0xa;
}

void AdvanceTextBounce(void) {
    s32 index;
    struct TextBounceWork *task;
    struct TextEntry *text;
    s32 swapY;

    task = GetCurrentTask();
    text = task->mText;
    if (text->mStatus == 0) {
        task->mFinished = TRUE;
        return;
    }
    for (index = 0; index < text->mCharCount; index++) {
        if (text->mChars[index].mBounceLegs == TEXT_CHAR_BOUNCE_DONE) {
            SetupCharBounce(text, index);
            continue;
        }
        if (text->mChars[index].mDelayFrames > text->mChars[index].mDelay &&
            task->mBounceFrames % text->mChars[index].mMoveInterval == 0) {
            if (text->mChars[index].mFromY > text->mChars[index].mToY) {
                text->mChars[index].mPicture->mY -= text->mChars[index].mYPerMove;
                if (text->mChars[index].mPicture->mY <= text->mChars[index].mToY) {
                    text->mChars[index].mPicture->mY = text->mChars[index].mToY;
                    if (text->mChars[index].mBounceLegs >= 3) {
                        text->mChars[index].mBounceLegs = TEXT_CHAR_BOUNCE_DONE;
                        if (text->mLoopsBounce == 0) {
                            if (index == text->mCharCount - 1) {
                                task->mFinished = TRUE;
                            }
                        } else {
                            SetupCharBounce(text, index);
                        }
                    } else {
                        text->mChars[index].mBounceLegs++;
                        swapY = text->mChars[index].mFromY;
                        text->mChars[index].mFromY = text->mChars[index].mToY;
                        text->mChars[index].mToY = swapY;
                    }
                }
            } else {
                text->mChars[index].mPicture->mY += text->mChars[index].mYPerMove;
                if (text->mChars[index].mPicture->mY >= text->mChars[index].mToY) {
                    text->mChars[index].mPicture->mY = text->mChars[index].mToY;
                    if (text->mChars[index].mBounceLegs >= 3) {
                        text->mChars[index].mBounceLegs = TEXT_CHAR_BOUNCE_DONE;
                        if (text->mLoopsBounce == 0) {
                            if (index == text->mCharCount - 1) {
                                task->mFinished = TRUE;
                            }
                        } else {
                            SetupCharBounce(text, index);
                        }
                    } else {
                        text->mChars[index].mBounceLegs++;
                        swapY = text->mChars[index].mFromY;
                        text->mChars[index].mFromY = text->mChars[index].mToY;
                        text->mChars[index].mToY = swapY;
                    }
                }
            }
        }
        text->mChars[index].mDelayFrames++;
    }
    task->mBounceFrames++;
}

s32 CreateTextFromParams(struct TextParams *params, void *font) {
    s32 textIndex;

    textIndex = CreateText(params->mPictureKind, params->mX, params->mY, params->mPriority, font,
                           (u8 *) params->mString, params->mRevealDelay, params->mCharWidth, params->mCentered);
    if (params->mBounces == 1) {
        StartTextBounce(params->mPictureKind, textIndex);
    }
    ResetTextModeAndAddFlags(params->mPictureKind, textIndex, PICTURE_KEEP_LOOK);
    return textIndex;
}

s32 CreateText(s32 pictureKind, s16 x, s16 y, s16 priority, void *font, u8 *text, s32 revealDelay, s32 charWidth,
               s32 centered) {
    s32 scanLine = 0;
    s32 line = 0;
    s32 textIndex;
    s32 length;
    s32 tableIndex = pictureKind - 3;
    char lineText[240];

    textIndex = FindFreeTextEntry(pictureKind);
    if (textIndex == -1) {
        return textIndex;
    }
    gTextTables[tableIndex].mEntries[textIndex].mStatus = TEXT_USED;
    gTextTables[tableIndex].mEntries[textIndex].mRevealDelay = revealDelay;
    gTextTables[tableIndex].mEntries[textIndex].mPictureKind = pictureKind;
    gTextTables[tableIndex].mEntries[textIndex].mCharCount = 0;
    while (TRUE) {
        MemsetWrapper(lineText, 0, 0xf0);
        length = 0;
        while (scanLine <= line) {
            if (*(s8 *) text == 0) {
                break;
            }
            if (*(s8 *) text == '$' || *(s8 *) text == '\n') {
                if (*(s8 *) text == '\n') {
                    text++;
                }
                scanLine++;
                text++;
                if (lineText[length] == ' ') {
                    lineText[length] = 0;
                }
            }
            if (scanLine == line) {
                if (length == 0 && *(s8 *) text == ' ') {
                    text++;
                    continue;
                }
                lineText[length] = *(s8 *) text;
                length++;
            }
            if (scanLine > line) {
                break;
            }
            text++;
        }
        if (length == 0) {
            break;
        }
        CreateTextLine(pictureKind, x, y, priority, font, (u8 *) lineText, revealDelay, charWidth, centered, textIndex);
        y = (s16) (y + 0x11);
        line++;
    }
    if (revealDelay >= 0) {
        AddTaskWithArg(AdvanceTextReveal, 0x10, &gTextTables[tableIndex].mEntries[textIndex]);
    }
    return textIndex;
}
