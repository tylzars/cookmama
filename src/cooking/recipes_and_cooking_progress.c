#include "cooking/recipes_and_cooking_progress.h"
#include "file_path_and_open_close_commands.h"
#include "system/task_and_memory_block.h"
#include "cooking/cooking_state_and_save_data.h"
#include "wireless/multiboot.h"
#include "menu/error_screen.h"
#include "menu/step_select.h"
#include "menu/result.h"
#include "menu/title_menu_and_step_intro.h"
#include "graphics/text_table.h"
#include "steps/separate_stock.h"
#include "steps/separate_sprouts.h"
#include "cooking/step_result_advance.h"
#include "menu/clamp_press_helpers_and_info_menu.h"
#include "graphics/text.h"
#include "system/sound_playback.h"
#include "system/game_init_scene_change_and_save_data.h"
#include "system/changed_save_write_and_language.h"
#include "system/task_list_save_and_start_up.h"
#include "steps/pan_fry_roll_egg.h"
#include "steps/tenderize.h"
#include "steps/melt_butter.h"
#include "steps/slice_up.h"
#include "steps/peel_egg.h"
#include "steps/beat_egg.h"
#include "steps/place_on_stick.h"
#include "steps/coat.h"
#include "steps/toss_pan.h"
#include "steps/cook_amount.h"
#include "steps/roll_dough.h"
#include "widgets/piece_counter.h"
#include "steps/cut_shape.h"
#include "steps/pour_hot_water.h"
#include "steps/rice_ball.h"
#include "steps/sandwich.h"
#include "steps/slice_onion.h"
#include "steps/roll_coating.h"
#include "steps/wash_rice.h"
#include "steps/remove_tendon.h"
#include "steps/measure_rice.h"
#include "steps/deep_fry.h"
#include "steps/mash_potato.h"
#include "steps/grate.h"
#include "steps/make_shape.h"
#include "steps/draw_sauce.h"
#include "steps/knead.h"
#include "steps/tear_leaf.h"
#include "steps/chop.h"
#include "steps/stuff_cabbage.h"
#include "steps/peel.h"
#include "steps/charcoal_grill.h"
#include "steps/weigh_meat.h"
#include "steps/fold_dumpling.h"
#include "steps/peel_shrimp.h"
#include "steps/spring_roll.h"
#include "steps/roll_meatball.h"
#include "steps/stuff.h"
#include "steps/pound_rice.h"
#include "steps/roll_sushi.h"
#include "cooking/stage_message.h"
#include "steps/saute.h"
#include "steps/add_ingredients.h"
#include "terminate_by_endless_halt.h"
#include "multiboot_parent_events_and_receive.h"
#include "multiboot_communication.h"
#include "wireless/wireless_state.h"
#include "wireless/wireless_session.h"
#include "graphics/shapes_display_and_picture_setup.h"
#include "graphics/shape_drawing.h"
#include "system/text_lines_files_and_fades.h"
#include "system/sound_renderers_memory_and_picture_loading.h"
#include "system/touch.h"
#include "multiboot_parent_callback_and_block_info.h"
#include "registers.h"
#include "steps/pour_pot.h"
#include "system/memory_and_string_wrappers.h"
#include "steps/add_toppings.h"
#include "steps/arrange_plate.h"
#include "steps/fry_dumpling.h"
#include "steps/pan_fry_egg.h"
#include "steps/steam.h"
#include "steps/break_egg.h"
#include "steps/cut.h"
#include "system/random_font_files_and_number_text.h"
#include "graphics/vram_pool.h"
#include "steps/rice_timer.h"
#include "steps/cut_squid.h"
#include "steps/remove_foam.h"
#include "steps/peel_potato.h"
#include "steps/saute_toss.h"
#include "steps/sushi_rice.h"
#include "widgets/meter.h"
#include "widgets/yaji.h"
#include "system/microphone.h"
#include "system/keys.h"
#include "steps/stew.h"
#include "steps/pan_fry.h"
#include "widgets/caption_and_heat_knob.h"
#include "widgets/clock_bubble_and_picture_helpers.h"
#include "steps/slice.h"
#include "steps/separate_yolk.h"
#include "steps/coat_foods.h"

#include "cooking/recipe_tables.h"

struct CookingState gCooking;
s32 gNewRecipeId;
void (*gCookingNextScene)();
s32 gStepTitleUnused;
struct PauseTextSlots gPauseTextSlots;

void AdvanceCooking(void) {
    void (**nextScene)();
    struct CookingState *cooking;
    s32 i;
    s32 added;
    struct Recipe *baseRecipe;

    nextScene = GetCurrentTask();
    cooking = GetCooking();
    gCookingNextScene = StepSelectInit;
    if (cooking->mStarted == FALSE) {
        if (cooking->mCookMode == COOK_MODE_RECIPE || cooking->mCookMode == COOK_MODE_PRACTICE ||
            cooking->mCookMode == COOK_MODE_MIX) {
            if (cooking->mCookMode == COOK_MODE_MIX) {
                cooking->mBaseRecipeId = cooking->mRecipeId;
                cooking->mRecipeId = cooking->mMixRecipeId;
            }
            cooking->mRecipe = GetRecipe(cooking->mRecipeId);
            cooking->mRecipeStepCount = cooking->mStepCount = 0;
            for (i = 0; cooking->mRecipe->mStepIds[i] != 0; i++) {
                cooking->mRecipeStepCount++;
                if (cooking->mRecipe->mStepIds[i] < STEP_ID_END) {
                    cooking->mSteps[cooking->mStepIndex + cooking->mStepCount].mStepId = cooking->mRecipe->mStepIds[i];
                    cooking->mStepCount++;
                }
            }
            if (cooking->mCookMode == COOK_MODE_MIX) {
                baseRecipe = GetRecipe(cooking->mBaseRecipeId);
                for (i = 0, added = 0; baseRecipe->mStepIds[i] != 0; i++) {
                    if (baseRecipe->mStepIds[i] < STEP_ID_END && IsStepKeptInMix(0, baseRecipe->mStepIds[i]) != FALSE) {
                        cooking->mSteps[cooking->mStepCount].mStepId = baseRecipe->mStepIds[i];
                        added++;
                        cooking->mStepCount++;
                    }
                }
            }
            RefreshCurrentStep();
            cooking->mStarted = TRUE;
        } else if (cooking->mCookMode == COOK_MODE_SINGLE_STEP) {
            cooking->mSteps[cooking->mStepIndex].mStepId = cooking->mStepId;
            RefreshCurrentStep();
            gCookingNextScene = cooking->mStepInfo->mSceneFunc;
            StopMusic();
            cooking->mStarted = TRUE;
            cooking->mStepStatus = STEP_STATUS_PLAYING;
        }
    } else if (cooking->mCookMode == COOK_MODE_RECIPE || cooking->mCookMode == COOK_MODE_MIX) {
        cooking->mRecipeStepIndex++;
        cooking->mStepIndex++;
        if (cooking->mCookMode == COOK_MODE_MIX) {
            if (cooking->mRecipe->mStepIds[cooking->mRecipeStepIndex] > RECIPE_CHANGE_ID_BASE) {
                cooking->mRecipeStepIndex++;
            }
            if (IsStepKeptInMix(cooking->mRecipeStepIndex, 0) == FALSE) {
                cooking->mRecipeStepIndex++;
            }
        }
        if (cooking->mRecipeStepIndex != 0) {
            if (cooking->mRecipe->mStepIds[cooking->mRecipeStepIndex] == 0) {
                if (cooking->mCookMode == COOK_MODE_MIX) {
                    if (cooking->mRecipeId == cooking->mMixRecipeId) {
                        cooking->mRecipeId = cooking->mBaseRecipeId;
                        cooking->mRecipe = GetRecipe(cooking->mRecipeId);
                        cooking->mRecipeStepIndex = 0;
                        cooking->mStepCount = cooking->mStepIndex;
                        added = 0;
                        for (i = cooking->mRecipeStepIndex; cooking->mRecipe->mStepIds[i] != 0; i++) {
                            cooking->mSteps[cooking->mStepIndex + added].mStepId = 0;
                            added++;
                        }
                        added = 0;
                        for (i = cooking->mRecipeStepIndex; cooking->mRecipe->mStepIds[i] != 0; i++) {
                            if (cooking->mRecipe->mStepIds[i] < STEP_ID_END && IsStepKeptInMix(i, 0) != FALSE) {
                                cooking->mSteps[cooking->mStepIndex + added].mStepId = cooking->mRecipe->mStepIds[i];
                                added++;
                                cooking->mStepCount++;
                            }
                        }
                        RefreshCurrentStep();
                    } else {
                        RecordRecipeScore(ComputeRecipeScore());
                        gCookingNextScene = ResultInit;
                    }
                } else {
                    UnlockRecipes();
                    UnlockSingleSteps();
                    RecordRecipeScore(ComputeRecipeScore());
                    gCookingNextScene = ResultInit;
                }
            } else {
                RefreshCurrentStep();
            }
        }
    } else if (cooking->mCookMode == COOK_MODE_SINGLE_STEP) {
        cooking->mStage.mStageIndex++;
        if (cooking->mStage.mOutcome != STAGE_OUTCOME_NEXT) {
            gCookingNextScene = InitSingleStepMenu;
        } else {
            gCookingNextScene = StageMessageInit;
            cooking->mStepStatus = STEP_STATUS_PLAYING;
        }
    }
    *nextScene = gCookingNextScene;
    SetIntroPlaying(TRUE);
}

s32 RefreshCurrentStep(void) {
    struct CookingState *cooking;
    s32 mode;
    s32 changeIndex;
    s32 entry;

    cooking = GetCooking();
    cooking->mStepId = cooking->mSteps[cooking->mStepIndex].mStepId;
    cooking->mStepInfo = GetStepInfo(cooking->mStepId);
    cooking->mStepVariant = cooking->mStepInfo->mVariant;
    mode = cooking->mCookMode;
    if (mode != COOK_MODE_RECIPE) {
        return mode;
    }
    changeIndex = RECIPE_CHANGE_ID_BASE;
    entry = cooking->mRecipe->mStepIds[cooking->mRecipeStepIndex];
    if (entry > changeIndex) {
        changeIndex = entry - RECIPE_CHANGE_ID_BASE;
        cooking->mRecipeChangeIndex = changeIndex;
    }
    return changeIndex;
}

s32 PrintStepTitle(void *files) {
    struct CookingState *cooking;
    struct TextParams *params;
    s32 slot;

    cooking = GetCooking();
    if (!cooking->mStepInfo) {
        return -1;
    }
    gStepTitleUnused = 0;
    params = SetupTextParams(0xb);
    params->mString = cooking->mStepInfo->mTitle;
    slot = CreateTextFromTable(0xb, files);
    ResetTextModeAndAddFlags(params->mPictureKind, slot, PICTURE_KEEP_LOOK);
    return slot;
}

void ShowPauseTexts(void) {
    struct CookingState *cooking;
    struct PictureFiles *fontFiles;
    struct TextParams *singleHeadingParams;
    s32 singleHeadingSlot;
    struct TextParams *singleTextParams;
    s32 singleTextSlot;
    struct TextParams *headingParams;
    s32 headingSlot;
    struct TextParams *instructionParams;
    s32 instructionSlot;

    cooking = GetCooking();
    fontFiles = GetFontFiles(PICTURE_TARGET_SUB);
    if (!cooking->mStepInfo) {
        return;
    }
    if (cooking->mCookMode == COOK_MODE_SINGLE_STEP) {
        gPauseTextSlots.mInstructionSlot = 0;
        gPauseTextSlots.mHeadingSlot = 0;
        singleHeadingParams = SetupTextParams(0xd);
        singleHeadingSlot = CreateTextFromTable(0xd, fontFiles);
        gPauseTextSlots.mHeadingSlot = singleHeadingSlot;
        ResetTextModeAndAddFlags(singleHeadingParams->mPictureKind, singleHeadingSlot, PICTURE_KEEP_LOOK);
        singleTextParams = SetupTextParams(0xe);
        singleTextParams->mString = GetSingleStepByStepId(cooking->mStepId)->mText;
        singleTextSlot = CreateTextFromTable(0xe, fontFiles);
        gPauseTextSlots.mInstructionSlot = singleTextSlot;
        ResetTextModeAndAddFlags(singleTextParams->mPictureKind, singleTextSlot, PICTURE_KEEP_LOOK);
        return;
    }
    gPauseTextSlots.mInstructionSlot = 0;
    gPauseTextSlots.mHeadingSlot = 0;
    headingParams = SetupTextParams(0xd);
    headingSlot = CreateTextFromTable(0xd, fontFiles);
    gPauseTextSlots.mHeadingSlot = headingSlot;
    ResetTextModeAndAddFlags(headingParams->mPictureKind, headingSlot, PICTURE_KEEP_LOOK);
    instructionParams = SetupTextParams(0xe);
    instructionParams->mString = cooking->mStepInfo->mInstructions;
    instructionSlot = CreateTextFromTable(0xe, fontFiles);
    gPauseTextSlots.mInstructionSlot = instructionSlot;
    ResetTextModeAndAddFlags(instructionParams->mPictureKind, instructionSlot, PICTURE_KEEP_LOOK);
}

void HidePauseTexts(void) {
    DeleteText(SetupTextParams(0xd)->mPictureKind, gPauseTextSlots.mHeadingSlot);
    DeleteText(SetupTextParams(0xe)->mPictureKind, gPauseTextSlots.mInstructionSlot);
}

void RecordStepResult(s32 result) {
    struct CookingState *cooking;
    struct SingleStepRecord *records;
    s32 singleIndex;
    struct SingleStep *singleStep;
    struct SingleStepRecord *record;
    s32 recordBase;
    s32 stage;
    s32 recordAddress;
    s32 pointBase;
    s32 points;
    s32 pointAddress;
    s32 goalIndex;
    s32 recordIndex;
    s32 goalRecordIndex;

    cooking = GetCooking();
    cooking->mStepStatus = STEP_STATUS_SCORED;
    if (cooking->mStepInfo == NULL) {
        return;
    }
    if (cooking->mCookMode == COOK_MODE_SINGLE_STEP) {
        if (cooking->mStage.mOutcome != STAGE_OUTCOME_NEXT) {
            cooking->mGoalWithoutRecord = FALSE;
            records = (GetSaveData())->mSingleSteps;
            singleIndex = GetSingleStepIndex(cooking->mSteps[cooking->mStepIndex].mStepId);
            singleStep = GetSingleStep(singleIndex);
            record = &records[singleIndex];
            record->mPlayed = TRUE;
            if (singleStep->mRecordKind == RECORD_KIND_STAGES) {
                if (cooking->mStage.mOutcome == STAGE_OUTCOME_CLEARED) {
                    cooking->mSteps[cooking->mStepIndex].mResult = STEP_RESULT_GOOD;
                    record->mRecord = cooking->mStage.mStageIndex + 1;
                } else {
                    recordBase = (s32) &records->mRecord;
                    stage = cooking->mStage.mStageIndex;
                    recordAddress = recordBase + singleIndex * 3;
                    if (*(s8 *) ((u8 *) recordBase + singleIndex * 3) < stage) {
                        *((u8 *) recordAddress) = stage;
                        cooking->mSteps[cooking->mStepIndex].mResult = STEP_RESULT_FAIR;
                    } else {
                        cooking->mSteps[cooking->mStepIndex].mResult = STEP_RESULT_POOR;
                    }
                }
            } else {
                pointBase = (s32) &records->mRecord;
                cooking->mSteps[cooking->mStepIndex].mResult = STEP_RESULT_POOR;
                points = (s8) cooking->mStage.mPoints;
                pointAddress = pointBase + singleIndex * 3;
                if (*(s8 *) ((u8 *) pointBase + singleIndex * 3) < points) {
                    *((u8 *) pointAddress) = points;
                    recordIndex = cooking->mStepIndex;

                    cooking->mSteps[recordIndex].mResult--;
                    if (singleStep->mPointGoal <= (s8) cooking->mStage.mPoints) {
                        goalRecordIndex = cooking->mStepIndex;
                        cooking->mSteps[goalRecordIndex].mResult--;
                    }
                } else if (singleStep->mPointGoal <= points) {
                    goalIndex = cooking->mStepIndex;

                    cooking->mSteps[goalIndex].mResult--;
                    cooking->mGoalWithoutRecord = TRUE;
                }
            }
            AddTask(AdvanceStepResult, 0x40);
            return;
        }
        cooking->mSteps[cooking->mStepIndex].mResult = result;
        AddTask(AdvanceStepResult, 0x40);
        return;
    }
    cooking->mSteps[cooking->mStepIndex].mResult = result;
    AddTask(AdvanceStepResult, 0x40);
}

s32 GetStepStatus(void) {
    return gCooking.mStepStatus;
}

struct CookingState *GetCooking(void) {
    return &gCooking;
}

struct Recipe *GetRecipe(s32 recipeId) {
    gRecipes[recipeId].mName = gRecipeTexts[recipeId].mLanguages[GetLanguage()].mName;
    gRecipes[recipeId].mNameQuestion = gRecipeTexts[recipeId].mLanguages[GetLanguage()].mNameQuestion;
    gRecipes[recipeId].mAltName = gRecipeTexts[recipeId].mLanguages[GetLanguage()].mAltName;
    return &gRecipes[recipeId];
}

char *GetMixName(s32 mixRecipeId, s32 baseRecipeId) {
    s32 mix;
    s32 base;

    for (mix = 0; gMixRecipeIds[mix] != 0; mix++) {
        if (mixRecipeId == gMixRecipeIds[mix]) {
            break;
        }
    }
    if (gMixRecipeIds[mix] == 0) {
        return gRecipeTexts[0].mLanguages[0].mName;
    }
    for (base = 0; gMixBaseRecipeIds[base] != 0; base++) {
        if (baseRecipeId == gMixBaseRecipeIds[base]) {
            break;
        }
    }
    if (gMixBaseRecipeIds[base] == 0) {
        return gRecipeTexts[0].mLanguages[0].mName;
    }
    return gMixNames[GetLanguage()][base][mix];
}

s32 *GetStarterRecipeIds(s32 first) {
    return &gStarterRecipeIds[first];
}

struct StepInfo *GetStepInfo(s32 stepId) {
    struct CookingState *cooking;
    s32 singleIndex;

    cooking = GetCooking();
    if (cooking->mCookMode == COOK_MODE_SINGLE_STEP) {
        singleIndex = GetSingleStepIndex(cooking->mSteps[cooking->mStepIndex].mStepId);
        gStepInfos[stepId].mTitle = gSingleStepTitles[singleIndex].mLanguages[GetLanguage()];
    } else {
        gStepInfos[stepId].mTitle = gStepTitles[stepId].mLanguages[GetLanguage()];
    }
    gStepInfos[stepId].mInstructions = gStepInstructions[stepId].mLanguages[GetLanguage()];
    return &gStepInfos[stepId];
}

void *GetRecipeChange(s32 index) {
    return &gRecipeChanges[index];
}

struct SingleStep *GetSingleStep(s32 index) {
    gSingleSteps[index].mText = gSingleStepTexts[index].mLanguages[GetLanguage()];
    return &gSingleSteps[index];
}

struct SingleStep *GetSingleStepByStepId(s32 stepId) {
    return GetSingleStep(GetSingleStepIndex(stepId));
}

s32 GetSingleStepIndex(s32 stepId) {
    struct SingleStep *steps;
    s32 i;

    steps = GetSingleStep(0);
    i = 0;
    if (steps[0].mRecordKind != RECORD_KIND_END) {
        do {
            if (stepId == steps[i].mStepId) {
                return i;
            }
            i++;
        } while (steps[i].mRecordKind != RECORD_KIND_END);
    }
    return 0;
}

s32 GetUnlockedRecipeCount(void) {
    s32 order;
    s32 i;
    s32 highest;
    struct SaveData *save;

    save = GetSaveData();
    highest = 0;
    i = 0;
    do {
        order = save->mRecipes[i].mUnlockOrder;
        i++;
        if (order > highest) {
            highest = order;
        }
    } while (i < 0x51);
    return highest;
}

s32 GetRecipeIdByOrder(s32 order) {
    struct SaveData *save;
    s32 recipe;

    save = (struct SaveData *) GetSaveData();
    for (recipe = 0; recipe < 0x51; recipe++) {
        if (order == save->mRecipes[recipe].mUnlockOrder) {
            return recipe;
        }
    }
    return 0;
}

s32 GetUnlockedSingleStepCount(void) {
    s32 order;
    s32 i;
    s32 highest;
    struct SaveData *save;
    s32 count;

    count = GetSingleStepCount();
    save = (struct SaveData *) GetSaveData();
    highest = 0;
    i = 0;
    if (count > 0) {
        do {
            order = save->mSingleSteps[i].mUnlockOrder;
            i++;
            if (order > highest) {
                highest = order;
            }
        } while (i < count);
    }
    return highest;
}

s32 GetSingleStepCount(void) {
    struct SingleStep *steps;
    s32 i;
    s32 count;

    steps = GetSingleStep(0);
    i = 0;
    count = 0;
    if (steps[0].mRecordKind != RECORD_KIND_END) {
        do {
            i++;
            count++;
        } while (steps[i].mRecordKind != RECORD_KIND_END);
    }
    return count;
}

s32 GetSingleStepIndexByOrder(s32 order) {
    struct SaveData *save;
    s32 i;

    save = (struct SaveData *) GetSaveData();
    i = 0;
    do {
        if (order == save->mSingleSteps[i].mUnlockOrder) {
            return i;
        }
        i++;
    } while (i < 0x1e);
    return 0;
}

BOOL SetRecipeBgFileNumber(struct BackgroundFileNames *background) {
    struct Recipe *recipe;
    char *charsName;
    char *paletteName;
    char *screenMapName;

    recipe = GetCooking()->mRecipe;
    if (!recipe) {
        return FALSE;
    }
    charsName = background->mSource.mCharsName;
    MemcpyWrapper(charsName + (StrlenWrapper(charsName) - 9), recipe->mNumber, 3);
    paletteName = background->mSource.mPaletteName;
    MemcpyWrapper(paletteName + (StrlenWrapper(paletteName) - 9), recipe->mNumber, 3);
    screenMapName = background->mSource.mScreenMapName;
    MemcpyWrapper(screenMapName + (StrlenWrapper(screenMapName) - 9), recipe->mNumber, 3);
    return TRUE;
}

s32 RecordRecipeScore(s32 score) {
    struct CookingState *cooking;
    struct SaveData *save;
    s32 mode;

    cooking = GetCooking();
    save = (struct SaveData *) GetSaveData();
    mode = cooking->mCookMode;
    if (mode == COOK_MODE_RECIPE) {
        if (save->mRecipes[cooking->mRecipeId].mBestScore < score) {
            save->mRecipes[cooking->mRecipeId].mBestScore = score;
        }
    } else if (mode == COOK_MODE_MIX) {
        cooking->mMixScore = score;
    }
    return 0;
}

s32 ComputeRecipeScore(void) {
    s32 doublePercent;
    s32 result;
    s32 i;
    s32 points;
    s32 count;
    struct CookingState *cooking;

    cooking = GetCooking();
    count = cooking->mStepCount;
    points = 0;
    i = 0;
    if (count > 0) {
        do {
            result = cooking->mSteps[i].mResult;
            i++;
            points += 2 - result;
        } while (i < count);
    }
    doublePercent = points * 0x64 / count;
    return doublePercent / 2;
}

void UnlockRecipes(void) {
    s32 order;
    struct CookingState *cooking;
    struct SaveData *save;
    s32 unlockId;

    order = GetUnlockedRecipeCount() + 1;
    cooking = GetCooking();
    save = GetSaveData();
    if (cooking->mCookMode != COOK_MODE_RECIPE) {
        return;
    }
    if (save->mRecipes[cooking->mRecipeId].mUnlockOrder == 0) {
        save->mRecipes[cooking->mRecipeId].mUnlockOrder = order;
        save->mRecipes[cooking->mRecipeId].mBestScore = -1;
    }
    order = GetUnlockedRecipeCount() + 1;
    unlockId = cooking->mRecipe->mUnlockRecipeId;
    if (unlockId == 0) {
        return;
    }
    if (save->mRecipes[unlockId].mUnlockOrder != 0) {
        return;
    }
    SetNewRecipeId(unlockId);
    save->mRecipes[cooking->mRecipe->mUnlockRecipeId].mUnlockOrder = order;
    save->mRecipes[cooking->mRecipe->mUnlockRecipeId].mBestScore = -1;
}

void UnlockSingleSteps(void) {
    s32 i;
    s32 j;
    struct CookingState *cooking;
    struct SaveData *save;
    struct SingleStep *singleSteps;
    struct StepInfo *info;

    cooking = GetCooking();
    save = GetSaveData();
    singleSteps = GetSingleStep(0);
    if (cooking->mCookMode != COOK_MODE_RECIPE) {
        return;
    }
    for (i = 0; i < cooking->mStepCount; i++) {
        info = GetStepInfo(cooking->mSteps[i].mStepId);
        for (j = 0; singleSteps[j].mRecordKind != RECORD_KIND_END; j++) {
            if (info->mGameKind == GetStepInfo(singleSteps[j].mStepId)->mGameKind) {
                if (save->mSingleSteps[j].mUnlockOrder == 0) {
                    save->mSingleSteps[j].mUnlockOrder = GetUnlockedSingleStepCount() + 1;
                }
                break;
            }
        }
    }
}

// FALSE for a step a mixed dish skips. With no step id, checks the step at position only if it is the recipe's last.
BOOL IsStepKeptInMix(s32 position, s32 stepId) {
    BOOL kept;
    struct CookingState *cooking;
    struct StepInfo *info;
    s32 i;

    kept = TRUE;
    cooking = GetCooking();
    info = GetStepInfo(cooking->mRecipe->mStepIds[position]);
    if (stepId == 0) {
        if (cooking->mRecipe->mStepIds[position + 1] != 0) {
            return kept;
        }
    } else {
        info = GetStepInfo(stepId);
    }
    for (i = 0; gMixSkippedGameKinds[i] != -1; i++) {
        if (info->mGameKind == gMixSkippedGameKinds[i]) {
            kept = FALSE;
            break;
        }
    }
    return kept;
}

static inline u16 SaveDataRandom(u16 limit) {
    struct RandomState *random;

    random = GetRandomState();
    random->mValue = random->mMultiplier * random->mValue + random->mIncrement;
    if (limit == 0) {
        return random->mValue >> 0x10;
    }
    return ((random->mValue >> 0x10) * limit) >> 0x10;
}

// Clears the save and gives the starter recipes unlock orders in random order.
void ResetSaveData(void) {
    u16 usedOrders;
    s32 starterCount;
    s32 *starters;
    struct SaveData *save;
    struct SingleStep *singleSteps;
    s32 i;
    s32 order;

    usedOrders = 0;
    starters = GetStarterRecipeIds(0);
    save = (struct SaveData *) GetSaveData();
    singleSteps = GetSingleStep(0);
    MemsetWrapper(save, 0, SAVE_DATA_SIZE);
    SetSaveDataMagic();
    for (i = 0; starters[i] != 0; i++) {
    }
    starterCount = i;
    i = 0;
    while (starters[i] != 0) {
        do {
            order = SaveDataRandom(starterCount) + 1;
        } while ((usedOrders & (1 << order)) != 0);
        usedOrders |= 1 << order;
        save->mRecipes[starters[i]].mUnlockOrder = order;
        save->mRecipes[starters[i]].mBestScore = -1;
        i++;
    }
    for (i = 0; singleSteps[i].mRecordKind != RECORD_KIND_END; i++) {
        save->mSingleSteps[i].mRecord = 0;
    }
}

s32 GetNewRecipeId(void) {
    return gNewRecipeId;
}

void SetNewRecipeId(s32 recipeId) {
    gNewRecipeId = recipeId;
}
