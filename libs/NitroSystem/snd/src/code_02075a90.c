#include "code_02075a90.h"
#include "thread_scheduler.h"
#include "thread_mutex.h"
#include "code_020730bc.h"
#include "code_02073b70.h"
#include "code_02075720.h"
#include "code_02075e58.h"
#include "system/sound_playback.h"
#include "system/game_init_scene_change_and_save_data.h"
#include "system/changed_save_write_and_language.h"
#include "system/task_list_save_and_start_up.h"
#include "sound_fader.h"
#include "code_02075ee4.h"
#include "shared_interrupt_callback.h"
#include "code_02073e2c.h"

struct StreamThread *sPrepareThread;
NNSFndList sFreeCommandList;
struct StreamThread sStrmThread;
NNSSndStrmPlayer sStrmPlayer[4];

u32 OS_DisableInterrupts(void);
u32 OS_RestoreInterrupts(u32 state);
void NNS_FndAppendListObject(NNSFndList *list, void *object);

void NNSi_SndArcStrmMain(void) {
    s32 playerIndex;
    s32 volume;
    u32 faderLevel;
    NNSSndStrmPlayer *strmSlot = sStrmPlayer;

    for (playerIndex = 0; playerIndex < 4; playerIndex++, strmSlot++) {
        if (strmSlot->mActiveFlag == 0) {
            continue;
        }
        if (strmSlot->mFinishCounter == 0) {
            ForceStopStream(strmSlot);
            continue;
        }
        if (strmSlot->mStartFlag != 0 && strmSlot->mPrepareFlag != 0) {
            NNS_SndStrmStart(&strmSlot->mStream);
            strmSlot->mPlayFlag = TRUE;
            strmSlot->mStartFlag = FALSE;
        }
        if (strmSlot->mPlayFlag == 0) {
            continue;
        }
        NNSi_SndFaderUpdate(&strmSlot->mFader);
        volume = gVolumeDecibelTable[strmSlot->mInitVolume];
        faderLevel = gVolumeDecibelTable[NNSi_SndFaderGet(&strmSlot->mFader) >> 8];
        volume = faderLevel + volume;
        if (volume != strmSlot->mVolume) {
            NNS_SndStrmSetVolume(&strmSlot->mStream, volume);
            strmSlot->mVolume = volume;
        }
        if (strmSlot->mFadeOutFlag != 0 && NNSi_SndFaderIsFinished(&strmSlot->mFader) != 0) {
            ForceStopStream(strmSlot);
        }
    }
}

void FreePlayer(NNSSndStrmPlayer *player) {
    NNSSndStrmPlayer **handle;

    handle = player->mHandle;
    if (handle) {
        *handle = NULL;
        player->mHandle = NULL;
    }
    player->mActiveFlag = FALSE;
    player->mStartFlag = FALSE;
    player->mPlayFlag = FALSE;
}

void ForceStopStream(NNSSndStrmPlayer *player) {
    struct StreamThread *lockThread;
    struct StreamThread *unlockThread;

    OS_LockMutex(&sStrmThread.mMutex);
    lockThread = sPrepareThread;
    if (lockThread != NULL) {
        OS_LockMutex(&lockThread->mMutex);
    }
    if (player->mPlayFlag != 0) {
        NNS_SndStrmStop(&player->mStream);
    }
    if (player->mActiveFlag != 0) {
        player->mStopCallback(player);
    }
    ReleaseStreamPlayer(player);
    OS_UnlockMutex(&sStrmThread.mMutex);
    unlockThread = sPrepareThread;
    if (unlockThread == NULL) {
        return;
    }
    OS_UnlockMutex(&unlockThread->mMutex);
}

void ReleaseStreamPlayer(NNSSndStrmPlayer *player) {
    struct StreamThread *prepareThread;

    if (player->mActiveFlag == 0) {
        return;
    }
    FreeChannel(player);
    player->mCloseCallback(player);
    RemoveCommandByPlayer(&sStrmThread.mCommandList, player);
    prepareThread = sPrepareThread;
    if (prepareThread != NULL) {
        RemoveCommandByPlayer(&prepareThread->mCommandList, player);
    }
    FreePlayer(player);
}

void FreeChannel(NNSSndStrmPlayer *player) {
    s32 count;

    count = player->mAllocChannelCount;
    if (count == 0) {
        return;
    }
    player->mAllocChannelCount = count - 1;
    if (player->mAllocChannelCount != 0) {
        return;
    }
    NNS_SndStrmFreeChannel(&player->mStream);
}

void RemoveCommandByPlayer(NNSFndList *commandList, NNSSndStrmPlayer *player) {
    u32 enabled;
    LoadCommand *request;
    LoadCommand *next;

    enabled = OS_DisableInterrupts();
    request = NNS_FndGetNextListObject(commandList, 0);
    if (request != 0) {
        do {
            next = NNS_FndGetNextListObject(commandList, request);
            if (request->mPlayer == player) {
                NNS_FndRemoveListObject(commandList, request);
                FreeCommandBuffer(request);
            }
            request = next;
        } while (request != 0);
    }
    OS_RestoreInterrupts(enabled);
}

void FreeCommandBuffer(LoadCommand *command) {
    u32 enabled;

    enabled = OS_DisableInterrupts();
    NNS_FndAppendListObject(&sFreeCommandList, command);
    OS_RestoreInterrupts(enabled);
}
