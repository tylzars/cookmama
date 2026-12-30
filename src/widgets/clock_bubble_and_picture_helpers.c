#include "widgets/clock_bubble_and_picture_helpers.h"
#include "steps/slice.h"
#include "file_path_and_open_close_commands.h"
#include "system/task_and_memory_block.h"
#include "steps/pour_pot.h"
#include "menu/step_select.h"
#include "graphics/picture.h"
#include "graphics/text.h"
#include "system/sound_renderers_memory_and_picture_loading.h"
#include "system/sound_playback.h"
#include "system/game_init_scene_change_and_save_data.h"
#include "system/changed_save_write_and_language.h"
#include "system/task_list_save_and_start_up.h"
#include "steps/pan_fry_roll_egg.h"
#include "steps/tenderize.h"
#include "steps/melt_butter.h"
#include "cell_data_lookup.h"
#include "formatted_print_and_word_locking.h"
#include "fixed_arctangent.h"
#include "steps/separate_sprouts.h"
#include "menu/clamp_press_helpers_and_info_menu.h"
#include "graphics/shapes_display_and_picture_setup.h"
#include "graphics/shape_drawing.h"
#include "system/text_lines_files_and_fades.h"
#include "steps/stew.h"
#include "steps/pan_fry.h"
#include "steps/deep_fry.h"
#include "system/memory_and_string_wrappers.h"
#include "system/touch.h"
#include "registers.h"
#include "cooking/cooking_state_and_save_data.h"
#include "cooking/recipes_and_cooking_progress.h"
#include "menu/error_screen.h"
#include "menu/result.h"

#define BUBBLE_SHOWN 4
#define BUBBLE_HIDING 8
#define BUBBLE_HAS_TEXT 0x10
#define BUBBLE_CLOSED 0x40

#define COOK_U_HAS_CLOCK 1
#define COOK_U_HAS_BUBBLE 2

struct PictureFiles gCookUFiles;
struct PictureFiles gBubbleFiles;
struct PictureFiles gMess02Files;
struct CookUPictures gCookUPictures;
s32 gClockState;
void (*gNextSceneFunc)();
s32 gBubbleTextIndex;
struct BubbleWork *gBubbleWork;
s32 gCookUFlags;
s16 gClockFrames;
s16 gClockFrameCount;

void LoadCookUBackgrounds(void) {
    struct CookingState *cooking;
    s32 gameKind;
    struct BackgroundFileNames backgrounds[5] = {
        {{7, "data/com/bg/cook_U_BG00.NCGR", 0, "data/com/bg/cook_U_BG00.NSCR"}, 0, 0, 2},
        {{6, "data/com/bg/cook_U_BG00.NCGR", 0, "data/com/bg/cook_U_BG02.NSCR"}, 0, 6, 6},
        {{5, "data/com/bg/cook_U_BG00.NCGR", "data/com/bg/cook_U_BG00.NCLR", "data/com/bg/cook_U_BG01.NSCR"}, 0, 8, 10},
        {{5, "data/com/bg/cook_U_BG00.NCGR", "data/com/bg/cook_U_BG00.NCLR", "data/com/bg/cook_U_BG03.NSCR"}, 0, 8, 10},
        {{5, "data/com/bg/cook_U_BG00.NCGR", "data/com/bg/cook_U_BG00.NCLR", "data/com/bg/cook_U_BG04.NSCR"}, 0, 8, 10},
    };

    cooking = GetCooking();
    LoadBackground(&backgrounds[0], NULL);
    LoadBackground(&backgrounds[1], NULL);
    gameKind = cooking->mStepInfo->mGameKind;
    if (gameKind == GAME_KIND_CUT || gameKind == GAME_KIND_PAN_FRY || gameKind == GAME_KIND_STEW ||
        gameKind == GAME_KIND_WASH_RICE || gameKind == GAME_KIND_KNEAD || gameKind == GAME_KIND_CHOP ||
        gameKind == GAME_KIND_PAN_FRY_EGG || gameKind == GAME_KIND_PAN_FRY_ROLL_EGG ||
        gameKind == GAME_KIND_SEPARATE_STOCK || gameKind == GAME_KIND_SEPARATE_YOLK ||
        gameKind == GAME_KIND_TENDERIZE || gameKind == GAME_KIND_POUND_RICE || gameKind == GAME_KIND_ADD_FLAVORING) {
        LoadBackground(&backgrounds[2], NULL);
    } else if (gameKind == GAME_KIND_ADD_INGREDIENTS) {
        LoadBackground(&backgrounds[4], NULL);
    } else {
        LoadBackground(&backgrounds[3], NULL);
    }
    reg_GXS_DB_DISPCNT = (reg_GXS_DB_DISPCNT & ~DISPLAY_PLANES_MASK) |
                         (DISPLAY_PLANE_BG1 | DISPLAY_PLANE_BG2 | DISPLAY_PLANE_BG3 | DISPLAY_PLANE_OBJ);
}

void CreateCookUPictures(s32 flags) {
    struct PictureFileNames *names;
    struct PictureFileNames cookNames = {
        {2, "data/com/obj/cook_U_oj00.NCGR", 0, "data/com/obj/cook_U_oj00.NCER", "data/com/obj/cook_U_oj00.NANR"}};
    struct PictureFileNames messNames = {
        {0, 0, "data/com/obj/MG_mess02.NCBR", "data/com/obj/MG_mess02.NCER", 0, "data/com/obj/MG_mess02.NCLR"}};

    names = &cookNames;
    LoadPictureFiles(names, &gCookUFiles);
    LoadPictureFiles(&messNames, &gMess02Files);
    LoadPaletteRange(1, 2, 5, 3, "data/com/obj/cook_U_oj00.NCLR");
    gCookUPictures.mClockPlateSprite = CreatePicture(PICTURE_KIND_SUB, &gCookUFiles, 0, -1, 0);
    PlacePicture(gCookUPictures.mClockPlateSprite, 0x80, 0x60, 1);
    gCookUPictures.mForkSprite = CreatePicture(PICTURE_KIND_SUB, &gCookUFiles, -1, 4, 0);
    PlacePicture(gCookUPictures.mForkSprite, 0x80, 0x60, 1);
    gCookUPictures.mKnifeSprite = CreatePicture(PICTURE_KIND_SUB, &gCookUFiles, -1, 5, 0);
    PlacePicture(gCookUPictures.mKnifeSprite, 0x80, 0x60, 1);
    gCookUPictures.mEyeSprite = CreatePicture(PICTURE_KIND_SUB, &gCookUFiles, -1, 3, PICTURE_KEEP_LOOK);
    PlacePicture(gCookUPictures.mEyeSprite, 0x80, 0x60, 2);
    gCookUFlags = flags;
    AddTask(NopCookUTask, 0x15)->mExitCallback = ExitCookUTask;
}

void *GetCookUFiles(void) {
    return &gCookUFiles;
}

void *GetMess02Files(void) {
    return &gMess02Files;
}

s32 SetClockFrameCount(s32 frameCount) {
    gClockFrameCount = frameCount;
    return frameCount;
}

s32 SetClockState(s32 state) {
    gClockState = state;
    return state;
}

s32 GetClockState(void) {
    return gClockState;
}

void AddClockFrames(s32 frames) {
    gClockFrames = gClockFrames + frames;
}

s32 GetClockFrames(void) {
    return gClockFrames;
}

void SetClockFrames(s32 frames) {
    s32 frameCount;

    frameCount = gClockFrameCount;
    gClockFrames = frames;
    gCookUPictures.mClockSprite->mAngle = (frames << 0x10) / frameCount;
}

void InitClock(void) {
    void (**updateCallback)();
    void *sprite;

    updateCallback = GetCurrentTask();
    sprite = CreatePicture(PICTURE_KIND_SUB, &gCookUFiles, 1, -1, PICTURE_SCALED | PICTURE_ROTATED);
    gCookUPictures.mClockSprite = sprite;
    PlacePicture(sprite, 0x48, 0x48, 0);
    gCookUFlags = gCookUFlags | COOK_U_HAS_CLOCK;
    gClockFrames = 0;
    *updateCallback = UpdateClock;
}

void UpdateClock(void) {
    s32 frameCount;
    s32 fullCount;
    s32 tripleCount;

    GetCurrentTask();
    if (gClockState != CLOCK_RUNNING) {
        return;
    }
    gClockFrames = gClockFrames + 1;
    if (gClockFrames == 2) {
        StopSound(0xe);
        PlaySoundEffect(0xe);
    }
    frameCount = gClockFrameCount;
    if (gClockFrames > frameCount) {
        gClockFrames = frameCount;
    }
    gCookUPictures.mClockSprite->mAngle = (gClockFrames << 0x10) / frameCount;
    fullCount = gClockFrameCount;
    if (gClockFrames == fullCount / 2) {
        StopSound(0xe);
        StopSound(0xf);
        PlaySoundEffect(0xf);
    }
    tripleCount = (s16) gClockFrameCount * 3;
    if (gClockFrames == tripleCount / 4) {
        StopSound(0xf);
        StopSound(0x10);
        PlaySoundEffect(0x10);
    }
    if (gClockFrames < gClockFrameCount) {
        return;
    }
    StopSound(0x10);
    gCookUPictures.mClockSprite->mAngle = 0;
    gClockState = CLOCK_TIME_UP;
}

void UpdateSceneRequest(void) {
    struct SceneTask *task;
    void (*nextScene)();

    task = GetCurrentTask();
    nextScene = gNextSceneFunc;
    if (nextScene != NULL) {
        task->mNextSceneFunc = nextScene;
        task->mUpdateCallback = FadeOutToNextScene;
        gNextSceneFunc = NULL;
    }
}

void RequestNextScene(void (*nextScene)()) {
    gNextSceneFunc = nextScene;
}

void InitBubble(void *fontFiles) {
    struct PictureFileNames *names;
    struct Picture *sprite;
    struct Picture *scaled;
    struct BubbleWork *bubble;
    struct PictureFileNames pictureNames = {
        {2, "data/tonaki/obj/MG039_up00.NCGR", 0, "data/tonaki/obj/MG039_up00.NCER"}};

    names = &pictureNames;
    LoadPictureFiles(names, &gBubbleFiles);
    LoadPaletteRange(1, 2, 0, 2, "data/tonaki/obj/MG039_up00.NCLR");
    sprite = CreatePicture(PICTURE_KIND_SUB, &gBubbleFiles, 0, -1, PICTURE_SCALED | PICTURE_SUB_OBJ_MODE);
    gCookUPictures.mBubbleSprite = sprite;
    PlacePicture(sprite, 0x80, 0x60, 1);
    gCookUPictures.mBubbleSprite->mScaleY = 0;
    scaled = gCookUPictures.mBubbleSprite;
    scaled->mScaleX = scaled->mScaleY;
    gCookUPictures.mBubbleSprite->mAlpha = 0;
    gCookUFlags = gCookUFlags | COOK_U_HAS_BUBBLE;
    bubble = (struct BubbleWork *) AddTask(UpdateBubble, 0x15);
    gBubbleWork = bubble;
    bubble->mFontFiles = fontFiles;
    gBubbleWork->mFlags = 0;
    gBubbleWork->mExitCallback = ExitBubble;
}

void ShowBubble(char *text) {
    struct BubbleWork *bubble;
    s32 flags;
    struct BubbleWork *task;

    bubble = gBubbleWork;
    flags = bubble->mFlags;
    if ((flags & BUBBLE_CLOSED) != 0) {
        bubble->mFlags = flags & 0xffbf;
    } else if ((flags & BUBBLE_SHOWN) != 0) {
        SetBubbleText(text);
        return;
    }
    gBubbleWork->mText = text;
    task = gBubbleWork;
    task->mFlags = task->mFlags | BUBBLE_SHOWN;
    gCookUPictures.mBubbleSprite->mAlpha = 0x1f;
}

void HideBubble(void) {
    struct BubbleWork *bubble;

    bubble = gBubbleWork;
    bubble->mFlags = bubble->mFlags | BUBBLE_HIDING;
}

void UpdateBubble(void) {
    s32 flags;
    struct BubbleWork *bubble;
    struct Picture *sprite;
    s32 scale;
    u16 clampedScale;
    struct Picture *shrinking;
    struct Picture *shrunk;
    struct BubbleWork *hidden;
    struct BubbleWork *unshown;
    struct BubbleWork *closed;
    struct Picture *growing;
    struct Picture *growingY;
    struct Picture *grown;
    struct Picture *fullSprite;

    flags = gBubbleWork->mFlags;
    if ((flags & BUBBLE_HIDING) != 0 && (flags & BUBBLE_CLOSED) == 0) {
        if ((flags & BUBBLE_HAS_TEXT) != 0) {
            DeleteText(PICTURE_KIND_SUB, gBubbleTextIndex);
            bubble = gBubbleWork;
            bubble->mFlags = bubble->mFlags & (0xffff ^ BUBBLE_HAS_TEXT);
        }
        sprite = gCookUPictures.mBubbleSprite;
        scale = sprite->mScaleX - 0x199;
        if (scale >= 0) {
            clampedScale = scale;
        } else {
            clampedScale = 0;
        }
        sprite->mScaleX = clampedScale;
        shrinking = gCookUPictures.mBubbleSprite;
        shrinking->mScaleY = shrinking->mScaleX;
        shrunk = gCookUPictures.mBubbleSprite;
        if (shrunk->mScaleX != 0) {
            return;
        }
        shrunk->mAlpha = 0;
        hidden = gBubbleWork;
        hidden->mFlags = hidden->mFlags & (0xffff ^ BUBBLE_HIDING);
        unshown = gBubbleWork;
        unshown->mFlags = unshown->mFlags & (0xffff ^ BUBBLE_SHOWN);
        closed = gBubbleWork;
        closed->mFlags = closed->mFlags | BUBBLE_CLOSED;
        return;
    }
    if ((flags & BUBBLE_SHOWN) == 0) {
        return;
    }
    if ((flags & BUBBLE_HAS_TEXT) != 0) {
        return;
    }
    growing = gCookUPictures.mBubbleSprite;
    growing->mScaleX = growing->mScaleX + 0x199;
    growingY = gCookUPictures.mBubbleSprite;
    growingY->mScaleY = growingY->mScaleX;
    grown = gCookUPictures.mBubbleSprite;
    if (grown->mScaleX < 0x1000) {
        return;
    }
    grown->mScaleY = 0x1000;
    fullSprite = gCookUPictures.mBubbleSprite;
    fullSprite->mScaleX = fullSprite->mScaleY;
    gBubbleTextIndex =
        CreateText(PICTURE_KIND_SUB, 0x1e, 0x7a, 0, gBubbleWork->mFontFiles, (u8 *) gBubbleWork->mText, 0, 0xe, 0);
    gBubbleWork->mFlags |= BUBBLE_HAS_TEXT;
}

void SetBubbleText(char *text) {
    if ((gBubbleWork->mFlags & BUBBLE_HAS_TEXT) == 0) {
        return;
    }
    DeleteText(PICTURE_KIND_SUB, gBubbleTextIndex);
    gBubbleTextIndex = CreateText(PICTURE_KIND_SUB, 0x1e, 0x7a, 0, gBubbleWork->mFontFiles, (u8 *) text, 0, 0xe, 0);
}

void ExitBubble(void) {
    DeleteText(PICTURE_KIND_SUB, gBubbleTextIndex);
    ReleasePictureFiles(&gBubbleFiles);
}

void NopCookUTask(void) {
    GetCurrentTask();
}

void ExitCookUTask(void) {
    s32 i;
    struct Picture **sprite;

    i = 0;
    sprite = &gCookUPictures.mClockPlateSprite;
    gClockState = i;
    do {
        FreePictureAndClearPointer(sprite);
        i++;
        sprite++;
    } while (i < 6);
    if ((gCookUFlags & COOK_U_HAS_BUBBLE) != 0) {
        ReleasePictureFiles(&gBubbleFiles);
    }
    ReleasePictureFiles(&gCookUFiles);
    ReleasePictureFiles(&gMess02Files);
    gCookUFlags = 0;
}

void FreeCookUPictures(void) {
    if ((gCookUFlags & COOK_U_HAS_CLOCK) != 0) {
        FreePictureAndClearPointer(&gCookUPictures.mClockSprite);
    }
    if ((gCookUFlags & COOK_U_HAS_BUBBLE) != 0) {
        FreePictureAndClearPointer(&gCookUPictures.mBubbleSprite);
        if ((gBubbleWork->mFlags & BUBBLE_HAS_TEXT) != 0) {
            DeleteText(PICTURE_KIND_SUB, gBubbleTextIndex);
        }
    }
    FreePictureAndClearPointer((struct Picture **) (&gCookUPictures));
    FreePictureAndClearPointer(&gCookUPictures.mForkSprite);
    FreePictureAndClearPointer(&gCookUPictures.mKnifeSprite);
    FreePictureAndClearPointer(&gCookUPictures.mEyeSprite);
}

void SetPictureFileNumber(struct PictureFileNames *names, s32 numberPos, s32 number) {
    s32 pos;
    char *bitmapName;
    char *charsName;
    char *cellsName;
    char *cellAnimsName;
    char *paletteName;

    pos = numberPos;
    if (number < 0) {
        return;
    }
    bitmapName = names->mSource.mNcbrName;
    if (number < 0xa) {
        pos++;
    }
    if (bitmapName != NULL) {
        if (!StrstrWrapper(bitmapName, "*")) {
            OS_SPrintf(names->mSource.mNcbrName + pos, "%d.NCBR", number);
        } else {
            OS_SPrintf(names->mSource.mNcbrName + pos, "%d*.NCBR", number);
        }
    }
    charsName = names->mSource.mCharsName;
    if (charsName != NULL) {
        if (!StrstrWrapper(charsName, "*")) {
            OS_SPrintf(names->mSource.mCharsName + pos, "%d.NCGR", number);
        } else {
            OS_SPrintf(names->mSource.mCharsName + pos, "%d*.NCGR", number);
        }
    }
    cellsName = names->mSource.mCellsName;
    if (cellsName != NULL) {
        if (!StrstrWrapper(cellsName, "*")) {
            OS_SPrintf(names->mSource.mCellsName + pos, "%d.NCER", number);
        } else {
            OS_SPrintf(names->mSource.mCellsName + pos, "%d*.NCER", number);
        }
    }
    cellAnimsName = names->mSource.mCellAnimsName;
    if (cellAnimsName != NULL) {
        if (!StrstrWrapper(cellAnimsName, "*")) {
            OS_SPrintf(names->mSource.mCellAnimsName + pos, "%d.NANR", number);
        } else {
            OS_SPrintf(names->mSource.mCellAnimsName + pos, "%d*.NANR", number);
        }
    }
    paletteName = names->mSource.mPaletteName;
    if (paletteName == NULL) {
        return;
    }
    if (!StrstrWrapper(paletteName, "*")) {
        OS_SPrintf(names->mSource.mPaletteName + pos, "%d.NCLR", number);
        return;
    }
    OS_SPrintf(names->mSource.mPaletteName + pos, "%d*.NCLR", number);
}

BOOL IsNearPictureDown(struct Picture *picture, s32 halfWidth, s32 halfHeight) {
    struct TouchState *touch;
    s16 x;
    s16 y;
    s16 *bounds;
    s32 width;
    s32 height;
    s32 left;
    s32 top;

    touch = GetTouch();
    if ((picture->mFlags & PICTURE_CELL_BOUNDS) != 0) {
        bounds = &NNS_G2dGetCellDataByIdx(picture->mFiles->mCells, picture->mImageIndex)->mMaxX;
        width = bounds[0] - bounds[2];
        if (width < 0) {
            width = -width;
        }
        height = bounds[1] - bounds[3];
        left = picture->mX + bounds[2];
        x = left + width;
        if (height < 0) {
            height = -height;
        }
        top = picture->mY + bounds[3];
        y = top + height;
    } else {
        x = picture->mX;
        y = picture->mY;
    }
    if (x - halfWidth <= touch->mX && touch->mX <= x + halfWidth && y - halfHeight <= touch->mY &&
        touch->mY <= y + halfHeight && touch->mTouch == 1) {
        return TRUE;
    }
    return FALSE;
}

BOOL IsNearPicturePressed(struct Picture *picture, s32 halfWidth, s32 halfHeight) {
    struct TouchPoint *touch;
    s16 x;
    s16 y;
    s16 *bounds;

    touch = GetPressedTouch();
    if ((picture->mFlags & PICTURE_CELL_BOUNDS) != 0) {
        bounds = &NNS_G2dGetCellDataByIdx(picture->mFiles->mCells, picture->mImageIndex)->mMaxX;
        x = picture->mX + bounds[0];
        y = picture->mY + bounds[1];
    } else {
        x = picture->mX;
        y = picture->mY;
    }
    if (x - halfWidth <= touch->mX && touch->mX <= x + halfWidth && y - halfHeight <= touch->mY &&
        touch->mY <= y + halfHeight && touch->mPressed == 1) {
        return TRUE;
    }
    return FALSE;
}

void SetPicturePrioritiesByY(struct Picture **pictures, s32 count, s32 first, s32 priority) {
    s32 i;
    s32 j;
    s32 swap;
    s32 order[50];

    for (i = 0; i < count; i++) {
        order[i] = i;
    }
    for (i = 0; i < count - 1; i++) {
        for (j = i + 1; j < count; j++) {
            if (pictures[first + order[i]]->mY < pictures[first + order[j]]->mY) {
                swap = order[i];
                order[i] = order[j];
                order[j] = swap;
            }
        }
    }
    for (i = 0; i < count; i++) {
        pictures[first + order[i]]->mPriority = priority++;
    }
}

void RecordStepResultWrapper(s32 result) {
    RecordStepResult(result);
}
