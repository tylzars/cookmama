#include "main/code_020187d8.h"
#include "code_02006440.h"
#include "code_020084c8.h"
#include "code_020100d4.h"
#include "code_02012770.h"
#include "code_0201297c.h"
#include "main/code_02000b44.h"
#include "main/code_020166bc.h"
#include "main/code_020166d8.h"
#include "main/code_02017df0.h"
#include "main/code_02018088.h"
#include "main/code_020194b8.h"
#include "main/code_0202bb04.h"
#include "main/code_0202c648.h"
#include "main/code_0202dfd8.h"
#include "main/code_0202ec14.h"
#include "main/code_02053080.h"
#include "main/code_0206e6a4.h"
#include "multiboot_parent_callback_and_block_info.h"
#include "registers.h"

s32 gMixSkippedGameKinds[3] = {0xb, 0x38, -1};
struct MultiBootChildRecord gMultiBootChildren[4];
s32 gErrorMessageIndex;
s32 gNewRecipeId;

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
    if (steps[0].mRecordKind != -1) {
        do {
            i++;
            count++;
        } while (steps[i].mRecordKind != -1);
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
    if (mode == 1) {
        if (save->mRecipes[cooking->mRecipeId].mBestScore < score) {
            save->mRecipes[cooking->mRecipeId].mBestScore = score;
        }
    } else if (mode == 3) {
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
    if (cooking->mCookMode != 1) {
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
    if (cooking->mCookMode != 1) {
        return;
    }
    for (i = 0; i < cooking->mStepCount; i++) {
        info = GetStepInfo(cooking->mSteps[i].mStepId);
        for (j = 0; singleSteps[j].mRecordKind != -1; j++) {
            if (info->mGameKind == GetStepInfo(singleSteps[j].mStepId)->mGameKind) {
                if (save->mSingleSteps[j].mUnlockOrder == 0) {
                    save->mSingleSteps[j].mUnlockOrder = GetUnlockedSingleStepCount() + 1;
                }
                break;
            }
        }
    }
}

// FALSE for a step a mixed dish skips. Without a step id, only the last step (position a0) is checked.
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
    for (i = 0; singleSteps[i].mRecordKind != -1; i++) {
        save->mSingleSteps[i].mRecord = 0;
    }
}

s32 GetNewRecipeId(void) {
    return gNewRecipeId;
}

void SetNewRecipeId(s32 a0) {
    gNewRecipeId = a0;
}

s32 InitErrorScreenDisplay(void) {
    ResetDisplayAndVramPools();
    InitDisplayAndVramPools();
    *(volatile s32 *) 0x4000000 = (*(volatile s32 *) 0x4000000 & ~0x1f00) | 0x800;
    reg_GX_POWCNT = reg_GX_POWCNT & ~0x8000;
    ((vu16 *) HW_BG_PLTT)[0] = 0xffff;
    ((vu16 *) HW_DB_BG_PLTT)[0] = 0xffff;
    return 0x5000400;
}

void LoadErrorMessageBg(void) {
    struct BackgroundFileNames backgrounds[2] = {
        {{3, "data/is/err/bg/errormes_D_bg00*.NCGR", "data/is/err/bg/errormes_D_bg00.NCLR",
          "data/is/err/bg/errormes_D_bg00.NSCR"},
         0,
         0,
         1},
        {{3, "data/is/err/bg/errormes_D_bg01*.NCGR", "data/is/err/bg/errormes_D_bg01.NCLR",
          "data/is/err/bg/errormes_D_bg01.NSCR"},
         0,
         0,
         1},
    };

    LoadBackground(&backgrounds[gErrorMessageIndex], NULL);
}

void NopErrorScreenLoad(void) {}

void LoadErrorScreen(void) {
    LoadErrorMessageBg();
    NopErrorScreenLoad();
}

void NopErrorScreenExit(void) {}

void SetupSaveReadErrorScreen(void) {
    struct Unk02008cf8B *task;

    task = GetCurrentTask();
    gErrorMessageIndex = 0;
    InitErrorScreenDisplay();
    LoadErrorScreen();
    AddTask(AdvanceFadeIn, 0xff01);
    AddCommonTasks(0);
    task->mUnk_00 = NopErrorScreenUpdate;
    task->mUnk_14 = NopErrorScreenExit;
    SetDisplaysOn(1);
}

void SetupSaveWriteErrorScreen(void) {
    struct Unk02008cf8B *task;

    task = GetCurrentTask();
    gErrorMessageIndex = 1;
    InitErrorScreenDisplay();
    LoadErrorScreen();
    AddTask(AdvanceFadeIn, 0xff01);
    AddCommonTasks(0);
    task->mUnk_00 = NopErrorScreenUpdate;
    task->mUnk_14 = NopErrorScreenExit;
    SetDisplaysOn(1);
}

void NopErrorScreenUpdate(void) {
    GetCurrentTask();
}

void AcceptMultiBootChildRequest(s32 aid) {
    u16 keepMask;

    if (MB_CommResponseRequest(aid, MULTIBOOT_RESPONSE_ACCEPT) != 0) {
        return;
    }
    keepMask = ~(1 << aid);
    SaveAndDisableInterrupts();
    gMultiBootHeader.mMask &= keepMask;
    gMultiBootHeader.mRequestedMask &= keepMask;
    gMultiBootHeader.mDownloadPendingMask &= keepMask;
    gMultiBootHeader.mDownloadStartedMask &= keepMask;
    gMultiBootHeader.mSendCompleteMask &= keepMask;
    gMultiBootHeader.mBootedMask &= keepMask;
    RestoreSavedInterrupts();
    MB_DisconnectChild(aid);
}

s32 GetMultiBootChildState(s32 aid) {
    u16 aidBit;
    struct MultiBootHeaderCopy header;

    SaveAndDisableInterrupts();
    aidBit = 1 << aid;
    if ((gMultiBootHeader.mMask & aidBit) == 0) {
        RestoreSavedInterrupts();
        return 0;
    }
    MI_CpuCopy8(&gMultiBootHeader, &header, 0xe);
    RestoreSavedInterrupts();
    if ((header.mUnk_04 & aidBit) != 0) {
        return 2;
    }
    if ((header.mUnk_06 & aidBit) != 0) {
        return 3;
    }
    if ((header.mUnk_08 & aidBit) != 0) {
        return 4;
    }
    if ((header.mUnk_0a & aidBit) != 0) {
        return 5;
    }
    return (header.mUnk_0c & aidBit) != 0 ? 6 : 1;
}

void MultiBootParentStateCallback(s32 aid, s32 code, struct MultiBootChildEvent *event) {
    u16 keepMask;
    u8 *childUser;
    u16 errorKeepMask;

    switch (code) {
        case 2:
            if (GetWirelessState() != 9) {
                return;
            }
            gMultiBootHeader.mMask = gMultiBootHeader.mMask | (1 << aid);
            gMultiBootChildren[aid - 1].mMacAddress[0] = event->mUnk_0a;
            gMultiBootChildren[aid - 1].mMacAddress[1] = event->mUnk_0b;
            gMultiBootChildren[aid - 1].mMacAddress[2] = event->mUnk_0c;
            gMultiBootChildren[aid - 1].mMacAddress[3] = event->mUnk_0d;
            gMultiBootChildren[aid - 1].mMacAddress[4] = event->mUnk_0e;
            gMultiBootChildren[aid - 1].mMacAddress[5] = event->mUnk_0f;
            gMultiBootChildren[aid - 1].mAid = aid;
            return;
        case 3:
            if (GetMultiBootChildState(aid) == 6) {
                return;
            }
            keepMask = ~(1 << aid);
            SaveAndDisableInterrupts();
            gMultiBootHeader.mMask &= keepMask;
            gMultiBootHeader.mRequestedMask &= keepMask;
            gMultiBootHeader.mDownloadPendingMask &= keepMask;
            gMultiBootHeader.mDownloadStartedMask &= keepMask;
            gMultiBootHeader.mSendCompleteMask &= keepMask;
            gMultiBootHeader.mBootedMask &= keepMask;
            RestoreSavedInterrupts();
            return;
        case 0xa:
            if (GetWirelessState() != 9 && GetWirelessState() != 0xa) {
                RefuseMultiBootChild(aid);
                return;
            }
            gMultiBootHeader.mMask = gMultiBootHeader.mMask & ~(1 << aid);
            gMultiBootHeader.mRequestedMask = gMultiBootHeader.mRequestedMask | (1 << aid);
            AcceptMultiBootChildRequest(aid);
            childUser = MB_CommGetChildUser(aid);
            if (childUser == NULL) {
                return;
            }
            MI_CpuCopy8(childUser, &gMultiBootChildren[aid - 1], 0x16);
            return;
        case 0xe:
            gMultiBootHeader.mRequestedMask = gMultiBootHeader.mRequestedMask & ~(1 << aid);
            gMultiBootHeader.mDownloadPendingMask = gMultiBootHeader.mDownloadPendingMask | (1 << aid);
            if (gMultiBootAutoDownload != FALSE) {
                StartMultiBootChildDownload(aid);
                return;
            }
            if (GetWirelessState() != 0xa) {
                return;
            }
            StartMultiBootChildDownload(aid);
            return;
        case 6:
            gMultiBootHeader.mDownloadPendingMask = gMultiBootHeader.mDownloadPendingMask & ~(1 << aid);
            gMultiBootHeader.mDownloadStartedMask = gMultiBootHeader.mDownloadStartedMask | (1 << aid);
            return;
        case 7:
            gMultiBootHeader.mDownloadStartedMask = gMultiBootHeader.mDownloadStartedMask & ~(1 << aid);
            gMultiBootHeader.mSendCompleteMask = gMultiBootHeader.mSendCompleteMask | (1 << aid);
            SetWirelessState(9);
            return;
        case 9:
            gMultiBootHeader.mSendCompleteMask = gMultiBootHeader.mSendCompleteMask & ~(1 << aid);
            gMultiBootHeader.mBootedMask = gMultiBootHeader.mBootedMask | (1 << aid);
            if (gMultiBootHeader.mSendCompleteMask != 0) {
                return;
            }
            if (GetWirelessState() != 0xb) {
                return;
            }
            MB_EndToIdle();
            return;
        case 0xc:
            FreeMultiBootFileBuffer();
            if (GetWirelessState() == 0xb) {
                SetWirelessState(0xc);
                return;
            }
            SetWirelessState(0);
            return;
        case 0xd:
            switch (event->mUnk_00) {
                case 8:
                    if (GetWirelessState() == 0xa) {
                        SetWirelessState(9);
                    }
                    errorKeepMask = ~(1 << aid);
                    SaveAndDisableInterrupts();
                    gMultiBootHeader.mMask &= errorKeepMask;
                    gMultiBootHeader.mRequestedMask &= errorKeepMask;
                    gMultiBootHeader.mDownloadPendingMask &= errorKeepMask;
                    gMultiBootHeader.mDownloadStartedMask &= errorKeepMask;
                    gMultiBootHeader.mSendCompleteMask &= errorKeepMask;
                    gMultiBootHeader.mBootedMask &= errorKeepMask;
                    RestoreSavedInterrupts();
                    break;
                case 1:
                case 2:
                case 9:
                    SetWirelessState(4);
                    break;
            }
            return;
        case 1:
        case 4:
        case 5:
        case 8:
        case 0xb:
            break;
        default:
            OS_Terminate();
            break;
    }
}
