#include "main/code_02023ab0.h"
#include "main/code_020187d8.h"
#include "main/code_020194b8.h"
#include "main/code_0201f1a4.h"
#include "main/code_020222d8.h"
#include "main/code_020232a0.h"
#include "main/code_0202d308.h"
#include "main/code_0202ec14.h"
#include "main/code_02053080.h"
#include "main/code_0201a04c.h"

char data_020aed60[4] = "$";
char data_020aed64[4] = "$";
char data_020aed68[4] = "$";
char data_020aed6c[4] = "$";
char data_020aed70[4] = "%";
struct PictureFiles gPopupFontFiles;
struct PictureFiles gPromptFontFiles;

void PrintMixName(void) {
    struct TextParams *params;

    GetCooking();
    DeleteTextsOfKind(PICTURE_KIND_MAIN);
    params = SetupTextParams(0x23);
    StrcpyWrapper(params->mString, data_020aed70);
    StrcatWrapper(params->mString, GetMixName(gFirstMixRecipe, gSelectedRecipe));
    CreateTextFromTable(0x23, &gPopupFontFiles);
}

void PrintNewRecipeText(void) {
    struct TextParams *params;

    GetCooking();
    DeleteTextsOfKind(PICTURE_KIND_MAIN);
    SetupTextParams(0x35);
    CreateTextFromTable(0x35, &gPopupFontFiles);
    SetupTextParams(0x37);
    CreateTextFromTable(0x37, &gPopupFontFiles);
    params = SetupTextParams(0x36);
    StrcpyWrapper(params->mString, GetRecipe(GetNewRecipeId())->mName);
    CreateTextFromTable(0x36, &gPopupFontFiles);
}

void PrintRecipePrompt(void) {
    struct CookingState *cooking;
    s32 selected;
    s32 firstMix;
    struct Recipe *firstRecipe;
    struct TextParams *partnerParams;
    struct Recipe *recipe;
    struct TextParams *pairParams;
    struct TextParams *mixParams;
    struct TextParams *singleParams;

    cooking = GetCooking();
    DeleteTextsOfKind(PICTURE_KIND_SUB);
    if (GetNewRecipeId() != 0) {
        if (GetUnlockedRecipeCount() == 0x4c) {
            PlaySoundEffect(0x14);
            SetupTextParams(0x38);
            CreateTextFromTable(0x38, &gPromptFontFiles);
            return;
        }
        SetupTextParams(0x34);
        CreateTextFromTable(0x34, &gPromptFontFiles);
        return;
    }
    selected = gSelectedRecipe;
    if (selected == 0) {
        if (cooking->mCookMode == 3) {
            firstMix = gFirstMixRecipe;
            if (firstMix != 0) {
                firstRecipe = GetRecipe(firstMix);
                partnerParams = SetupTextParams(0x1d);
                partnerParams->mString = firstRecipe->mUnk_08;
                CreateTextFromTable(0x1d, &gPromptFontFiles);
                if (StrstrWrapper(partnerParams->mString, data_020aed60)) {
                    SetupTextParams(0x1f);
                    CreateTextFromTable(0x1f, &gPromptFontFiles);
                    return;
                }
                SetupTextParams(0x1e);
                CreateTextFromTable(0x1e, &gPromptFontFiles);
                return;
            }
            SetupTextParams(0x19);
            CreateTextFromTable(0x19, &gPromptFontFiles);
            return;
        }
        SetupTextParams(0x19);
        CreateTextFromTable(0x19, &gPromptFontFiles);
        return;
    }
    if (gConfirmingMix != FALSE) {
        SetupTextParams(0x24);
        CreateTextFromTable(0x24, &gPromptFontFiles);
        return;
    }
    recipe = GetRecipe(selected);
    if (cooking->mCookMode == 3) {
        if (gFirstMixRecipe != 0) {
            pairParams = SetupTextParams(0x20);
            pairParams->mString = recipe->mUnk_08;
            CreateTextFromTable(0x20, &gPromptFontFiles);
            if (StrstrWrapper(pairParams->mString, data_020aed64)) {
                SetupTextParams(0x22);
                CreateTextFromTable(0x22, &gPromptFontFiles);
                return;
            }
            SetupTextParams(0x21);
            CreateTextFromTable(0x21, &gPromptFontFiles);
            return;
        }
        mixParams = SetupTextParams(0x1a);
        mixParams->mString = recipe->mUnk_08;
        CreateTextFromTable(0x1a, &gPromptFontFiles);
        if (StrstrWrapper(mixParams->mString, data_020aed68)) {
            SetupTextParams(0x1c);
            CreateTextFromTable(0x1c, &gPromptFontFiles);
            return;
        }
        SetupTextParams(0x1b);
        CreateTextFromTable(0x1b, &gPromptFontFiles);
        return;
    }
    singleParams = SetupTextParams(0x1a);
    singleParams->mString = recipe->mUnk_08;
    CreateTextFromTable(0x1a, &gPromptFontFiles);
    if (StrstrWrapper(singleParams->mString, data_020aed6c)) {
        SetupTextParams(0x1c);
        CreateTextFromTable(0x1c, &gPromptFontFiles);
        return;
    }
    SetupTextParams(0x1b);
    CreateTextFromTable(0x1b, &gPromptFontFiles);
}
