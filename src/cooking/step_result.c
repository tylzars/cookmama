#include "cooking/step_result.h"
#include "cooking/cooking_state_and_save_data.h"
#include "cooking/recipes_and_cooking_progress.h"
#include "menu/error_screen.h"
#include "menu/step_select.h"
#include "menu/result.h"
#include "graphics/picture.h"
#include "graphics/shapes_display_and_picture_setup.h"
#include "graphics/text.h"
#include "system/sound_renderers_memory_and_picture_loading.h"
#include "system/memory_and_string_wrappers.h"

// The files of each element:
// 0: info_U01_oj00*
// 1: info_U01_oj01
struct PictureFiles gStepResultFiles[2];

void StepResultExit(struct StepResultWork *work) {
    s32 i;
    struct Picture **slot;
    struct PictureFiles *files;
    s32 j;

    DeleteAllTexts();
    i = 0;
    slot = &work->mOj01Picture;
    do {
        FreePictureAndClearPointer(slot);
        i++;
        slot++;
    } while (i < 0xa);
    files = gStepResultFiles;
    j = 0;
    do {
        ReleasePictureFiles(files);
        j++;
        files++;
    } while (j < 2);
}

void StepResultLoad(void) {
    struct CookingState *cooking = GetCooking();
    s32 result;
    char *name;
    s32 digitIndex;
    s32 i;
    struct PictureFileNames fileNames[2] = {
        {{2, "data/is/menu/obj/info_U01_oj00*.NCGR", 0, "data/is/menu/obj/info_U01_oj00*.NCER",
          "data/is/menu/obj/info_U01_oj00*.NANR", "data/is/menu/obj/info_U01_oj00*.NCLR"}},
        {{2, "data/is/menu/obj/info_U01_oj01.NCGR", 0, "data/is/menu/obj/info_U01_oj01.NCER",
          "data/is/menu/obj/info_U01_oj01.NANR"}},
    };

    result = cooking->mSteps[cooking->mStepIndex].mResult;
    if (cooking->mCookMode == COOK_MODE_SINGLE_STEP && cooking->mStage.mOutcome == STAGE_OUTCOME_NEXT) {
        result = STEP_RESULT_FAIR;
    }
    name = (char *) fileNames[1].mSource.mCharsName;
    digitIndex = StrlenWrapper(name) - 6;
    name[digitIndex] = result + 0x31;
    name = (char *) fileNames[1].mSource.mCellsName;
    digitIndex = StrlenWrapper(name) - 6;
    name[digitIndex] = result + 0x31;
    name = (char *) fileNames[1].mSource.mCellAnimsName;
    digitIndex = StrlenWrapper(name) - 6;
    name[digitIndex] = result + 0x31;
    for (i = 0; i < 2; i++) {
        LoadPictureFiles(&fileNames[i], &gStepResultFiles[i]);
    }
    LoadPaletteRange(1, 2, 6, 3, "data/is/menu/obj/info_U01_oj01.NCLR");
}

void CreateStepResultPictures(struct StepResultWork *work) {
    struct CookingState *cooking;

    cooking = GetCooking();
    work->mLeadInPicture = CreatePicture(PICTURE_KIND_SUB, gStepResultFiles, -1, 1, 0);
    PlacePicture(work->mLeadInPicture, 0x80, 0x60, 2);
    SetPictureAnimSpeed(work->mLeadInPicture, 0x2000);
    work->mResultAnimPicture =
        CreatePicture(PICTURE_KIND_SUB, gStepResultFiles, -1, cooking->mSteps[cooking->mStepIndex].mResult + 3, 0);
    PlacePicture(work->mResultAnimPicture, 0x80, 0x60, 0);
    if (cooking->mCookMode != COOK_MODE_SINGLE_STEP) {
        return;
    }
    if (cooking->mStage.mOutcome != STAGE_OUTCOME_NEXT) {
        return;
    }
    SetPictureAlpha(work->mResultAnimPicture, 0);
}
