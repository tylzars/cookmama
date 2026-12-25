#include "main/code_02023ab0.h"
#include "main/code_020187d8.h"
#include "main/code_020194b8.h"
#include "main/code_0201f1a4.h"
#include "main/code_020222d8.h"
#include "main/code_020232a0.h"
#include "main/code_0202d308.h"
#include "main/code_0202ec14.h"
#include "main/code_02053080.h"

char data_020aed60[4] = "$";
char data_020aed64[4] = "$";
char data_020aed68[4] = "$";
char data_020aed6c[4] = "$";
char data_020aed70[4] = "%";
u8 gPopupFontFiles[104];
u8 gPromptFontFiles[104];

void PrintMixName(void) {
    struct TextParams *params;

    func_020197fc();
    DeleteTextsOfKind(3);
    params = SetupTextParams(0x23);
    func_020537ac(params->mString, data_020aed70);
    func_020537b8(params->mString, func_02019684(gFirstMixRecipe, gSelectedRecipe));
    CreateTextFromTable(0x23, gPopupFontFiles);
}

void PrintNewRecipeText(void) {
    struct TextParams *params;

    func_020197fc();
    DeleteTextsOfKind(3);
    SetupTextParams(0x35);
    CreateTextFromTable(0x35, gPopupFontFiles);
    SetupTextParams(0x37);
    CreateTextFromTable(0x37, gPopupFontFiles);
    params = SetupTextParams(0x36);
    func_020537ac(params->mString, func_02019758(func_02018f0c())->mUnk_04);
    CreateTextFromTable(0x36, gPopupFontFiles);
}

void PrintRecipePrompt(void) {
    struct Unk020d3328 *cooking;
    s32 selected;
    s32 firstMix;
    struct Unk020a7358 *firstRecipe;
    struct TextParams *partnerParams;
    struct Unk020a7358 *recipe;
    struct TextParams *pairParams;
    struct TextParams *mixParams;
    struct TextParams *singleParams;

    cooking = func_020197fc();
    DeleteTextsOfKind(4);
    if (func_02018f0c() != 0) {
        if (func_020194b8() == 0x4c) {
            PlaySoundEffect(0x14);
            SetupTextParams(0x38);
            CreateTextFromTable(0x38, gPromptFontFiles);
            return;
        }
        SetupTextParams(0x34);
        CreateTextFromTable(0x34, gPromptFontFiles);
        return;
    }
    selected = gSelectedRecipe;
    if (selected == 0) {
        if (cooking->mUnk_16 == 3) {
            firstMix = gFirstMixRecipe;
            if (firstMix != 0) {
                firstRecipe = func_02019758(firstMix);
                partnerParams = SetupTextParams(0x1d);
                partnerParams->mString = firstRecipe->mUnk_08;
                CreateTextFromTable(0x1d, gPromptFontFiles);
                if (func_02053788(partnerParams->mString, data_020aed60)) {
                    SetupTextParams(0x1f);
                    CreateTextFromTable(0x1f, gPromptFontFiles);
                    return;
                }
                SetupTextParams(0x1e);
                CreateTextFromTable(0x1e, gPromptFontFiles);
                return;
            }
            SetupTextParams(0x19);
            CreateTextFromTable(0x19, gPromptFontFiles);
            return;
        }
        SetupTextParams(0x19);
        CreateTextFromTable(0x19, gPromptFontFiles);
        return;
    }
    if (gConfirmingMix != FALSE) {
        SetupTextParams(0x24);
        CreateTextFromTable(0x24, gPromptFontFiles);
        return;
    }
    recipe = func_02019758(selected);
    if (cooking->mUnk_16 == 3) {
        if (gFirstMixRecipe != 0) {
            pairParams = SetupTextParams(0x20);
            pairParams->mString = recipe->mUnk_08;
            CreateTextFromTable(0x20, gPromptFontFiles);
            if (func_02053788(pairParams->mString, data_020aed64)) {
                SetupTextParams(0x22);
                CreateTextFromTable(0x22, gPromptFontFiles);
                return;
            }
            SetupTextParams(0x21);
            CreateTextFromTable(0x21, gPromptFontFiles);
            return;
        }
        mixParams = SetupTextParams(0x1a);
        mixParams->mString = recipe->mUnk_08;
        CreateTextFromTable(0x1a, gPromptFontFiles);
        if (func_02053788(mixParams->mString, data_020aed68)) {
            SetupTextParams(0x1c);
            CreateTextFromTable(0x1c, gPromptFontFiles);
            return;
        }
        SetupTextParams(0x1b);
        CreateTextFromTable(0x1b, gPromptFontFiles);
        return;
    }
    singleParams = SetupTextParams(0x1a);
    singleParams->mString = recipe->mUnk_08;
    CreateTextFromTable(0x1a, gPromptFontFiles);
    if (func_02053788(singleParams->mString, data_020aed6c)) {
        SetupTextParams(0x1c);
        CreateTextFromTable(0x1c, gPromptFontFiles);
        return;
    }
    SetupTextParams(0x1b);
    CreateTextFromTable(0x1b, gPromptFontFiles);
}
