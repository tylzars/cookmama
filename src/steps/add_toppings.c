#include "steps/add_toppings.h"
#include "cooking/cooking_state_and_save_data.h"
#include "formatted_print_and_word_locking.h"
#include "file_path_and_open_close_commands.h"
#include "animation_controller_frame_playback.h"
#include "fixed_arctangent.h"
#include "system/main.h"
#include "menu/result.h"
#include "menu/title_menu_and_step_intro.h"
#include "menu/clamp_press_helpers_and_info_menu.h"
#include "graphics/picture.h"
#include "graphics/shape_drawing.h"
#include "system/text_lines_files_and_fades.h"
#include "graphics/text.h"
#include "system/sound_renderers_memory_and_picture_loading.h"
#include "system/sound_playback.h"
#include "system/game_init_scene_change_and_save_data.h"
#include "system/changed_save_write_and_language.h"
#include "system/task_list_save_and_start_up.h"
#include "steps/melt_butter.h"
#include "widgets/clock_bubble_and_picture_helpers.h"
#include "widgets/piece_counter.h"
#include "widgets/button.h"
#include "system/keys.h"
#include "system/touch.h"
#include "system/random_font_files_and_number_text.h"
#include "registers.h"

// [0] sp10
// [1] sp13
// [2] main font
// [3] font
struct PictureFiles gAddToppingsFiles[4];

void AddToppingsInit(void) {
    struct SceneTask *task;
    s32 variant;

    task = GetCurrentTask();
    variant = GetCooking()->mStepVariant;
    if (variant >= 3) {
        variant = 2;
    }
    gAddToppingsVariant = variant;
    AddToppingsLoadScreen();
    AddToppingsLoad();
    AddTask(AdvanceFadeIn, 0xff01);
    AddTask(UpdateTouch, 5);
    AddTask(UpdateKeys, 5);
    AddCommonTasks(TRUE);
    RequestNextScene(NULL);
    AddTask(AddToppingsStart, 0x10);
    task->mUpdateCallback = UpdateSceneRequest;
    task->mExitCallback = AddToppingsExit;
    SetDisplaysOn(1);
}

void AddToppingsExit(void) {
    s32 i;

    DeleteAllTexts();
    FreeAllPictures();
    for (i = 0; i < 0x21; i++) {
        gAddToppingsPictures[i] = NULL;
    }
    for (i = 0; i < 4; i++) {
        ReleasePictureFiles(&gAddToppingsFiles[i]);
    }
}
struct AddToppingsLayout gAddToppingsLayouts[3] = {{0, 10, 6, 128, 96}, {1, 11, 5, 128, 96}, {2, 12, 3, 128, 96}};

s32 AddToppingsLoadScreen(void) {
    char *palettePath = "data/tonaki/bg/MG_bg53_a00.NCLR";
    s32 power;
    struct BackgroundFileNames backgrounds[3] = {
        {{3, "data/com/bg/MG_bg00_a00a.NCGR", "data/com/bg/MG_bg00_a00a.NCLR", "data/com/bg/MG_bg00_a00a.NSCR"},
         0,
         0,
         1},
        {{2, "data/tonaki/bg/MG_bg53_a00a.NCGR", 0, "data/tonaki/bg/MG_bg53_a00a.NSCR"}, 0, 2, 4},
        {{1, "data/tonaki/bg/MG_bg53_a00.NCGR", 0, "data/tonaki/bg/MG_bg53_a00.NSCR"}, 0, 3, 6},
    };

    OS_SPrintf(backgrounds[2].mSource.mCharsName + 0x19, "%d.NCGR", gAddToppingsLayouts[gAddToppingsVariant].mBgNumber);
    OS_SPrintf(backgrounds[2].mSource.mScreenMapName + 0x19, "%d.NSCR",
               gAddToppingsLayouts[gAddToppingsVariant].mBgNumber);
    ResetDisplayAndVramPools();
    InitDisplayAndVramPools();
    LoadBackground(&backgrounds[0], NULL);
    LoadBackground(&backgrounds[1], NULL);
    LoadBackground(&backgrounds[2], NULL);
    OS_SPrintf(palettePath + 0x19, "%d.NCLR", gAddToppingsLayouts[gAddToppingsVariant].mBgNumber);
    LoadPaletteRange(0, 1, 5, 8, palettePath);
    if (gAddToppingsVariant == 0) {
        LoadPaletteRange(0, 1, 9, 4, "data/tonaki/bg/MG_bg53_a00a.NCLR");
    }
    LoadCookUBackgrounds();
    if (gAddToppingsVariant == 0) {
        reg_GX_DISPCNT =
            (reg_GX_DISPCNT & ~DISPLAY_PLANES_MASK) |
            (DISPLAY_PLANE_BG0 | DISPLAY_PLANE_BG1 | DISPLAY_PLANE_BG2 | DISPLAY_PLANE_BG3 | DISPLAY_PLANE_OBJ);
    } else {
        reg_GX_DISPCNT = (reg_GX_DISPCNT & ~DISPLAY_PLANES_MASK) |
                         (DISPLAY_PLANE_BG0 | DISPLAY_PLANE_BG1 | DISPLAY_PLANE_BG3 | DISPLAY_PLANE_OBJ);
    }
    power = reg_GX_POWCNT & ~POWER_MAIN_ENGINE_ON_TOP;
    reg_GX_POWCNT = power;
    return power;
}

void AddToppingsLoad(void) {
    struct PictureFileNames pictureNames[4] = {
        {{0, 0, "data/tonaki/obj/MG053_sp10*.NCBR", "data/tonaki/obj/MG053_sp10.NCER",
          "data/tonaki/obj/MG053_sp10.NANR", "data/tonaki/obj/MG053_sp10.NCLR"}},
        {{0, 0, "data/tonaki/obj/MG053_sp13.NCBR", "data/tonaki/obj/MG053_sp13.NCER", "data/tonaki/obj/MG053_sp13.NANR",
          "data/tonaki/obj/MG053_sp13.NCLR"}},
        {{1, "data/font/obj/font_base00.NCGR", 0, "data/font/obj/font_base00.NCER"}},
        {{2, "data/font/obj/font_base00.NCGR", 0, "data/font/obj/font_base00.NCER"}},
    };

    SetPictureFileNumber(&pictureNames[0], 0x18, gAddToppingsLayouts[gAddToppingsVariant].mSpNumber);
    LoadPictureFiles(&pictureNames[0], &gAddToppingsFiles[0]);
    LoadPictureFiles(&pictureNames[1], &gAddToppingsFiles[1]);
    LoadPictureFiles(&pictureNames[2], &gAddToppingsFiles[2]);
    LoadPictureFiles(&pictureNames[3], &gAddToppingsFiles[3]);
    CreateCookUPictures(0);
    LoadFontPalette(3);
}

void AddToppingsStart(void) {
    struct AddToppingsWork *work;
    s32 i;

    work = GetCurrentTask();
    work->mFlags = 0;
    work->mToggleTimer = 0;
    work->mButtonTimer = 0;
    work->mPlacedCount = 0;
    AddToppingsPrintTitle();
    AddToppingsCreatePictures();
    for (i = 0; i < 0x1e; i++) {
        gAddToppingsOrder[i] = -1;
        gAddToppingsPieceUsed[i] = FALSE;
    }
    work->mUpdateCallback = AddToppingsWaitStart;
}

void AddToppingsWaitStart(void) {
    void (**work)();
    s32 variant;
    s32 i;
    s32 buttonY;

    work = GetCurrentTask();
    if (IsIntroPlaying() != 0) {
        return;
    }
    variant = gAddToppingsVariant;
    if (variant != 2) {
        i = 0;
        if (gAddToppingsLayouts[variant].mKindCount > 0) {
            buttonY = 0x10;
            do {
                ShowKeptButton(i, &gAddToppingsFiles[0], 0xf0, buttonY, i + 2);
                i++;
                buttonY += 0x20;
            } while (i < gAddToppingsLayouts[gAddToppingsVariant].mKindCount);
        }
        ShowKeptButton(0xa, &gAddToppingsFiles[0], 0x10, 0x10, 0x10);
        *work = AddToppingsPlay;
        return;
    }
    ShowButton(0, &gAddToppingsFiles[1], 0xf0, 0x10, 0);
    *work = AddToppingsWaitCenterPicture;
}

s32 gAddToppingsVariant;
s16 gAddToppingsOrder[40];
s32 gAddToppingsPieceUsed[30];
struct Picture *gAddToppingsPictures[0x21];

s32 AddToppingsPrintTitle(void) {
    return PrintStepTitle(&gAddToppingsFiles[3]);
}

void AddToppingsCreatePictures(void) {
    s32 i;
    struct Picture *finishPicture;
    struct Picture *removeModePicture;

    GetCurrentTask();
    for (i = 0; i < 0x1e; i++) {
        gAddToppingsPictures[i] = CreatePicture(PICTURE_KIND_3D_CELL, &gAddToppingsFiles[0], 9, -1, 0);
        PlacePicture(gAddToppingsPictures[i], -0x64, 0x10, 0x21);
    }
    finishPicture = CreatePicture(PICTURE_KIND_3D_CELL, &gAddToppingsFiles[0], 0xe, -1, 0);
    gAddToppingsPictures[0x1e] = finishPicture;
    PlacePicture(finishPicture, 0x1e, 0xa0, 0x21);
    removeModePicture = CreatePicture(PICTURE_KIND_3D_CELL, &gAddToppingsFiles[0], 0x11, -1, 0);
    gAddToppingsPictures[0x20] = removeModePicture;
    PlacePicture(removeModePicture, 0x80, 0x83, 2);
}

void AddToppingsWaitCenterPicture(void) {
    void (**work)();
    struct Picture *centerPicture;
    s32 x;
    s32 y;

    work = GetCurrentTask();
    if (IsPicturePressed(gAddToppingsPictures[0x1e], FALSE) != FALSE) {
        SetPictureCell(gAddToppingsPictures[0x1e], 0xf);
        RecordStepResultWrapper(STEP_RESULT_POOR);
        *work = AddToppingsWaitEnd;
        return;
    }
    if (GetAndClosePressedButton() != 0) {
        return;
    }
    centerPicture = CreatePicture(PICTURE_KIND_3D_CELL, &gAddToppingsFiles[1], -1, 0, 0);
    x = gAddToppingsLayouts[gAddToppingsVariant].mCenterX;
    y = gAddToppingsLayouts[gAddToppingsVariant].mCenterY;
    gAddToppingsPictures[0x1f] = centerPicture;
    PlacePicture(centerPicture, x, y, 0x22);
    *work = AddToppingsShowButtons;
}

void AddToppingsShowButtons(void) {
    struct AddToppingsWork *work;
    s32 i;
    s32 y;

    work = GetCurrentTask();
    if (IsPicturePressed(gAddToppingsPictures[0x1e], FALSE) != FALSE) {
        SetPictureCell(gAddToppingsPictures[0x1e], 0xf);
        RecordStepResultWrapper(STEP_RESULT_POOR);
        work->mUpdateCallback = AddToppingsWaitEnd;
        return;
    }
    work->mToggleTimer = work->mToggleTimer + 1;
    if (work->mToggleTimer < 0x23) {
        return;
    }
    i = 0;
    work->mToggleTimer = i;
    if (gAddToppingsLayouts[gAddToppingsVariant].mKindCount > 0) {
        y = 0x10;
        do {
            ShowKeptButton(i, &gAddToppingsFiles[0], 0xf0, y, i + 2);
            i++;
            y += 0x20;
        } while (i < gAddToppingsLayouts[gAddToppingsVariant].mKindCount);
    }
    ShowKeptButton(0xa, &gAddToppingsFiles[0], 0x10, 0x10, 0x10);
    work->mUpdateCallback = AddToppingsPlay;
}

void AddToppingsPlay(void) {
    s32 buttonTimer;
    s32 result;
    struct AddToppingsWork *work;
    s32 y;
    s32 button;
    s32 i;
    s32 toggleTimer;
    s32 kind;

    work = GetCurrentTask();
    GetTouch();
    GetPressedTouch();
    if (IsPicturePressed(gAddToppingsPictures[0x1e], FALSE) != FALSE) {
        PlaySoundEffect(1);
        SetPictureCell(gAddToppingsPictures[0x1e], 0xf);
        result = work->mPlacedCount > 0 ? STEP_RESULT_GOOD : STEP_RESULT_POOR;
        RecordStepResultWrapper(result);
        work->mUpdateCallback = AddToppingsWaitEnd;
        return;
    }
    toggleTimer = work->mToggleTimer;
    if (toggleTimer > 0) {
        work->mToggleTimer = toggleTimer - 1;
    }
    buttonTimer = work->mButtonTimer;
    if (buttonTimer > 0) {
        work->mButtonTimer = buttonTimer - 1;
    }
    if (work->mButtonTimer == 1) {
        if ((work->mFlags & ADD_TOPPINGS_FLAG_REMOVE_MODE) != 0) {
            ShowKeptButton(0xa, &gAddToppingsFiles[0], 0x10, 0x10, 0x12);
        } else {
            ShowKeptButton(0xa, &gAddToppingsFiles[0], 0x10, 0x10, 0x10);
        }
    }
    button = GetAndClosePressedButton();
    if (button == 0xa && work->mButtonTimer == 0) {
        if ((work->mFlags & ADD_TOPPINGS_FLAG_REMOVE_MODE) == 0) {
            if (work->mPlacedCount == 0) {
                PlaySoundEffect(4);
            } else {
                CloseButton(0xa);
                work->mToggleTimer = 0x23;
                work->mButtonTimer = 0x24;
                PlaySoundEffect(0x15);
                gAddToppingsPictures[0x20]->mY = 0x60;
                work->mFlags = work->mFlags | ADD_TOPPINGS_FLAG_REMOVE_MODE;
                if ((work->mFlags & ADD_TOPPINGS_FLAG_FULL) == 0) {
                    kind = 0;
                    if (gAddToppingsLayouts[gAddToppingsVariant].mKindCount > 0) {
                        do {
                            CloseButton(kind);
                            kind++;
                        } while (kind < gAddToppingsLayouts[gAddToppingsVariant].mKindCount);
                    }
                }
            }
        } else if (work->mToggleTimer == 0) {
            CloseButton(0xa);
            work->mButtonTimer = 0x24;
            gAddToppingsPictures[0x20]->mY = 0x83;
            PlaySoundEffect(0x15);
            work->mFlags = work->mFlags & (0xffff & ~ADD_TOPPINGS_FLAG_REMOVE_MODE);
            if ((work->mFlags & ADD_TOPPINGS_FLAG_FULL) == 0) {
                i = 0;
                if (gAddToppingsLayouts[gAddToppingsVariant].mKindCount > 0) {
                    y = 0x10;
                    do {
                        ShowKeptButton(i, &gAddToppingsFiles[0], 0xf0, y, i + 2);
                        i++;
                        y += 0x20;
                    } while (i < gAddToppingsLayouts[gAddToppingsVariant].mKindCount);
                }
            }
        }
    }
    if ((work->mFlags & ADD_TOPPINGS_FLAG_REMOVE_MODE) == 0) {
        AddToppingsPlayAdd(button);
        return;
    }
    AddToppingsPlayRemove();
}

static inline u16 AddToppingsRandom(struct RandomState *state, u16 limit) {
    state->mValue = state->mMultiplier * state->mValue + state->mIncrement;
    if (limit == 0) {
        return state->mValue >> 0x10;
    }
    return (u32) ((state->mValue >> 0x10) * limit) >> 0x10;
}

void AddToppingsPlayAdd(s32 button) {
    s32 pressedButton;
    struct AddToppingsWork *work;
    s32 kind;
    s32 slot;
    s32 unused1;
    s32 unused2;
    s32 i;
    struct Picture *picture;
    s32 closeIndex;
    s32 picked;

    pressedButton = button;
    work = GetCurrentTask();
    GetTouch();
    slot = -1;
    if (work->mPlacedCount < 0x1e) {
        kind = 0;
        if (gAddToppingsLayouts[gAddToppingsVariant].mKindCount > 0) {
            unused1 = 0;
            unused2 = 0xc;
            do {
                if (pressedButton == kind) {
                    for (i = 0; i < 0x1e; i++) {
                        if (gAddToppingsPieceUsed[i] == 0) {
                            slot = i;
                            gAddToppingsPieceUsed[i] = TRUE;
                            break;
                        }
                    }
                    if (slot != -1) {
                        if (kind != 0) {
                            SetPictureCell(gAddToppingsPictures[slot], kind + 8);
                        } else {
                            SetPictureAnim(gAddToppingsPictures[slot], AddToppingsRandom(GetRandomState(), 2));
                        }
                        do {
                            gAddToppingsPictures[slot]->mX = gAddToppingsLayouts[gAddToppingsVariant].mCenterX - 0x40 +
                                                             AddToppingsRandom(GetRandomState(), 0x80);
                            gAddToppingsPictures[slot]->mY = gAddToppingsLayouts[gAddToppingsVariant].mCenterY - 0x40 +
                                                             AddToppingsRandom(GetRandomState(), 0x80);
                            picture = gAddToppingsPictures[slot];
                        } while (AddToppingsIsOnArea(picture->mX, picture->mY) == 0);
                        gAddToppingsOrder[work->mPlacedCount] = slot;
                        gAddToppingsPictures[slot]->mPriority = 0x21 - work->mPlacedCount;
                        work->mPlacedCount = work->mPlacedCount + 1;
                        PlaySoundEffect(0xc);
                    } else {
                        break;
                    }
                }
                kind++;
            } while (kind < gAddToppingsLayouts[gAddToppingsVariant].mKindCount);
        }
    }
    if (work->mPlacedCount == 0x1e && (work->mFlags & ADD_TOPPINGS_FLAG_FULL) == 0) {
        closeIndex = 0;
        if (gAddToppingsLayouts[gAddToppingsVariant].mKindCount > 0) {
            do {
                CloseButton(closeIndex);
                closeIndex++;
            } while (closeIndex < gAddToppingsLayouts[gAddToppingsVariant].mKindCount);
        }
        work->mFlags = work->mFlags | ADD_TOPPINGS_FLAG_FULL;
    }
    picked = AddToppingsPickPiece();
    if (picked == -1) {
        return;
    }
    gAddToppingsPictures[picked]->mPriority = 1;
    work->mDragIndex = picked;
    PlaySoundEffect(0xb);
    work->mUpdateCallback = AddToppingsDrag;
}

void AddToppingsPlayRemove(void) {
    struct AddToppingsWork *work;
    s32 picked;
    s32 flags;

    work = GetCurrentTask();
    picked = AddToppingsPickPiece();
    if (picked == -1) {
        return;
    }
    FreePictureAndClearPointer(&gAddToppingsPictures[picked]);
    gAddToppingsPictures[picked] = CreatePicture(PICTURE_KIND_3D_CELL, &gAddToppingsFiles[0], 9, -1, 0);
    PlacePicture(gAddToppingsPictures[picked], -0x64, 0x10, 0x21);
    gAddToppingsPieceUsed[picked] = FALSE;
    work->mPlacedCount = work->mPlacedCount - 1;
    PlaySoundEffect(0x16);
    flags = work->mFlags;
    if ((flags & ADD_TOPPINGS_FLAG_FULL) != 0) {
        work->mFlags = flags & (0xffff & ~ADD_TOPPINGS_FLAG_FULL);
    }
}

// Takes the topmost pressed topping out of the draw order and returns it, or -1.
s32 AddToppingsPickPiece(void) {
    struct AddToppingsWork *work;
    s32 orderIndex;
    s32 found;
    s32 picked;
    s32 last;
    s32 next;
    s32 priority;

    work = GetCurrentTask();
    found = -1;
    for (orderIndex = work->mPlacedCount - 1; orderIndex >= 0; orderIndex--) {
        if (IsPicturePressed(gAddToppingsPictures[gAddToppingsOrder[orderIndex]], FALSE) != FALSE) {
            found = orderIndex;
            picked = gAddToppingsOrder[orderIndex];
            break;
        }
    }
    if (found == -1) {
        return -1;
    }
    last = work->mPlacedCount - 1;
    if (found < last) {
        do {
            next = found + 1;
            gAddToppingsOrder[found] = gAddToppingsOrder[next];
            priority = 0x21 - found;
            gAddToppingsPictures[gAddToppingsOrder[found]]->mPriority = priority;
            found = next;
            last = work->mPlacedCount - 1;
        } while (next < last);
    }
    gAddToppingsOrder[last] = -1;
    return picked;
}

void AddToppingsDrag(void) {
    struct AddToppingsWork *work;
    struct TouchState *touch;
    s32 sineIndex;

    work = GetCurrentTask();
    touch = GetTouch();
    if (touch->mTouch != 1) {
        gAddToppingsOrder[work->mPlacedCount - 1] = work->mDragIndex;
        gAddToppingsPictures[work->mDragIndex]->mPriority = 0x21 - (work->mPlacedCount - 1);
        work->mUpdateCallback = AddToppingsPlay;
        return;
    }
    if (AddToppingsIsOnArea(touch->mX, touch->mY) != 0) {
        gAddToppingsPictures[work->mDragIndex]->mX = touch->mX;
        gAddToppingsPictures[work->mDragIndex]->mY = touch->mY;
        return;
    }
    sineIndex = FX_Atan2Idx((s16) (touch->mY - gAddToppingsLayouts[gAddToppingsVariant].mCenterY),
                            (s16) (touch->mX - gAddToppingsLayouts[gAddToppingsVariant].mCenterX)) >>
                4 << 1;
    gAddToppingsPictures[work->mDragIndex]->mX =
        gAddToppingsLayouts[gAddToppingsVariant].mCenterX + (FX_SinCosTable_[sineIndex + 1] << 6) / 0x1000;
    gAddToppingsPictures[work->mDragIndex]->mY =
        gAddToppingsLayouts[gAddToppingsVariant].mCenterY + (FX_SinCosTable_[sineIndex] << 6) / 0x1000;
}
BOOL AddToppingsIsOnArea(s32 x, s32 y) {
    s32 offsetX;
    s32 offsetY;

    offsetX = x - gAddToppingsLayouts[gAddToppingsVariant].mCenterX;
    offsetY = y - gAddToppingsLayouts[gAddToppingsVariant].mCenterY;
    return offsetX * offsetX + offsetY * offsetY < 0x1000;
}

void AddToppingsWaitEnd(void) {
    struct AddToppingsWork *work;

    work = GetCurrentTask();
    GetPressedTouch();
    if (GetStepStatus() != STEP_STATUS_DONE) {
        return;
    }
    RequestNextScene(AdvanceCooking);
    work->mRemoveRequested = TRUE;
}
