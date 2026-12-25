#include "main/code_02028818.h"
#include "main/code_020187d8.h"
#include "main/code_020194b8.h"
#include "main/code_0201f1a4.h"
#include "main/code_02027b44.h"
#include "main/code_02027fac.h"
#include "main/code_0202d308.h"
#include "main/code_0202ec14.h"
#include "main/code_0202f8e4.h"
#include "main/code_02053080.h"
#include "main/code_0201a04c.h"

struct PictureFiles gInfoMenuPromptFontFiles;

void PrintInfoMenuPrompt(void) {
    struct CookingState *cooking = GetCooking();
    s32 stepIndex;
    struct SingleStep *singleStep;
    struct TextParams *params;
    struct Unk02028818X *records = &((struct Unk02028818Y *) GetSaveData())->mUnk_ae;
    char *digits[11] = {"0", "1", "2", "3", "4", "5", "6", "7", "8", "9", " "};

    DeleteTextsOfKind(PICTURE_KIND_SUB);
    if (gInfoMenuMode == 0) {
        if (gInfoMenuPick != INFO_MENU_PICK_NONE) {
            SetupTextParams(0x2f);
            CreateTextFromTable(0x2f, &gInfoMenuPromptFontFiles);
            stepIndex = GetInfoMenuSingleStepIndex(cooking->mStepId);
            singleStep = GetSingleStep(stepIndex);
            SetupTextParams(singleStep->mRecordKind + 0x30);
            CreateTextFromTable(singleStep->mRecordKind + 0x30, &gInfoMenuPromptFontFiles);
            params = SetupTextParams(0x32);
            StrncpyWrapper(params->mString + 1, digits[10], 1);
            if (singleStep->mRecordKind != 0) {
                params->mX = 0x2c;
            } else {
                params->mX = 0x58;
            }
            if (records->mUnk_02[stepIndex].mUnk_00 > 9) {
                StrncpyWrapper(params->mString + 1, digits[records->mUnk_02[stepIndex].mUnk_00 / 10], 1);
            }
            StrncpyWrapper(params->mString + 2, digits[records->mUnk_02[stepIndex].mUnk_00 % 10], 1);
            CreateTextFromTable(0x32, &gInfoMenuPromptFontFiles);
        } else {
            SetupTextParams(0x2c);
            CreateTextFromTable(0x2c, &gInfoMenuPromptFontFiles);
        }
    } else {
        switch (gInfoMenuPick) {
            case INFO_MENU_PICK_NONE:
                SetupTextParams(0x27);
                CreateTextFromTable(0x27, &gInfoMenuPromptFontFiles);
                break;
            case INFO_MENU_PICK_SEND_DEMO:
                if (GetDownloadState() != 3) {
                    SetupTextParams(0x28);
                    CreateTextFromTable(0x28, &gInfoMenuPromptFontFiles);
                } else {
                    SetupTextParams(0x2b);
                    CreateTextFromTable(0x2b, &gInfoMenuPromptFontFiles);
                }
                break;
            case INFO_MENU_PICK_INITIALIZE:
                SetupTextParams(0x29);
                CreateTextFromTable(0x29, &gInfoMenuPromptFontFiles);
                break;
        }
    }
}
