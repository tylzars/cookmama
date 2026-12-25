#include "code_020730bc.h"
#include "power_management_commands.h"
#include "sound_command_requests.h"

void NNS_FndInsertListObject(NNSFndList *list, void *target, void *object);
void *NNS_FndGetNextListObject(NNSFndList *list, void *object);
extern NNSFndList sPrioList;
void SND_StopSeq(int playerNo);
void SND_SetPlayerVolume(int playerNo, int volume);
extern NNSFndList sFreeSeqPlayerList;
void NNS_FndRemoveListObject(NNSFndList *list, void *object);
void NNS_FndAppendListObject(NNSFndList *list, void *object);
extern NNSSndPlayer sPlayer[32];
void NNS_SndHeapDestroy(NNSSndHeap *heap);
extern u32 sChannelLock;
void SND_UnlockChannel(u32 chBitMask, u32 flags);
extern u32 sCaptureLock;
extern u32 sAlarmLock;
extern PMSleepCallbackInfo sPreSleepCallback;
void EndSleep(void);
void InitCaptureState(void);
extern u32 sDriverInfoFirstFlag;
void SND_Init(void);
extern PMSleepCallbackInfo sPostSleepCallback;
void NNSi_SndPlayerInit(void);
void PM_PrependPreSleepCallback(PMSleepCallbackInfo *a0);
void PM_AppendPostSleepCallback(PMSleepCallbackInfo *a0);
void BeginSleep(void *arg);
extern s8 sCurDriverInfo;
extern u32 sNnsSndInitialized;
const SNDCommand *SND_RecvCommandReply(u32 flags);
BOOL SND_FlushCommand(u32 flags);
void NNSi_SndPlayerMain(void);
void NNSi_SndCaptureMain(void);
void NNSi_SndArcStrmMain(void);

// Inserts seq into the sequence player list of player, ordered by priority.
void InsertPlayerList(NNSSndPlayer *player, NNSSndSeqPlayer *seq) {
    NNSSndSeqPlayer *next;

    for (next = NNS_FndGetNextListObject(&player->mPlayerList, NULL); next != NULL;
         next = NNS_FndGetNextListObject(&player->mPlayerList, next)) {
        if (seq->mPrio < next->mPrio) {
            break;
        }
    }
    NNS_FndInsertListObject(&player->mPlayerList, next, seq);
    seq->mPlayer = player;
}

// Inserts seq into the list of all busy sequence players, ordered by priority.
void InsertPrioList(NNSSndSeqPlayer *seq) {
    NNSSndSeqPlayer *next;

    for (next = NNS_FndGetNextListObject(&sPrioList, NULL); next != NULL;
         next = NNS_FndGetNextListObject(&sPrioList, next)) {
        if (seq->mPrio < next->mPrio) {
            break;
        }
    }
    NNS_FndInsertListObject(&sPrioList, next, seq);
}

// Stops the sequence of seq at once and shuts the player down.
void ForceStopSeq(NNSSndSeqPlayer *seq) {
    if (seq->mStatus == SEQ_PLAYER_FADING_OUT) {
        SND_SetPlayerVolume(seq->mPlayerNo, -723);
    }
    SND_StopSeq(seq->mPlayerNo);
    ShutdownPlayer(seq);
}

// Takes the first free sequence player, or stops the lowest priority busy one when priority is not lower than its
// priority, and puts it into the busy list with priority priority. Returns 0 when none could be taken.
NNSSndSeqPlayer *AllocSeqPlayer(int priority) {
    NNSSndSeqPlayer *seq = NNS_FndGetNextListObject(&sFreeSeqPlayerList, NULL);

    if (seq == NULL) {
        seq = NNS_FndGetNextListObject(&sPrioList, NULL);
        if (priority < seq->mPrio) {
            return NULL;
        }
        ForceStopSeq(seq);
    }
    NNS_FndRemoveListObject(&sFreeSeqPlayerList, seq);
    seq->mPrio = priority;
    InsertPrioList(seq);
    return seq;
}

// Detaches seq from its handle, player and player heap, and moves it from the busy list to the free list.
void ShutdownPlayer(NNSSndSeqPlayer *seq) {
    NNSSndPlayer *playerSlot;

    if (seq->mHandle != NULL) {
        *seq->mHandle = NULL;
        seq->mHandle = NULL;
    }
    playerSlot = seq->mPlayer;
    NNS_FndRemoveListObject(&playerSlot->mPlayerList, seq);
    seq->mPlayer = NULL;
    if (seq->mHeap != NULL) {
        NNS_FndAppendListObject(&playerSlot->mHeapList, seq->mHeap);
        seq->mHeap->mPlayer = NULL;
        seq->mHeap = NULL;
    }
    NNS_FndRemoveListObject(&sPrioList, seq);
    NNS_FndAppendListObject(&sFreeSeqPlayerList, seq);
    seq->mStatus = SEQ_PLAYER_FREE;
}

// Frees the heap of a player heap, and unlinks the player heap from the sequence player or from the heap list.
void PlayerHeapDisposeCallback(void *mem, u32 size, void *data1, u32 data2) {
    NNSSndPlayerHeap *heap = mem;

    if (heap->mHandle == NULL) {
        return;
    }
    NNS_SndHeapDestroy(heap->mHandle);
    if (heap->mPlayer != NULL) {
        heap->mPlayer->mHeap = NULL;
        return;
    }
    NNS_FndRemoveListObject(&sPlayer[heap->mPlayerNo].mHeapList, heap);
}

// Moves seq to the place of priority in its player list and in the busy list.
void SetPlayerPriority(NNSSndSeqPlayer *seq, int priority) {
    NNSSndPlayer *playerSlot = seq->mPlayer;

    if (playerSlot != NULL) {
        NNS_FndRemoveListObject(&playerSlot->mPlayerList, seq);
        seq->mPlayer = NULL;
    }
    NNS_FndRemoveListObject(&sPrioList, seq);
    seq->mPrio = priority;
    if (playerSlot != NULL) {
        InsertPlayerList(playerSlot, seq);
    }
    InsertPrioList(seq);
}

// Unlocks the channels in channels.
void NNS_SndUnlockChannel(u32 channels) {
    if (channels == 0) {
        return;
    }
    SND_UnlockChannel(channels, 0);
    sChannelLock &= ~channels;
}

void NNS_SndUnlockCapture(u32 captures) {
    sCaptureLock &= ~captures;
}

void NNS_SndFreeAlarm(s32 alarm) {
    sAlarmLock &= ~(1 << alarm);
}

void NNSi_SndInitResourceMgr(void) {
    sChannelLock = 0;
    sCaptureLock = 0;
    sAlarmLock = 0;
}

// Sets up the sound driver, the sleep callbacks and the resource, capture and player state once.
void NNS_SndInit(void) {
    if (sNnsSndInitialized != 0) {
        return;
    }
    sNnsSndInitialized = 1;
    SND_Init();
    sPreSleepCallback.mCallback = BeginSleep;
    sPreSleepCallback.mArg = 0;
    sPostSleepCallback.mCallback = (PMSleepCallback) EndSleep;
    sPostSleepCallback.mArg = 0;
    PM_PrependPreSleepCallback(&sPreSleepCallback);
    PM_AppendPostSleepCallback(&sPostSleepCallback);
    NNSi_SndInitResourceMgr();
    InitCaptureState();
    NNSi_SndPlayerInit();
    sCurDriverInfo = -1;
    sDriverInfoFirstFlag = 1;
}

// Handles the driver replies, then runs the player and capture updates and sends the queued commands.
void NNS_SndMain(void) {
    while (SND_RecvCommandReply(0) != 0) {
    }
    NNSi_SndPlayerMain();
    NNSi_SndCaptureMain();
    NNSi_SndArcStrmMain();
    SND_FlushCommand(0);
}
