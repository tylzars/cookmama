#include "steps/cook_amount.h"
#include "steps/coat_foods.h"
#include "file_path_and_open_close_commands.h"
#include "system/task_and_memory_block.h"
#include "wireless/wireless_session.h"
#include "menu/step_select.h"
#include "graphics/picture.h"
#include "graphics/shapes_display_and_picture_setup.h"
#include "graphics/shape_drawing.h"
#include "system/text_lines_files_and_fades.h"
#include "graphics/text.h"
#include "system/sound_renderers_memory_and_picture_loading.h"
#include "system/sound_playback.h"
#include "system/game_init_scene_change_and_save_data.h"
#include "system/changed_save_write_and_language.h"
#include "system/task_list_save_and_start_up.h"
#include "steps/tenderize.h"
#include "steps/stew.h"
#include "steps/melt_butter.h"
#include "widgets/clock_bubble_and_picture_helpers.h"
#include "steps/slice.h"
#include "steps/toss_pan.h"
#include "steps/deep_fry.h"
#include "system/touch.h"
#include "registers.h"
#include "formatted_print_and_word_locking.h"
#include "steps/separate_sprouts.h"
#include "menu/clamp_press_helpers_and_info_menu.h"
#include "steps/pan_fry.h"
#include "fixed_arctangent.h"
#include "steps/coat.h"
#include "steps/pour_pot.h"
#include "system/memory_and_string_wrappers.h"
#include "cooking/cooking_state_and_save_data.h"
#include "cooking/recipes_and_cooking_progress.h"
#include "menu/error_screen.h"
#include "widgets/yaji.h"
#include "system/microphone.h"
#include "system/keys.h"
#include "cooking/stage_message.h"
#include "steps/cut.h"
#include "system/random_font_files_and_number_text.h"
#include "graphics/vram_pool.h"
#include "menu/result.h"
#include "menu/title_menu_and_step_intro.h"

s32 gCookAmountPieceCounts[2] = {0xa, 5};

// No code reads it and the link drops it: only the order of this file's data shows it. Name and type are a guess.
static s16 gCookAmountUnused1[6] = {0};

// No code reads it and the link drops it: only the order of this file's data shows it. Name and type are a guess.
static s32 gCookAmountUnused2[5] = {0};

char gCookAmountMamaText[32];
struct StageProgress *gCookAmountStage;
s16 gCookAmountPieceInPan[10];
char gCookAmountNextText[32];
s32 gCookAmountVariant;

// 0: Ksp00
// 1: Sp10
// 2: Sp00
// 3: Sp01
// 4: MainFont
// 5: Font
struct PictureFiles gCookAmountFiles[6];

void CookAmountInit(void) {
    struct SceneTask *task;
    struct CookingState *cooking;
    s32 variant;

    task = GetCurrentTask();
    cooking = GetCooking();
    gCookAmountStage = &cooking->mStage;
    if (cooking->mCookMode != COOK_MODE_SINGLE_STEP) {
        variant = cooking->mStepVariant;
        if (variant >= 2) {
            variant = 1;
        }
        gCookAmountVariant = variant;
    } else {
        gCookAmountVariant = 0;
    }
    CookAmountLoadScreen();
    CookAmountLoad();
    AddTask(AdvanceFadeIn, 0xff01);
    AddTask(UpdateTouch, 5);
    AddTask(UpdateKeys, 5);
    AddCommonTasks(TRUE);
    LoadYaji();
    RequestNextScene(NULL);
    AddTask(CookAmountStart, 0x10);
    task->mUpdateCallback = UpdateSceneRequest;
    task->mExitCallback = CookAmountExit;
    SetDisplaysOn(TRUE);
}

void CookAmountExit(void) {
    s32 i;

    DeleteAllTexts();
    FreeAllPictures();
    for (i = 0; i < 0x20; i++) {
        gCookAmountPictures[i] = NULL;
    }
    CookAmountRelease();
}

s32 CookAmountLoadScreen(void) {
    s32 power;
    struct BackgroundFileNames backgrounds[2] = {
        {{3, "data/com/bg/MG_bg02_b00a.NCGR", "data/com/bg/MG_bg02_b00a.NCLR", "data/com/bg/MG_bg02_b00a.NSCR"},
         0,
         0,
         1},
        {{2, "data/com/bg/MG_bg02_b00b.NCGR", 0, "data/com/bg/MG_bg02_b00b.NSCR"}, 0, 1, 5},
    };

    ResetDisplayAndVramPools();
    InitDisplayAndVramPools();
    LoadCookUBackgrounds();
    LoadBackground(&backgrounds[0], NULL);
    LoadBackground(&backgrounds[1], NULL);
    reg_G2_BG2OFS = 0x28;
    LoadPaletteRange(0, 1, 5, 8, "data/com/bg/MG_bg02_b00b.NCLR");
    reg_GX_DISPCNT = (reg_GX_DISPCNT & ~DISPLAY_PLANES_MASK) |
                     (DISPLAY_PLANE_BG0 | DISPLAY_PLANE_BG2 | DISPLAY_PLANE_BG3 | DISPLAY_PLANE_OBJ);
    power = reg_GX_POWCNT & ~POWER_MAIN_ENGINE_ON_TOP;
    reg_GX_POWCNT = power;
    return power;
}

void CookAmountLoad(void) {
    struct PictureFileNames names[6] = {
        {{0, 0, "data/com/obj/MG_b_ksp00.NCBR", "data/com/obj/MG_b_ksp00.NCER", "data/com/obj/MG_b_ksp00.NANR",
          "data/com/obj/MG_b_ksp00.NCLR"}},
        {{0, 0, "data/tonaki/obj/MG039_sp10.NCBR", "data/tonaki/obj/MG039_sp10.NCER", 0,
          "data/tonaki/obj/MG039_sp10.NCLR", 0, 0, 512}},
        {{0, 0, "data/tonaki/obj/MG039_sp00.NCBR", "data/tonaki/obj/MG039_sp00.NCER", "data/tonaki/obj/MG039_sp00.NANR",
          "data/tonaki/obj/MG039_sp00.NCLR", 0, 0, 512}},
        {{0, 0, "data/tonaki/obj/MG039_sp01.NCBR", "data/tonaki/obj/MG039_sp01.NCER", "data/tonaki/obj/MG039_sp01.NANR",
          "data/tonaki/obj/MG039_sp01.NCLR", 0, 0, 512}},
        {{1, "data/font/obj/font_base00.NCGR", 0, "data/font/obj/font_base00.NCER", 0, 0, 0, 0, 512}},
        {{2, "data/font/obj/font_base00.NCGR", 0, "data/font/obj/font_base00.NCER", 0, 0, 0, 20992, 1024}},
    };

    SetPictureFileNumber(&names[1], 0x18, gCookAmountVariant + 0xa);
    LoadPictureFiles(&names[0], &gCookAmountFiles[0]);
    LoadPictureFiles(&names[1], &gCookAmountFiles[1]);
    LoadPictureFiles(&names[2], &gCookAmountFiles[2]);
    LoadPictureFiles(&names[3], &gCookAmountFiles[3]);
    LoadPictureFiles(&names[4], &gCookAmountFiles[4]);
    LoadPictureFiles(&names[5], &gCookAmountFiles[5]);
    CreateCookUPictures(0);
    LoadFontPalette(3);
}

// No code reads it and the link drops it: only the order of this file's data shows it. Name and type are a guess.
static s16 gCookAmountUnused3[6] = {0};

void CookAmountRelease(void) {
    s32 i;
    struct PictureFiles *files;

    files = &gCookAmountFiles[0];
    i = 0;
    do {
        ReleasePictureFiles(files);
        i++;
        files++;
    } while (i < 6);
}

static inline u16 CookAmountRandom(u16 range) {
    struct RandomState *random;

    random = GetRandomState();
    random->mValue = random->mMultiplier * random->mValue + random->mIncrement;
    if (range == 0) {
        return random->mValue >> 0x10;
    }
    return ((random->mValue >> 0x10) * range) >> 0x10;
}

void CookAmountStart(void) {
    struct CookAmountWork *work;
    s32 i;
    s32 total;
    s32 sum;

    work = GetCurrentTask();
    GetCooking();
    gCookAmountStage->mStageCount = 3;
    work->mAmountCount = 3;
    if (gCookAmountVariant == 0) {
        total = (s16) (work->mAmountCount + CookAmountRandom(0xa - work->mAmountCount));
    } else {
        total = (s16) (work->mAmountCount + CookAmountRandom(5 - work->mAmountCount));
    }
    do {
        sum = 0;
        for (i = 0; i < 5; i++) {
            if (i >= work->mAmountCount) {
                work->mAmounts[i] = 0;
            } else {
                work->mAmounts[i] = CookAmountRandom(8) + 1;
            }
            sum += work->mAmounts[i];
        }
    } while (sum != total);
    for (i = 0; i < 0xa; i++) {
        gCookAmountPieceInPan[i] = 0;
    }
    CookAmountPrintTitle();
    CookAmountCreatePictures();
    InitBubble(&gCookAmountFiles[5]);
    work->mUpdateCallback = CookAmountWaitStart;
}

void CookAmountWaitStart(void) {
    struct CookAmountWork *work = GetCurrentTask();
    struct CookAmountTextWork *textWork;
    s32 i;
    char *texts[5] = {"%n #for Mama", "%n #for Mama", "%n #for Mama", "%n #for Mama", "%n #for Mama"};

    MemsetWrapper(gCookAmountMamaText, 0x20, 0x20);
    StrcpyWrapper(gCookAmountMamaText, texts[GetLanguage()]);
    if (IsIntroPlaying() != 0) {
        return;
    }
    PlaySoundEffect(0x26);
    InsertNumber((char *) gCookAmountMamaText, work->mAmounts[0]);
    ShowBubble(gCookAmountMamaText);
    textWork = (struct CookAmountTextWork *) AddTask(CookAmountShowAmounts, 0x15);
    textWork->mFlagsPtr = &work->mFlags;
    textWork->mTextFrames = 0;
    textWork->mAmountCount = work->mAmountCount;
    for (i = 0; i < 5; i++) {
        textWork->mAmounts[i] = work->mAmounts[i];
    }
    work->mUpdateCallback = CookAmountPlay;
}

struct Picture *gCookAmountPictures[0x20] = {0};

s32 CookAmountPrintTitle(void) {
    GetCurrentTask();
    return PrintStepTitle(&gCookAmountFiles[5]);
}

void CookAmountCreatePictures(void) {
    struct Picture *pan;
    struct Picture *under;
    struct Picture *picture0;
    struct Picture *picture1;
    struct Picture *picture2;
    struct Picture *picture3;
    s32 i;
    struct Picture *lid;
    struct Picture *switchPicture;
    struct Picture *other;

    pan = CreatePicture(PICTURE_KIND_3D_CELL, &gCookAmountFiles[0], 2, -1, 0);
    (*(struct CookAmountPictures *) gCookAmountPictures).mPanPicture = pan;
    PlacePicture(pan, 0x59, 0x47, 0x1f);
    under = CreatePicture(PICTURE_KIND_3D_CELL, &gCookAmountFiles[0], 5, -1, 0);
    (*(struct CookAmountPictures *) gCookAmountPictures).mPanBottomPicture = under;
    PlacePicture(under, 0x59, 0x47, 0x1e);
    picture0 = CreatePicture(PICTURE_KIND_3D_CELL, &gCookAmountFiles[0], -1, 8, PICTURE_FLIP_X);
    (*(struct CookAmountPictures *) gCookAmountPictures).mHeatLowerLeft = picture0;
    PlacePicture(picture0, 0x4c, 0x77, 2);
    picture1 = CreatePicture(PICTURE_KIND_3D_CELL, &gCookAmountFiles[0], -1, 8, 0);
    (*(struct CookAmountPictures *) gCookAmountPictures).mHeatLowerRight = picture1;
    PlacePicture(picture1, 0x66, 0x77, 2);
    picture2 = CreatePicture(PICTURE_KIND_3D_CELL, &gCookAmountFiles[0], -1, 0xb, PICTURE_FLIP_X);
    (*(struct CookAmountPictures *) gCookAmountPictures).mHeatOuterLeft = picture2;
    PlacePicture(picture2, 0x38, 0x63, 0x20);
    picture3 = CreatePicture(PICTURE_KIND_3D_CELL, &gCookAmountFiles[0], -1, 0xb, 0);
    (*(struct CookAmountPictures *) gCookAmountPictures).mHeatOuterRight = picture3;
    PlacePicture(picture3, 0x7a, 0x63, 0x20);
    for (i = 0; i < gCookAmountPieceCounts[gCookAmountVariant]; i++) {
        (*(struct CookAmountPictures *) gCookAmountPictures).mPictures[i + 1] =
            CreatePicture(PICTURE_KIND_3D_CELL, &gCookAmountFiles[1], 0, -1, 0);
        if (gCookAmountVariant == 0) {
            PlacePicture((*(struct CookAmountPictures *) gCookAmountPictures).mPictures[i + 1],
                         (s16) (0xe1 + i / 5 * 0x10 - i % 5 * 2), (s16) (0x84 - i % 5 * 0x10), 1);
        } else {
            PlacePicture((*(struct CookAmountPictures *) gCookAmountPictures).mPictures[i + 1],
                         (s16) (0xeb - i % 5 * 2), (s16) (0x84 - i % 5 * 0x10), 1);
        }
    }
    SetPicturePrioritiesByY(gCookAmountPictures, gCookAmountPieceCounts[gCookAmountVariant], 1, 5);
    lid = CreatePicture(PICTURE_KIND_3D_CELL, &gCookAmountFiles[2], 0x12, -1, 0);
    (*(struct CookAmountPictures *) gCookAmountPictures).mLidPicture = lid;
    PlacePicture(lid, 0xc8, 1, 5);
    switchPicture = CreatePicture(PICTURE_KIND_3D_CELL, &gCookAmountFiles[2], 0x13, -1, 0);
    (*(struct CookAmountPictures *) gCookAmountPictures).mSwitchPicture = switchPicture;
    PlacePicture(switchPicture, 0x14, 0xaa, 5);
    other = CreatePicture(PICTURE_KIND_3D_CELL, &gCookAmountFiles[3], 0, -1, 0);
    (*(struct CookAmountPictures *) gCookAmountPictures).mTrayPicture = other;
    PlacePicture(other, 0xe6, 0x63, 0x28);
}

#define COOK_AMOUNT_DRAGGING 1
#define COOK_AMOUNT_SECOND_ANIM 2
#define COOK_AMOUNT_SWITCHED_ON 4
#define COOK_AMOUNT_TOLD 8

void CookAmountShowAmounts(void) {
    struct CookAmountTextWork *work = GetCurrentTask();
    s32 i;
    char *texts[5][5] = {
        {"%n #for Papa", "%n #for you", "to ?", "to ?", 0}, {"%n #for Papa", "%n #for you", "to ?", "to ?", 0},
        {"%n #for Papa", "%n #for you", "to ?", "to ?", 0}, {"%n #for Papa", "%n #for you", "to ?", "to ?", 0},
        {"%n #for Papa", "%n #for you", "to ?", "to ?", 0},
    };
    char *closing[5] = {"Cook for $everyone!", "Cook for $everyone!", "Cook for $everyone!", "Cook for $everyone!",
                        "Cook for $everyone!"};

    MemsetWrapper(gCookAmountNextText, 0x20, 0x20);
    work->mTextFrames = work->mTextFrames + 1;
    for (i = 1; i < work->mAmountCount; i++) {
        if (work->mTextFrames == i * 0x64) {
            StrcpyWrapper(gCookAmountNextText, texts[GetLanguage()][i - 1]);
            InsertNumber((char *) gCookAmountNextText, work->mAmounts[i]);
            SetBubbleText(gCookAmountNextText);
            return;
        }
    }
    if (work->mTextFrames == work->mAmountCount * 0x64) {
        SetBubbleText(closing[GetLanguage()]);
    }
    if (work->mTextFrames != (work->mAmountCount + 1) * 0x64) {
        return;
    }
    HideBubble();
    ShowYajiAnim0(0x14, 0x96);
    *work->mFlagsPtr |= COOK_AMOUNT_TOLD;
    work->mRemoveRequested = TRUE;
}

void CookAmountPlay(void) {
    struct CookAmountWork *work;
    struct TouchState *touch;
    s32 flags;
    s32 i;
    s32 index;
    s32 dragged;
    struct Picture *piece;
    s32 held;
    s32 column;
    struct Picture *added;
    s32 k;

    work = GetCurrentTask();
    touch = GetTouch();
    flags = work->mFlags;
    if ((flags & COOK_AMOUNT_TOLD) == 0) {
        return;
    }
    if ((flags & COOK_AMOUNT_DRAGGING) == 0) {
        for (i = 0; i < gCookAmountPieceCounts[gCookAmountVariant]; i++) {
            index = i + 1;
            if (IsPicturePressed(gCookAmountPictures[index], 0) != 0) {
                PlaySoundEffect(0xb);
                work->mDraggedIndex = i;
                work->mFlags = work->mFlags | COOK_AMOUNT_DRAGGING;
                gCookAmountPictures[index]->mPriority = 0;
                return;
            }
        }
    } else {
        dragged = work->mDraggedIndex + 1;
        if (touch->mTouch != 1) {
            work->mFlags = flags & 0xfffe;
            piece = gCookAmountPictures[dragged];
            if (CookAmountIsInPan(piece->mX, piece->mY) == 0) {
                held = work->mDraggedIndex;
                column = held % 5;
                PlacePicture(gCookAmountPictures[held + 1], (held / 5 << 4) + 0xe1 - (column << 1),
                             0x84 - (column << 4), 1);
                gCookAmountPieceInPan[work->mDraggedIndex] = 0;
                return;
            }
            gCookAmountPieceInPan[work->mDraggedIndex] = 1;
            gCookAmountPictures[work->mDraggedIndex + 1]->mPriority = 5;
            SetPicturePrioritiesByY(gCookAmountPictures, gCookAmountPieceCounts[gCookAmountVariant], 1, 5);
            PlaySoundEffect(0x29);
            return;
        }
        gCookAmountPictures[dragged]->mX = touch->mX;
        gCookAmountPictures[dragged]->mY = touch->mY;
    }
    if (IsNearPicturePressed(gCookAmountPictures[0x1b], 0xc, 0xc) == FALSE) {
        return;
    }
    SetPictureCell(gCookAmountPictures[0x1b], 0x14);
    work->mFlags = work->mFlags | COOK_AMOUNT_SWITCHED_ON;
    SetYajiState(YAJI_STATE_HIDE2);
    StopSound(0x26);
    PlaySoundEffect(0x38);
    PlaySoundEffect(0x28);
    if (gCookAmountVariant == 0) {
        work->mUpdateCallback = CookAmountWaitSwitchAnims;
        added = CreatePicture(PICTURE_KIND_3D_CELL, &gCookAmountFiles[2], -1, 0, 0);
        gCookAmountPictures[0x17] = added;
        PlacePicture(added, 0x77, 0x14, 1);
    } else {
        gCookAmountPictures[0x1a]->mPriority = 3;
        work->mUpdateCallback = CookAmountCloseLid;
    }
    k = 0;
    work->mStateFrames = k;
    do {
        if (k < 2) {
            SetPictureAnim(gCookAmountPictures[k + 0x13], 8);
        } else {
            SetPictureAnim(gCookAmountPictures[k + 0x13], 0xb);
        }
        k++;
    } while (k < 4);
}

void CookAmountWaitSwitchAnims(void) {
    struct CookAmountWork *work;
    struct Picture *added;
    struct Picture *reference;

    work = GetCurrentTask();
    if ((work->mFlags & COOK_AMOUNT_SECOND_ANIM) == 0) {
        if (IsPictureAnimFinished(gCookAmountPictures[0x17]) == 0) {
            return;
        }
        added = CreatePicture(PICTURE_KIND_3D_CELL, &gCookAmountFiles[3], -1, 0, PICTURE_SUB_OBJ_MODE);
        reference = gCookAmountPictures[0x1f];
        gCookAmountPictures[0xb] = added;
        PlacePicture(added, 0x59, 0x3b, reference->mPriority - 1);
        PlaySoundEffect(0x29);
        work->mFlags = work->mFlags | COOK_AMOUNT_SECOND_ANIM;
        return;
    }
    if (IsPictureAnimFinished(gCookAmountPictures[0xb]) == 0) {
        return;
    }
    gCookAmountPictures[0x1a]->mPriority = 3;
    FreePictureAndClearPointer(&gCookAmountPictures[0x17]);
    work->mUpdateCallback = CookAmountCloseLid;
}

void CookAmountCloseLid(void) {
    struct CookAmountWork *work;
    s32 panX;
    struct Picture *lid;
    s32 lidX;
    struct Picture *moved;
    s32 frames;
    struct Picture *added;

    work = GetCurrentTask();
    panX = gCookAmountPictures[0x12]->mX;
    lid = gCookAmountPictures[0x1a];
    lidX = lid->mX;
    if (lidX > panX) {
        lid->mX = lidX - 5;
    } else {
        lid->mX = panX;
    }
    moved = gCookAmountPictures[0x1a];
    frames = work->mStateFrames;
    moved->mY = moved->mY + (frames / 2 - 0xa);
    work->mStateFrames = work->mStateFrames + 1;
    if (gCookAmountPictures[0x1a]->mY < 0x31) {
        return;
    }
    if (gCookAmountVariant == 0) {
        added = CreatePicture(PICTURE_KIND_3D_CELL, &gCookAmountFiles[2], -1, 5, 0);
        gCookAmountPictures[0] = added;
        PlacePicture(added, 0x59, 0x36, 1);
    }
    work->mStateFrames = 0;
    work->mUpdateCallback = CookAmountFry;
}

void CookAmountFry(void) {
    s32 j;
    struct CookAmountWork *work;
    s32 frames;
    s32 i;

    work = GetCurrentTask();
    work->mStateFrames = work->mStateFrames + 1;
    frames = work->mStateFrames;
    if (frames >= 0x12c) {
        work->mStateFrames = 0;
        if (gCookAmountVariant == 0) {
            FreePictureAndClearPointer(&gCookAmountPictures[0xb]);
            SetPictureAnim(gCookAmountPictures[0], 6);
            gCookAmountPictures[0]->mPriority = gCookAmountPictures[0x1f]->mPriority - 1;
        } else {
            gCookAmountPictures[0] = CreatePicture(PICTURE_KIND_3D_CELL, &gCookAmountFiles[2], -1, 6, 0);
            PlacePicture(gCookAmountPictures[0], 0x59, 0x36, gCookAmountPictures[0x1f]->mPriority - 1);
        }
        for (i = 0; i < gCookAmountPieceCounts[gCookAmountVariant]; i++) {
            if (gCookAmountPieceInPan[i] == 1) {
                SetPictureCell(gCookAmountPictures[i + 1], 1);
            }
        }
        for (j = 0; j < 4; j++) {
            FreePictureAndClearPointer((&gCookAmountPictures[j + 0x13]));
        }
        work->mUpdateCallback = CookAmountShowResult;
        PlaySoundEffect(0x37);
        return;
    }
    if (frames % 0x64 != 0) {
        return;
    }
    if (gCookAmountVariant != 0) {
        return;
    }
    SetPictureAnim(gCookAmountPictures[0], 5 - frames / 0x64);
    gCookAmountPictures[0xb]->mAlpha -= 0xc;
}

void CookAmountShowResult(void) {
    struct CookAmountWork *work = GetCurrentTask();
    s32 i;
    s32 result;
    s32 miss;
    char text[64];
    char *friedLabels[5] = {"No. fried", "No. fried", "No. fried", "No. fried", "No. fried"};
    s16 wanted = 0;
    s16 inPan = 0;
    char *answerLabels[5] = {"Answer", "Answer", "Answer", "Answer", "Answer"};

    gCookAmountPictures[0x1a]->mY -= 2;
    if (gCookAmountPictures[0x1a]->mY >= -0x32) {
        return;
    }
    for (i = 0; i < work->mAmountCount; i++) {
        wanted += work->mAmounts[i];
    }
    for (i = 0; i < gCookAmountPieceCounts[gCookAmountVariant]; i++) {
        if (gCookAmountPieceInPan[i] == 1) {
            inPan++;
        }
    }
    if (inPan == wanted) {
        result = STEP_RESULT_GOOD;
        if (gCookAmountStage->mStageCount - 1 <= gCookAmountStage->mStageIndex) {
            gCookAmountStage->mOutcome = STAGE_OUTCOME_CLEARED;
        }
    } else {
        miss = inPan - wanted;
        if (miss < 0) {
            miss = -miss;
        }
        if (miss == 1) {
            result = STEP_RESULT_FAIR;
            gCookAmountStage->mOutcome = result;
        } else {
            result = STEP_RESULT_POOR;
            gCookAmountStage->mOutcome = STAGE_OUTCOME_OVER;
        }
    }
    gCookAmountPictures[0x1d] = CreatePicture(PICTURE_KIND_3D_CELL, &gCookAmountFiles[0], 7, -1, 0);
    PlacePicture(gCookAmountPictures[0x1d], 0x80, 0x63, 1);
    OS_SPrintf(text, "%s : %s", friedLabels[GetLanguage()], BuildNumberString(inPan));
    CreateText(PICTURE_KIND_MAIN, 0x80, 0x63, 0, &gCookAmountFiles[4], (u8 *) text, -1, 0x10, 1);
    gCookAmountPictures[0x1e] = CreatePicture(PICTURE_KIND_3D_CELL, &gCookAmountFiles[0], 7, -1, 0);
    PlacePicture(gCookAmountPictures[0x1e], 0x80, 0x81, 1);
    OS_SPrintf(text, "%s : %s", answerLabels[GetLanguage()], BuildNumberString(wanted));
    CreateText(PICTURE_KIND_MAIN, 0x80, 0x81, 0, &gCookAmountFiles[4], (u8 *) text, -1, 0x10, 1);
    RecordStepResultWrapper(result);
    work->mUpdateCallback = CookAmountWaitEnd;
}

void CookAmountWaitEnd(void) {
    struct CookAmountWork *task;

    task = GetCurrentTask();
    GetPressedTouch();
    if (GetStepStatus() != STEP_STATUS_DONE) {
        return;
    }
    RequestNextScene(AdvanceCooking);
    task->mRemoveRequested = TRUE;
}

BOOL CookAmountIsInPan(s32 xPos, s32 yPos) {
    s32 offsetX;
    s32 radiusX;
    s32 radiusY;
    s32 offsetY;

    radiusX = gCookAmountVariant == 0 ? 0x30 : 0x24;
    offsetX = xPos - gCookAmountPictures[18]->mX;
    radiusX = radiusX * FX_CosIdx(FX_Atan2Idx((yPos - 0x3b) * (radiusX / 0x18), offsetX)) / 0x1000;
    offsetY = yPos - 0x3b;
    radiusY = FX_SinIdx(FX_Atan2Idx(offsetY, offsetX)) * 0x18 / 0x1000;
    return offsetX * offsetX + offsetY * offsetY < radiusX * radiusX + radiusY * radiusY;
}
