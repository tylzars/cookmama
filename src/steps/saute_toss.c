#include "steps/saute_toss.h"
#include "steps/stuff.h"
#include "file_path_and_open_close_commands.h"
#include "fixed_arctangent.h"
#include "system/task_and_memory_block.h"
#include "wireless/wireless_session.h"
#include "cooking/cooking_state_and_save_data.h"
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
#include "steps/pan_fry_roll_egg.h"
#include "widgets/clock_bubble_and_picture_helpers.h"
#include "steps/make_shape.h"
#include "steps/spring_roll.h"
#include "steps/roll_meatball.h"
#include "steps/pound_rice.h"
#include "widgets/piece_counter.h"
#include "widgets/yaji.h"
#include "widgets/button.h"
#include "system/microphone.h"
#include "system/keys.h"
#include "cooking/stage_message.h"
#include "system/touch.h"
#include "steps/cut.h"
#include "system/random_font_files_and_number_text.h"
#include "graphics/vram_pool.h"
#include "registers.h"
#include "vram_bank_assign_matrix_load_and_blend.h"
#include "steps/draw_sauce.h"
#include "steps/pour_pot.h"
#include "steps/separate_sprouts.h"
#include "cooking/recipes_and_cooking_progress.h"
#include "menu/result.h"
#include "menu/title_menu_and_step_intro.h"
#include "steps/stew.h"
#include "steps/pan_fry.h"
#include "widgets/caption_and_heat_knob.h"
#include "steps/slice.h"

struct SauteTossRecipe gSauteTossRecipes[12] = {
    {0,
     0,
     {{0, 2}, {0, 1}},
     "\x82\xb5\x82\xa8\x81\x41\x82\xb1\x82\xb5\x82\xe5\x82\xa4",
     "\x82\xb5\x82\xe5\x82\xa4\x82\xe4"},
    {1, 1, {{0, 2}, {1, 1}}, "\x82\xb5\x82\xa8\x81\x41\x82\xb1\x82\xb5\x82\xe5\x82\xa4", "\x83J\x83\x8c\x81[\x82\xb1"},
    {2, 9, {{1, 1}, {0, 0}}, "\x83P\x83`\x83\x83\x83\x62\x83v", ""},
    {2, 3, {{1, 1}, {0, 0}}, "\x83P\x83`\x83\x83\x83\x62\x83v", ""},
    {4, 4, {{0, 2}, {0, 0}}, "\x82\xb5\x82\xa8\x81\x41\x82\xb1\x82\xb5\x82\xe5\x82\xa4", ""},
    {-1, -1, {{0, 0}, {0, 0}}, "", ""},
    {6,
     6,
     {{1, 1}, {0, 1}},
     "\x83G\x83r\x83`\x83\x8a\x82\xcc\x82\xbd\x82\xea",
     "\x82\xa9\x82\xbd\x82\xad\x82\xe8\x82\xb1"},
    {7, 7, {{0, 3}, {1, 1}}, "\x83\x8f\x83\x43\x83\x93", "\x83g\x83}\x83g\x83s\x83\x85\x81[\x83\x8c"},
    {-1, -1, {{0, 0}, {0, 0}}, "", ""},
    {-1, -1, {{0, 0}, {0, 0}}, "", ""},
    {0,
     2,
     {{0, 2}, {0, 1}},
     "\x82\xb5\x82\xa8\x81\x41\x82\xb1\x82\xb5\x82\xe5\x82\xa4",
     "\x82\xb5\x82\xe5\x82\xa4\x82\xe4"},
    {0,
     8,
     {{0, 2}, {0, 1}},
     "\x82\xb5\x82\xa8\x81\x41\x82\xb1\x82\xb5\x82\xe5\x82\xa4",
     "\x82\xb5\x82\xe5\x82\xa4\x82\xe4"},
};
char *gSauteTossAddNames[5][12][2] = {
    {
        {"Salt & Pepper", "Soy sauce"},
        {"Salt & Pepper", "Curry powder"},
        {"Ketchup", "FALSE"},
        {"Ketchup", "FALSE"},
        {"Salt & Pepper", "FALSE"},
        {"FALSE", "FALSE"},
        {"Chili sauce", "Potato starch"},
        {"Wine", "Tomato puree"},
        {"FALSE", "FALSE"},
        {"FALSE", "FALSE"},
        {"Salt & Pepper", "Soy sauce"},
        {"Salt & Pepper", "Soy sauce"},
    },
    {
        {"Salt & Pepper", "Soy sauce"},
        {"Salt & Pepper", "Curry powder"},
        {"Ketchup", "FALSE"},
        {"Ketchup", "FALSE"},
        {"Salt & Pepper", "FALSE"},
        {"FALSE", "FALSE"},
        {"Chili sauce", "Potato starch"},
        {"Wine", "Tomato puree"},
        {"FALSE", "FALSE"},
        {"FALSE", "FALSE"},
        {"Salt & Pepper", "Soy sauce"},
        {"Salt & Pepper", "Soy sauce"},
    },
    {
        {"Salt & Pepper", "Soy sauce"},
        {"Salt & Pepper", "Curry powder"},
        {"Ketchup", "FALSE"},
        {"Ketchup", "FALSE"},
        {"Salt & Pepper", "FALSE"},
        {"FALSE", "FALSE"},
        {"Chili sauce", "Potato starch"},
        {"Wine", "Tomato puree"},
        {"FALSE", "FALSE"},
        {"FALSE", "FALSE"},
        {"Salt & Pepper", "Soy sauce"},
        {"Salt & Pepper", "Soy sauce"},
    },
    {
        {"Salt & Pepper", "Soy sauce"},
        {"Salt & Pepper", "Curry powder"},
        {"Ketchup", "FALSE"},
        {"Ketchup", "FALSE"},
        {"Salt & Pepper", "FALSE"},
        {"FALSE", "FALSE"},
        {"Chili sauce", "Potato starch"},
        {"Wine", "Tomato puree"},
        {"FALSE", "FALSE"},
        {"FALSE", "FALSE"},
        {"Salt & Pepper", "Soy sauce"},
        {"Salt & Pepper", "Soy sauce"},
    },
    {
        {"Salt & Pepper", "Soy sauce"},
        {"Salt & Pepper", "Curry powder"},
        {"Ketchup", "FALSE"},
        {"Ketchup", "FALSE"},
        {"Salt & Pepper", "FALSE"},
        {"FALSE", "FALSE"},
        {"Chili sauce", "Potato starch"},
        {"Wine", "Tomato puree"},
        {"FALSE", "FALSE"},
        {"FALSE", "FALSE"},
        {"Salt & Pepper", "Soy sauce"},
        {"Salt & Pepper", "Soy sauce"},
    },
};

// The picture files of this step:
// 0: Ksp00
// 1: Sp00
// 2: Sp10
// 3: Font
// 4: MainFont
void (*gSauteTossNextScene)();

void SauteTossInit(void) {
    struct SceneTask *task;
    s32 variant;

    task = GetCurrentTask();
    gSauteTossNextScene = NULL;
    variant = GetCooking()->mStepVariant;
    gSauteTossRecipeIndex = variant;
    if (variant >= 0xc) {
        gSauteTossRecipeIndex = 0;
    }
    if (gSauteTossRecipes[gSauteTossRecipeIndex].mSp00Number == -1) {
        gSauteTossRecipeIndex = 0;
    }
    gSauteTossRecipe = &gSauteTossRecipes[gSauteTossRecipeIndex];
    SauteTossLoadScreen();
    SauteTossLoad();
    AddTask(AdvanceFadeIn, 0xff01);
    AddTask(UpdateTouch, 5);
    AddTask(UpdateKeys, 5);
    AddCommonTasks(TRUE);
    AddTask(SauteTossStart, 0x10);
    task->mUpdateCallback = SauteTossUpdate;
    task->mExitCallback = SauteTossExit;
    SetDisplaysOn(1);
}

void SauteTossUpdate(void) {
    struct SceneTask *task;
    void (*nextScene)();

    task = GetCurrentTask();
    nextScene = gSauteTossNextScene;
    if (nextScene != NULL) {
        task->mNextSceneFunc = nextScene;
        task->mUpdateCallback = FadeOutToNextScene;
        gSauteTossNextScene = NULL;
    }
}

void SauteTossExit(void) {
    ReleaseCaption();
    DeleteAllTexts();
    FreeAllPictures();
    SauteTossRelease();
}

s32 SauteTossLoadScreen(void) {
    s32 power;
    struct BackgroundFileNames backgrounds[2] = {
        {{3, "data/com/bg/MG_bg02_b00a.NCGR", "data/com/bg/MG_bg02_b00a.NCLR", "data/com/bg/MG_bg02_b00a.NSCR"},
         0,
         0,
         1},
        {{2, "data/com/bg/MG_bg02_b00b.NCGR", 0, "data/com/bg/MG_bg02_b00b.NSCR"}, 0, 2, 4},
    };

    ResetDisplayAndVramPools();
    InitDisplayAndVramPools();
    LoadBackground(&backgrounds[0], NULL);
    LoadBackground(&backgrounds[1], NULL);
    LoadCookUBackgrounds();
    LoadPaletteRange(0, 1, 5, 4, "data/com/bg/MG_bg02_b00b.NCLR");
    reg_GX_DISPCNT = (reg_GX_DISPCNT & ~DISPLAY_PLANES_MASK) |
                     (DISPLAY_PLANE_BG0 | DISPLAY_PLANE_BG2 | DISPLAY_PLANE_BG3 | DISPLAY_PLANE_OBJ);
    power = reg_GX_POWCNT & ~POWER_MAIN_ENGINE_ON_TOP;
    reg_GX_POWCNT = power;
    return power;
}

void SauteTossLoad(void) {
    struct PictureFileNames names[3] = {
        {{0, 0, "data/com/obj/MG_b_ksp00.NCBR", "data/com/obj/MG_b_ksp00.NCER", "data/com/obj/MG_b_ksp00.NANR",
          "data/com/obj/MG_b_ksp00.NCLR"}},
        {{0, 0, "data/yama/sp/MG049_sp00.NCBR", "data/yama/sp/MG049_sp00.NCER", "data/yama/sp/MG049_sp00.NANR",
          "data/yama/sp/MG049_sp00.NCLR"}},
        {{0,
          0,
          "data/yama/sp/MG049_sp10.NCBR",
          "data/yama/sp/MG049_sp10.NCER",
          "data/yama/sp/MG049_sp10.NANR",
          "data/yama/sp/MG049_sp10.NCLR",
          {0},
          0x17c00}},
    };

    names[1].mSource.mNcbrName[0x16] = gSauteTossRecipe->mSp00Number + 0x30;
    names[1].mSource.mCellsName[0x16] = gSauteTossRecipe->mSp00Number + 0x30;
    names[1].mSource.mCellAnimsName[0x16] = gSauteTossRecipe->mSp00Number + 0x30;
    names[1].mSource.mPaletteName[0x16] = gSauteTossRecipe->mSp00Number + 0x30;
    names[2].mSource.mNcbrName[0x16] = gSauteTossRecipe->mSp10Number + 0x30;
    names[2].mSource.mCellsName[0x16] = gSauteTossRecipe->mSp10Number + 0x30;
    names[2].mSource.mCellAnimsName[0x16] = gSauteTossRecipe->mSp10Number + 0x30;
    names[2].mSource.mPaletteName[0x16] = gSauteTossRecipe->mSp10Number + 0x30;
    LoadPictureFiles(&names[0], &gSauteTossFiles[0]);
    LoadPictureFiles(&names[1], &gSauteTossFiles[1]);
    LoadPictureFiles(&names[2], &gSauteTossFiles[2]);
    CreateCookUPictures(0);
    LoadFontFiles(FONT_SCREEN_SUB, &gSauteTossFiles[3]);
    LoadFontFiles(FONT_SCREEN_MAIN, &gSauteTossFiles[4]);
}

void SauteTossRelease(void) {
    s32 i;
    struct PictureFiles *files;

    files = gSauteTossFiles;
    i = 0;
    do {
        ReleasePictureFiles(files);
        i++;
        files++;
    } while (i < 5);
}

void SauteTossStart(void) {
    void (**updateCallback)();

    updateCallback = GetCurrentTask();
    PrintStepTitle(&gSauteTossFiles[3]);
    CreateCaption(&gSauteTossFiles[0], &gSauteTossFiles[4]);
    AddTask(InitClock, 0x15);
    SetClockFrameCount(0x708);
    CreateFirstYaji(&gSauteTossFiles[1]);
    SauteTossCreatePictures();
    *updateCallback = SauteTossWaitStart;
}

// SauteTossWork.mState: the drag of the pan handle.
#define SAUTE_TOSS_STATE_IDLE 0
#define SAUTE_TOSS_STATE_HELD 1
#define SAUTE_TOSS_STATE_RAISED 2
#define SAUTE_TOSS_STATE_ADDING 3
#define SAUTE_TOSS_STATE_TOSSING 4
s32 gSauteTossRecipeIndex;
struct SauteTossRecipe *gSauteTossRecipe;
struct PictureFiles gSauteTossFiles[5];

void SauteTossCreatePictures(void) {
    struct SauteTossWork *work = GetCurrentTask();
    s32 i;
    s32 leftIndex;
    s32 rightIndex;
    s32 anim;
    s32 offsetX;
    s32 y;
    s16 offsetsX[3] = {0xe, 0x20, 0xe};
    s16 positionsY[3] = {0x77, 0x63, 0x6c};
    s32 anims[3] = {8, 11, 13};

    work->mPictures[0] = CreatePicture(PICTURE_KIND_3D_CELL, &gSauteTossFiles[0], 2, -1, 0);
    work->mPictures[0]->mX = 0x80;
    work->mPictures[0]->mY = 0x48;
    work->mPictures[0]->mPriority = 0x32;
    work->mPictures[1] = CreatePicture(PICTURE_KIND_3D_CELL, &gSauteTossFiles[0], 5, -1, 0);
    work->mPictures[1]->mX = 0x80;
    work->mPictures[1]->mY = 0x48;
    work->mPictures[1]->mPriority = 0x2d;
    work->mPictures[2] = CreatePicture(PICTURE_KIND_3D_CELL, &gSauteTossFiles[1], 0, 2, 0);
    work->mPictures[2]->mX = 0x80;
    work->mPictures[2]->mY = 0x48;
    work->mPictures[2]->mPriority = 0x2b;
    work->mPictures[3] = CreatePicture(PICTURE_KIND_3D_CELL, &gSauteTossFiles[2], 0, -1, 0);
    work->mPictures[3]->mX = 0x80;
    work->mPictures[3]->mY = 0x40;
    work->mPictures[3]->mPriority = 0x1e;
    for (i = 0, leftIndex = 4, rightIndex = 5; i < 3; i++) {
        anim = anims[i];
        work->mPictures[leftIndex] = CreatePicture(PICTURE_KIND_3D_CELL, &gSauteTossFiles[0], 0, anim, PICTURE_FLIP_X);
        offsetX = offsetsX[i];
        work->mPictures[leftIndex]->mX = 0x80 - offsetX;
        y = positionsY[i];
        work->mPictures[leftIndex]->mY = y;
        work->mPictures[leftIndex]->mPriority = i == 0 ? 0x28 : 0x37;
        work->mPictures[rightIndex] = CreatePicture(PICTURE_KIND_3D_CELL, &gSauteTossFiles[0], 0, anim, 0);
        work->mPictures[rightIndex]->mX = offsetX + 0x80;
        work->mPictures[rightIndex]->mY = y;
        work->mPictures[rightIndex]->mPriority = i == 0 ? 0x28 : 0x37;
        leftIndex += 2;
        rightIndex += 2;
    }
}

void SauteTossWaitStart(void) {
    struct SauteTossWork *work;
    s32 i;
    s32 y;

    work = GetCurrentTask();
    if (IsIntroPlaying() != 0) {
        return;
    }
    SetClockState(CLOCK_RUNNING);
    PlaySoundEffect(0x27);
    ShowYaji(0x80, 0x88, 0, 0);
    i = 0;
    y = 0x20;
    do {
        if (gSauteTossRecipe->mAdds[i].mKind != SAUTE_TOSS_ADD_NONE) {
            ShowDisabledButton(i, &gSauteTossFiles[1], 0xe0, y, i);
            work->mAddsRemaining++;
        }
        i++;
        y += 0x30;
    } while (i < 2);
    work->mUpdateCallback = SauteTossPlay;
}

void SauteTossPlay(void) {
    struct SauteTossWork *work;
    struct TouchState *touch;
    u32 touchX;
    s32 state;
    u32 touchY;
    s32 moveY;
    s32 cookFrames;
    s32 changedFrames;
    s32 newState;
    s32 endFrames;
    s32 liftFrames;
    s32 angle;
    s32 lift;
    s32 pressed;
    struct SauteTossAddWork *addTask;
    s32 puffFrames;
    s32 frames;
    s32 fullFrames;
    s32 newFrames;
    s32 cellFrames;
    s32 changedCellFrames;

    work = GetCurrentTask();
    touch = GetTouch();
    if (touch->mTouch == 1) {
        touchX = touch->mX;
        if (touchX >= 0x60 && touchX <= 0xa0) {
            state = work->mState;
            if (state == SAUTE_TOSS_STATE_IDLE) {
                touchY = touch->mY;
                if (touchY >= 0x60 && touchY <= 0xb8) {
                    SetYajiState(YAJI_STATE_HIDE2);
                    work->mState = SAUTE_TOSS_STATE_HELD;
                }
            } else {
                moveY = touch->mY - work->mPrevTouchY;
                if (state == SAUTE_TOSS_STATE_HELD) {
                    if (moveY <= -2) {
                        work->mState = SAUTE_TOSS_STATE_RAISED;
                    }
                } else if (state == SAUTE_TOSS_STATE_RAISED && moveY >= 2) {
                    work->mState = SAUTE_TOSS_STATE_TOSSING;
                    if (work->mFoodChanged != TRUE) {
                        cookFrames = work->mCookFrames;
                        SetPictureAnim(work->mPictures[3], cookFrames / 0xf0);
                    } else {
                        changedFrames = work->mCookFrames;
                        SetPictureAnim(work->mPictures[3], changedFrames / 0xf0 + 4);
                    }
                    PlaySoundEffect(0x2b);
                }
            }
            work->mPrevTouchY = touch->mY;
        }
    } else if ((u32) (work->mState - SAUTE_TOSS_STATE_HELD) <= 1) {
        SetYajiState(YAJI_STATE_BLINK_LATER);
        work->mState = SAUTE_TOSS_STATE_IDLE;
    }
    newState = work->mState;
    if (newState == SAUTE_TOSS_STATE_TOSSING) {
        if (IsPictureAnimFinished(work->mPictures[3]) == TRUE) {
            endFrames = work->mCookFrames;
            SauteTossSpawnPuffs(-(endFrames / 0xf0));
            PlaySoundEffect(0x29);
            SetYajiState(YAJI_STATE_BLINK_LATER);
            work->mState = SAUTE_TOSS_STATE_IDLE;
            work->mStateFrames = 0;
            return;
        }
        liftFrames = work->mStateFrames;
        if (liftFrames >= 0xa) {
            return;
        }
        work->mStateFrames = liftFrames + 1;
        angle = work->mStateFrames << 0xf;
        lift = FX_SinIdx(angle / 0xa) * 0x18;
        work->mPictures[2]->mY = 0x48 - lift / 0x1000;
        work->mPictures[1]->mY = work->mPictures[2]->mY;
        work->mPictures[0]->mY = work->mPictures[1]->mY;
        work->mPictures[3]->mY = work->mPictures[0]->mY - 8;
        return;
    }
    if (newState == SAUTE_TOSS_STATE_ADDING) {
        return;
    }
    pressed = GetAndClosePressedButton();
    if (pressed != -1) {
        ShowCaptionAt((u8 *) gSauteTossAddNames[GetLanguage()][gSauteTossRecipeIndex][pressed], 0x80);
        SetYajiState(YAJI_STATE_HIDE2);
        addTask = (struct SauteTossAddWork *) AddTask(SauteTossAddInit, 0x11);
        addTask->mWork = work;
        addTask->mIndex = pressed;
        work->mState = SAUTE_TOSS_STATE_ADDING;
        work->mAddsRemaining = work->mAddsRemaining - 1;
    } else {
        puffFrames = work->mCookFrames;
        SauteTossSpawnPuffs(puffFrames / 0xf0);
        frames = work->mCookFrames;
        if (frames < 0x2d0) {
            work->mCookFrames = frames + 1;
            if (work->mCookFrames == 0x2d0) {
                CloseButton(0);
                CloseButton(1);
                fullFrames = work->mCookFrames;
                SauteTossSpawnPuffs(-(fullFrames / 0xf0));
                SetYajiState(YAJI_STATE_HIDE2);
            }
            newFrames = work->mCookFrames;
            if (newFrames % 0xf0 == 0) {
                if (newFrames / 0xf0 == 1) {
                    EnableButton(0);
                    EnableButton(1);
                }
                FreePictureAnim(work->mPictures[3]);
                if (work->mFoodChanged != TRUE) {
                    cellFrames = work->mCookFrames * 0xa;
                    SetPictureCell(work->mPictures[3], cellFrames / 0xf0);
                } else {
                    changedCellFrames = work->mCookFrames * 0xa;
                    SetPictureCell(work->mPictures[3], changedCellFrames / 0xf0 + 0x28);
                }
            }
        }
    }
    if (GetClockState() != CLOCK_TIME_UP && work->mCookFrames != 0x2d0) {
        return;
    }
    SetClockState(CLOCK_STOPPED);
    work->mUpdateCallback = SauteTossWaitEnd;
}

void SauteTossWaitEnd(void) {
    struct SauteTossWork *work;
    s32 cookFrames;
    s32 level;
    s32 endFrames;

    work = GetCurrentTask();
    if (work->mStateFrames == 0) {
        if (work->mAddsRemaining == 0) {
            cookFrames = work->mCookFrames;
            level = cookFrames / 0xf0;
            if (level == 1) {
                RecordStepResult(STEP_RESULT_GOOD);
            } else if (level != 3) {
                RecordStepResult(STEP_RESULT_FAIR);
            } else {
                RecordStepResult(STEP_RESULT_POOR);
            }
        } else {
            RecordStepResult(STEP_RESULT_POOR);
        }
    }
    endFrames = work->mCookFrames;
    SauteTossSpawnPuffs(endFrames / 0xf0);
    work->mStateFrames = work->mStateFrames + 1;
    if (GetStepStatus() == STEP_STATUS_DONE) {
        gSauteTossNextScene = AdvanceCooking;
        work->mRemoveRequested = TRUE;
    }
}

static inline u16 SauteTossRandomBelow(struct RandomState *random, u16 bound) {
    random->mValue = random->mMultiplier * random->mValue + random->mIncrement;
    if (bound == 0) {
        return random->mValue >> 0x10;
    }
    return (u32) ((random->mValue >> 0x10) * bound) >> 0x10;
}

void SauteTossSpawnPuffs(s32 amount) {
    s32 level;
    struct SauteTossWork *work;
    struct Picture *puff;
    s32 anim;
    s32 i;
    s32 priority;
    s32 cell;
    s32 count;

    level = amount;
    work = GetCurrentTask();
    if (level == 0) {
        return;
    }
    if (level > 0) {
        if (SauteTossRandomBelow(GetRandomState(), 0x14) != 0) {
            return;
        }
        count = 1;
    } else {
        level *= -1;
        count = 5;
    }
    if (level == 3) {
        anim = 7;
    } else {
        anim = 6;
    }
    i = 0;
    if (count <= 0) {
        return;
    }
    priority = 0;
    cell = 0;
    do {
        puff = CreatePicture(PICTURE_KIND_3D_CELL, &gSauteTossFiles[0], cell, anim, PICTURE_FREE_AT_END);
        puff->mX = work->mPictures[3]->mX - ((u32) work->mPictures[3]->mWidth >> 1) +
                   SauteTossRandomBelow(GetRandomState(), work->mPictures[3]->mWidth);
        puff->mY = work->mPictures[3]->mY - ((u32) work->mPictures[3]->mHeight >> 1) +
                   SauteTossRandomBelow(GetRandomState(), work->mPictures[3]->mHeight);
        i++;
        puff->mPriority = priority;
    } while (i < count);
}

void SauteTossAddInit(void) {
    struct SauteTossAddWork *work;
    s32 index;

    work = GetCurrentTask();
    index = work->mIndex;
    if (gSauteTossRecipe->mAdds[index].mKind == SAUTE_TOSS_ADD_NO_FALL) {
        work->mPicture = CreatePicture(PICTURE_KIND_3D_CELL, &gSauteTossFiles[1], 0, 1, 0);
        work->mPicture->mX = 0x80;
        work->mPicture->mY = 0x48;
        work->mPicture->mPriority = 0x14;
    } else {
        work->mPicture = CreatePicture(PICTURE_KIND_3D_CELL, &gSauteTossFiles[1], index + 2, -1, 0);
        work->mPicture->mX = 0x80;
        work->mPicture->mY = -0x10;
        work->mPicture->mPriority = 0x14;
        PlaySoundEffect(0x19);
    }
    work->mUpdateCallback = AdvanceSauteTossAdd;
}

void AdvanceSauteTossAdd(void) {
    struct SauteTossAddWork *work;
    s32 frames;
    s32 drop;
    struct SauteTossWork *playWork;
    s32 cookFrames;
    s32 changedFrames;
    struct SauteTossWork *changedWork;
    s32 newFrames;

    work = GetCurrentTask();
    work->mStateFrames = work->mStateFrames + 1;
    frames = work->mStateFrames;
    if (frames <= 0x1e) {
        if (gSauteTossRecipe->mAdds[work->mIndex].mKind == SAUTE_TOSS_ADD_NO_FALL) {
            return;
        }
        drop = FX_CosIdx((frames << 0xe) / 0x1e) * 0x58;
        work->mPicture->mY = 0x48 - drop / 0x1000;
        return;
    }
    if (gSauteTossRecipe->mAdds[work->mIndex].mChangesFood == 0) {
        playWork = work->mWork;
        if (playWork->mFoodChanged != TRUE) {
            cookFrames = playWork->mCookFrames;
            SetPictureAnim(playWork->mPictures[3], cookFrames / 0xf0);
        } else {
            changedFrames = playWork->mCookFrames;
            SetPictureAnim(playWork->mPictures[3], changedFrames / 0xf0 + 4);
        }
    } else {
        changedWork = work->mWork;
        newFrames = changedWork->mCookFrames;
        SetPictureAnim(changedWork->mPictures[3], newFrames / 0xf0 + 7);
        work->mWork->mFoodChanged = TRUE;
    }
    FreePictureAndClearPointer(&work->mPicture);
    if (gSauteTossRecipe->mAdds[work->mIndex].mKind != SAUTE_TOSS_ADD_FADES) {
        work->mRemoveRequested = TRUE;
    } else {
        SauteTossCreateFadePicture();
        work->mUpdateCallback = AdvanceSauteTossFadeOut;
        work->mIndex = 0;
        work->mStateFrames = 0;
    }
    work->mWork->mState = SAUTE_TOSS_STATE_TOSSING;
}

void SauteTossCreateFadePicture(void) {
    struct SauteTossAddWork *work;

    work = GetCurrentTask();
    work->mPicture = CreatePicture(PICTURE_KIND_3D_CELL, &gSauteTossFiles[1], 0, 1, 0);
    work->mPicture->mX = 0x80;
    work->mPicture->mY = 0x48;
    work->mPicture->mPriority = 0x14;
    work->mPicture->mAlpha = 0x10;
}

void AdvanceSauteTossFadeOut(void) {
    struct SauteTossAddWork *work;
    s32 frames;

    work = GetCurrentTask();
    work->mStateFrames = work->mStateFrames + 1;
    if (work->mIndex == 0) {
        if (work->mStateFrames == 0x1e) {
            work->mStateFrames = 0;
            work->mIndex = 1;
        }
        return;
    }
    frames = work->mStateFrames;
    work->mPicture->mAlpha = 0x10 - (frames << 4) / 0x1e;
    if (work->mStateFrames != 0x1e) {
        return;
    }
    FreePictureAndClearPointer(&work->mPicture);
    work->mRemoveRequested = TRUE;
}
