#include "main/code_0201b118.h"
#include "main/code_020187d8.h"
#include "main/code_020194b8.h"
#include "main/code_0201a04c.h"
#include "main/code_0201aac4.h"
#include "main/code_0201f1a4.h"
#include "main/code_0202d308.h"
#include "main/code_02053788.h"

char gPercentText[4] = {0x25, 0, 0, 0};

void PrintRecipeName(void) {
    struct CookingState *cooking;
    struct TextParams *params;

    cooking = GetCooking();
    if (cooking->mCookMode == 3) {
        params = SetupTextParams(7);
        StrcpyWrapper(params->mString, gPercentText);
        StrcatWrapper(params->mString, GetMixName(cooking->mMixRecipeId, cooking->mBaseRecipeId));
        CreateTextFromTable(7, &gStepSelectSubFontFiles);
        return;
    }
    SetupTextParams(4)->mString = cooking->mRecipe->mName;
    CreateTextFromTable(4, &gStepSelectSubFontFiles);
}

void PrintStepInfo(void) {
    struct CookingState *cooking;

    cooking = GetCooking();
    DeleteTextsOfKind(PICTURE_KIND_MAIN);
    SetupTextParams(5)->mString = cooking->mStepInfo->mTitle;
    CreateTextFromTable(5, &gStepSelectMainFontFiles);
    SetupTextParams(6)->mString = cooking->mStepInfo->mInstructions;
    CreateTextFromTable(6, &gStepSelectMainFontFiles);
}
