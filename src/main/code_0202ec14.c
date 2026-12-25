#include "main/code_0202ec14.h"
#include "arena_cache_init_2.h"
#include "code_02000f28.h"
#include "code_02000f2c.h"
#include "code_020010ac.h"
#include "code_02003834.h"
#include "code_0200386c.h"
#include "code_02005fd0.h"
#include "code_02006110.h"
#include "code_02005fec.h"
#include "code_02006440.h"
#include "code_02008ea4.h"
#include "code_02009990.h"
#include "code_0200c6f4.h"
#include "code_0200c754.h"
#include "code_0200ca98.h"
#include "code_020730bc.h"
#include "code_020739e0.h"
#include "code_02073a78.h"
#include "code_02073a90.h"
#include "code_02073b60.h"
#include "code_02073b70.h"
#include "code_020740f4.h"
#include "code_0207468c.h"
#include "code_020747c8.h"
#include "code_02074808.h"
#include "code_02074a7c.h"
#include "code_020751ac.h"
#include "code_020756fc.h"
#include "code_02075720.h"
#include "main/code_02000b44.h"
#include "main/code_0201803c.h"
#include "main/code_02018efc.h"
#include "main/code_02018d50.h"
#include "main/code_0201c9a8.h"
#include "main/code_0201e130.h"
#include "main/code_020222d8.h"
#include "main/code_0202ae20.h"
#include "main/code_0202bb04.h"
#include "main/code_0202c648.h"
#include "main/code_0202d308.h"
#include "main/code_0202dfd8.h"
#include "main/code_02053788.h"
#include "main/code_0206da04.h"
#include "main/code_0206e510.h"
#include "main/code_0206e37c.h"
#include "main/code_0206df94.h"
#include "main/code_0206e6a4.h"
#include "main/code_0206ed6c.h"
#include "main/code_0206e94c.h"
#include "main/code_0206eaec.h"
#include "registers.h"
#include "sound_heap_allocation_and_levels.h"
#include "sound_player_control.h"

#define MUSIC_NONE 0x3e7
#define SAVE_DATA_MAGIC 0x218
u8 gSavedSaveData[272];
struct SaveData gSaveData;

u16 gCurrentMusic = MUSIC_NONE;
u8 *gSoundArchivePath = (u8 *) "/Data/sound/sound_data.sdat";
struct SoundEffectEntry gSoundEffectTable[126] = {
    {0, 0, 0, 0, 0},     {9, 0, 2, 0, 60},    {9, 0, 2, 1, 60},    {9, 0, 2, 2, 60},    {9, 0, 2, 3, 60},
    {9, 0, 2, 4, 60},    {9, 0, 2, 5, 60},    {9, 0, 2, 6, 60},    {9, 0, 2, 7, 60},    {9, 0, 2, 8, 60},
    {9, 0, 2, 9, 60},    {9, 0, 2, 10, 60},   {9, 0, 2, 11, 60},   {9, 0, 2, 12, 60},   {9, 0, 2, 13, 60},
    {9, 0, 2, 14, 60},   {9, 0, 2, 15, 60},   {9, 0, 2, 16, 60},   {9, 0, 2, 17, 60},   {9, 0, 2, 18, 60},
    {9, 0, 2, 19, 60},   {9, 0, 2, 20, 60},   {9, 0, 2, 21, 60},   {9, 0, 2, 22, 60},   {9, 0, 2, 23, 60},
    {10, 1, 3, 0, 60},   {11, 2, 4, 0, 60},   {12, 3, 5, 0, 60},   {13, 4, 6, 0, 60},   {14, 5, 7, 0, 60},
    {15, 6, 8, 0, 60},   {16, 7, 9, 0, 60},   {17, 8, 10, 0, 60},  {18, 9, 11, 0, 60},  {19, 10, 12, 0, 60},
    {20, 11, 13, 0, 60}, {21, 12, 14, 0, 60}, {22, 13, 15, 0, 60}, {23, 14, 16, 0, 90}, {24, 15, 17, 0, 90},
    {25, 16, 18, 0, 90}, {26, 17, 19, 0, 60}, {27, 18, 20, 0, 60}, {28, 19, 21, 0, 60}, {29, 20, 22, 0, 60},
    {30, 21, 23, 0, 60}, {31, 22, 24, 0, 60}, {32, 23, 25, 0, 60}, {33, 24, 26, 0, 60}, {34, 25, 27, 0, 60},
    {35, 26, 28, 0, 60}, {36, 27, 29, 0, 60}, {37, 28, 30, 0, 60}, {38, 29, 31, 0, 60}, {39, 30, 32, 0, 60},
    {40, 31, 33, 0, 60}, {41, 32, 34, 0, 60}, {42, 33, 35, 0, 60}, {43, 34, 36, 0, 60}, {44, 35, 37, 0, 60},
    {46, 36, 38, 0, 60}, {47, 37, 39, 0, 60}, {47, 37, 37, 1, 60}, {48, 38, 40, 0, 60}, {49, 39, 41, 0, 60},
    {50, 40, 42, 0, 60}, {45, 41, 43, 0, 60}, {51, 42, 44, 0, 60}, {51, 42, 44, 1, 60}, {51, 42, 44, 2, 60},
    {60, 51, 53, 0, 60}, {60, 51, 53, 1, 60}, {52, 43, 45, 0, 60}, {53, 44, 46, 0, 60}, {54, 45, 47, 0, 60},
    {55, 46, 48, 0, 60}, {56, 47, 49, 0, 60}, {56, 47, 49, 1, 60}, {56, 47, 49, 2, 60}, {57, 48, 50, 0, 60},
    {58, 49, 51, 0, 60}, {59, 50, 52, 0, 60}, {59, 50, 52, 1, 60}, {59, 50, 52, 2, 60}, {61, 52, 54, 0, 60},
    {62, 53, 55, 0, 60}, {63, 54, 56, 0, 60}, {64, 55, 57, 0, 60}, {65, 56, 58, 0, 60}, {66, 57, 59, 0, 60},
    {67, 58, 60, 0, 60}, {68, 59, 61, 0, 60}, {68, 59, 61, 1, 60}, {69, 60, 62, 0, 60}, {69, 60, 62, 1, 60},
    {69, 60, 62, 2, 60}, {70, 61, 63, 0, 60}, {71, 62, 64, 0, 60}, {72, 63, 65, 0, 60}, {73, 64, 66, 0, 60},
    {74, 65, 67, 0, 60}, {75, 66, 68, 0, 60}, {76, 67, 69, 0, 60}, {77, 68, 70, 0, 60}, {78, 69, 71, 0, 60},
    {80, 72, 74, 0, 60}, {82, 73, 75, 0, 60}, {82, 73, 75, 1, 60}, {82, 73, 75, 2, 60}, {83, 74, 76, 0, 60},
    {79, 70, 72, 0, 60}, {79, 70, 72, 1, 60}, {81, 71, 73, 0, 60}, {84, 75, 77, 0, 60}, {84, 75, 77, 1, 60},
    {85, 76, 78, 0, 60}, {85, 76, 78, 1, 60}, {86, 77, 79, 0, 60}, {87, 78, 80, 0, 60}, {88, 79, 81, 0, 60},
    {89, 80, 82, 0, 60}, {90, 81, 83, 0, 60}, {91, 82, 84, 0, 60}, {91, 82, 84, 1, 60}, {92, 83, 85, 0, 60},
    {93, 84, 86, 0, 60},
};
struct TaskSlot *gFreeTaskTop = (struct TaskSlot *) gFreeTaskStack;
struct NNSSndSeqPlayer *gSoundEffectHandle;
struct NNSSndHeap *gSoundHeap;
struct NNSSndSeqPlayer *gMusicHandle;
struct MemoryBlock *gSoundHeapBuffer;
s32 gFrameSoundEffects[20];
NNSSndArc gSoundArchive;
u16 gCardLockId;
struct Task *gCurrentTask;
struct Task *gFreeTaskStack[256];
struct Task gTaskPool[256];
u8 gLanguagePlusOne;

void InitGame(void) {
    gLanguagePlusOne = 1;
    InitTaskList();
    InitSound();
    InitPictures();
    InitShapePointers();
}

void FadeOutToNextScene(void) {
    struct SceneTask *work;
    struct Task *task;

    work = GetCurrentTask();
    if (IsFadingIn() != 0) {
        return;
    }
    if (work->mSkipFadeOut == FALSE && AdvanceFadeOut() != 0x10) {
        return;
    }
    SetBrightness(0x10);
    RequestRemoveAllTasks();
    if (work->mNextSceneFunc == NULL) {
        return;
    }
    task = AddTask(StartNextScene, 0xff02);
    task->mUnk_20 = work->mNextSceneFunc;
    if (WriteChangedSaveData() != 0) {
        task->mUnk_20 = SetupSaveWriteErrorScreen;
    }
}

void StartNextScene(void) {
    struct NextSceneTask *work;
    s32 frames;

    work = GetCurrentTask();
    frames = work->mWaitFrames;
    work->mWaitFrames = frames + 1;
    if (frames == 0) {
        return;
    }
    AddTask(work->mNextSceneFunc, 0xff02);
    work->mRemoveRequested = TRUE;
}

u16 *GetSaveDataBuffer(void) {
    return &gSaveData.mCrc;
}

struct SaveData *GetSaveData(void) {
    return &gSaveData;
}

void SetSaveDataMagic(void) {
    GetSaveData()->mMagic = SAVE_DATA_MAGIC;
}

BOOL IsSaveDataValid(void) {
    struct SaveData *save;
    s32 crc;

    save = GetSaveData();
    crc = GetCRC16(0, save->mUnk_02, GetSaveDataSize() - 2);
    if (GetSaveData()->mMagic == SAVE_DATA_MAGIC) {
        return crc == GetSaveData()->mCrc;
    }
    return FALSE;
}

s32 GetSaveDataSize(void) {
    return SAVE_DATA_SIZE;
}

void CopySaveData(struct SaveData *source, u8 *dest) {
    MemcpyWrapper(dest, source, SAVE_DATA_SIZE);
}

BOOL WriteChangedSaveData(void) {
    s32 error;

    error = 0;
    if (MemcmpWrapper(&gSaveData.mCrc, gSavedSaveData, SAVE_DATA_SIZE) != 0) {
        gSaveData.mCrc = GetCRC16(error, ((struct SaveData *) &gSaveData)->mUnk_02, 0x106);
        error = WriteSaveData();
        CopySaveData(&gSaveData, gSavedSaveData);
    }
    return error;
}

s32 GetLanguage(void) {
    return (gLanguagePlusOne - 1) & 0xff;
}

struct Task **InitTaskList(void) {
    u32 i;
    struct TaskSlot *stackTop;

    for (i = 0; i < 0x100; i++) {
        gFreeTaskStack[i] = &gTaskPool[i];
    }
    stackTop = gFreeTaskTop + 2;
    gFreeTaskStack[0] = NULL;
    gTaskPool[0].mUpdateCallback = NopTask;
    gTaskPool[0].mPriority = 0;
    gTaskPool[0].mPrev = NULL;
    gTaskPool[0].mNext = &gTaskPool[1];
    gFreeTaskStack[1] = NULL;
    gFreeTaskTop = stackTop;
    gTaskPool[1].mUpdateCallback = NopTask;
    gTaskPool[1].mPriority = 0xffff;
    gTaskPool[1].mPrev = gTaskPool;
    gTaskPool[1].mNext = NULL;
    gCurrentTask = gTaskPool;
    return &gCurrentTask;
}

struct Task *AddTask(void (*callback)(), u32 priority) {
    struct Task *next;

    next = GetTaskListHead();
    if (gFreeTaskTop == (struct TaskSlot *) &gFreeTaskStack[255]) {
        OS_Terminate();
    }
    gFreeTaskTop->mTask->mUpdateCallback = callback;
    gFreeTaskTop->mTask->mPriority = priority;
    gFreeTaskTop->mTask->mArg = 0;
    while (TRUE) {
        if (next->mPriority > priority) {
            gFreeTaskTop->mTask->mNext = next;
            gFreeTaskTop->mTask->mPrev = next->mPrev;
            next->mPrev->mNext = gFreeTaskTop->mTask;
            next->mPrev = gFreeTaskTop->mTask;
            break;
        }
        next = next->mNext;
    }
    gFreeTaskTop->mTask = NULL;
    gFreeTaskTop++;
    return next->mPrev;
}

struct Task *AddTaskWithArg(void (*callback)(), u32 priority, struct TextEntry *arg) {
    struct Task *next;

    next = GetTaskListHead();
    if (gFreeTaskTop == (struct TaskSlot *) &gFreeTaskStack[255]) {
        OS_Terminate();
    }
    gFreeTaskTop->mTask->mUpdateCallback = callback;
    gFreeTaskTop->mTask->mPriority = priority;
    gFreeTaskTop->mTask->mArg = (s32) arg;
    while (TRUE) {
        if (next->mPriority > priority) {
            gFreeTaskTop->mTask->mNext = next;
            gFreeTaskTop->mTask->mPrev = next->mPrev;
            next->mPrev->mNext = gFreeTaskTop->mTask;
            next->mPrev = gFreeTaskTop->mTask;
            break;
        }
        next = next->mNext;
    }
    gFreeTaskTop->mTask = NULL;
    gFreeTaskTop++;
    return next->mPrev;
}

void RunTasks(void) {
    struct Task *task;

    task = GetTaskListHead();
    while (TRUE) {
        task = task->mNext;
        if (task) {
            gCurrentTask = task;
            if (task->mPaused == FALSE) {
                task->mUpdateCallback();
            }
            continue;
        }
        break;
    }
    gCurrentTask = GetTaskListHead();
    RemoveRequestedTasks();
}

void RemoveRequestedTasks(void) {
    struct Task *task;
    struct Task *next;
    void (*exitCallback)();

    task = GetTaskListHead();
    do {
        next = task->mNext;
        if (task->mRemoveRequested == TRUE) {
            task->mPrev->mNext = next;
            task->mNext->mPrev = task->mPrev;
            exitCallback = task->mExitCallback;
            if (exitCallback != NULL) {
                exitCallback(task);
            }
            MI_CpuFill8(task, 0, 0x9c);
            gFreeTaskTop--;
            gFreeTaskTop->mTask = task;
        }
        task = next;
    } while (next->mNext);
}

void RequestRemoveAllTasks(void) {
    struct Task *task;

    task = GetTaskListHead()->mNext;
    while (TRUE) {
        if (task->mNext) {
            task->mRemoveRequested = TRUE;
            task = task->mNext;
            continue;
        }
        break;
    }
}

void *GetCurrentTask(void) {
    return gCurrentTask;
}

struct Task *GetTaskListHead(void) {
    return gTaskPool;
}

void NopTask(void) {}

void SetTasksPaused(s32 paused) {
    struct Task *task;

    task = GetTaskListHead();
    while (TRUE) {
        if (task->mNext == NULL) {
            return;
        }
        if (task->mPriority >= 0x10 && task->mPriority <= 0x3f) {
            task->mPaused = paused;
        }
        task = task->mNext;
    }
}

void AddCommonTasks(s32 withPauseTasks) {
    AddTask(BeginRenderMain, 0x50);
    AddTask(DrawMainPictures, 0x51);
    AddTask(EndRenderMain, 0x52);
    AddTask(BeginRenderSub, 0x5a);
    AddTask(DrawSubPictures, 0x5b);
    AddTask(EndRenderSub, 0x5c);
    AddTask(BeginRender3d, 0x60);
    AddTask(Draw3dCellPictures, 0x61);
    AddTask(EndRender3d, 0x62);
    AddTask(DrawImagePictures, 0x70);
    AddTask(DrawAllShapes, 0x70);
    if (withPauseTasks == 0) {
        return;
    }
    if (GetCooking()->mStepStatus != 1) {
        return;
    }
    AddTask(AdvancePauseWait, 0x40);
    AddTask(AdvanceIntroWait, 0x40);
}

void VBlankIntr(void) {
    (*(struct IrqCheckWordView *) &OSi_IrqThreadQueue).mCheckFlags =
        (*(struct IrqCheckWordView *) &OSi_IrqThreadQueue).mCheckFlags | 1;
}

void InitSaveBackup(s32 unused) {
    gCardLockId = OS_GetLockID();
    CARD_LockBackup(gCardLockId);
    CARD_IdentifyBackup(0x901);
    CARD_UnlockBackup(gCardLockId);
}

BOOL WriteSaveData(void) {
    s32 error;
    s32 size;

    error = 0;
    CARD_LockBackup(gCardLockId);
    size = GetSaveDataSize();
    CARDi_RequestStreamCommand(GetSaveDataBuffer(), NULL, size, 0, 0, 1, 8, 0xa, 2);
    CARD_WaitBackupAsync();
    if (CARD_GetResultCode() != 0) {
        error = 1;
    }
    CARD_UnlockBackup(gCardLockId);
    return error;
}

BOOL ReadSaveData(void) {
    s32 error;
    s32 size;

    error = 0;
    CARD_LockBackup(gCardLockId);
    size = GetSaveDataSize();
    if (CARDi_RequestStreamCommand(NULL, GetSaveDataBuffer(), size, 0, 0, 0, 6, 1, 0) == 0) {
        CARD_GetResultCode();
        error = 1;
    }
    CARD_UnlockBackup(gCardLockId);
    return error;
}

void InitSystem(void) {
    InitOs();
    InitMainHeap();
    InitGraphics();
    InitFileSystem();
    InitTouchPanel();
    StartTouchSampling();
    InitMic();
    InitSaveBackup(SeedRandom((u16) * (volatile s32 *) 0x27ffc3c));
}

s32 InitOs(void) {
    s32 dispCnt;

    OS_Init();
    NopFx();
    GX_Init();
    OS_InitTick();
    CARD_Init();
    GX_DispOff();
    dispCnt = reg_GXS_DB_DISPCNT & ~0x10000;
    reg_GXS_DB_DISPCNT = dispCnt;
    return dispCnt;
}

void InitVBlankIntr(void) {
    OS_SetIrqFunction(1, (void (*)(u32)) VBlankIntr);
    OS_SetIrqMask(1);
    reg_OS_IME;
    reg_OS_IME = 1;
    GX_VBlankIntr(1);
}

void InitSound(void) {
    struct MemoryBlock *heapBuffer;
    NNSSndHeap *heap;
    u8 *path;

    gCurrentMusic = MUSIC_NONE;
    NNS_SndInit();
    heapBuffer = AllocMemory(0xc0000, 0, -0x10);
    gSoundHeapBuffer = heapBuffer;
    heap = NNS_SndHeapCreate(heapBuffer, 0xc0000);
    path = gSoundArchivePath;
    gSoundHeap = heap;
    NNS_SndArcInit(&gSoundArchive, path, heap, 0);
    NNS_SndArcPlayerSetup(gSoundHeap);
    if (NNS_SndArcGetPlayerInfo(0xa)) {
        NNS_SndPlayerSetPlayableSeqCount(0xa, 0x10);
        NNS_SndArcGetPlayerInfo(0xa);
    }
    NNS_SndArcLoadGroup(9, gSoundHeap);
    NNS_SndHeapSaveState(gSoundHeap);
    NNS_SndHandleInit(&gMusicHandle);
    NNS_SndHandleInit(&gSoundEffectHandle);
}

void SetupSoundSmallHeap(void) {
    struct MemoryBlock *heapBuffer;
    NNSSndHeap *heap;
    u8 *path;

    gCurrentMusic = MUSIC_NONE;
    heapBuffer = AllocMemory(0x20000, 0, -0x10);
    gSoundHeapBuffer = heapBuffer;
    heap = NNS_SndHeapCreate(heapBuffer, 0x20000);
    path = gSoundArchivePath;
    gSoundHeap = heap;
    NNS_SndArcInit(&gSoundArchive, path, heap, 0);
    NNS_SndArcPlayerSetup(gSoundHeap);
    NNS_SndArcLoadGroup(9, gSoundHeap);
    NNS_SndHeapSaveState(gSoundHeap);
    NNS_SndHandleInit(&gMusicHandle);
    NNS_SndHandleInit(&gSoundEffectHandle);
}

void ReleaseSound(void) {
    NNS_SndHandleReleaseSeq(&gMusicHandle);
    NNS_SndHandleReleaseSeq(&gSoundEffectHandle);
    NNS_SndHeapDestroy(gSoundHeap);
    FreeMemory(gSoundHeapBuffer);
}

void PlayMusic(u32 seqNo) {
    if (gCurrentMusic == seqNo) {
        return;
    }
    if (seqNo >= 9) {
        return;
    }
    NNS_SndHeapLoadState(gSoundHeap, 1);
    NNS_SndArcLoadSeq(seqNo, gSoundHeap);
    NNS_SndArcPlayerStartSeq(&gMusicHandle, seqNo);
    NNS_SndPlayerSetChannelPriority(&gMusicHandle, 0x7f);
    SetMusicTempoRatio(0x100);
    gCurrentMusic = seqNo;
}

void SetMusicTempoRatio(s32 ratio) {
    NNS_SndPlayerSetTempoRatio(&gMusicHandle, ratio);
}

u16 *StopMusic(void) {
    NNS_SndPlayerStopSeq(&gMusicHandle, 0x1e);
    gCurrentMusic = MUSIC_NONE;
    return &gCurrentMusic;
}

void StopMusicEx(s32 fadeFrames) {
    NNS_SndPlayerStopSeq(&gMusicHandle, fadeFrames);
    gCurrentMusic = MUSIC_NONE;
}

void GetSoundHeapFreeSize(void) {
    GetSoundHeapAllocatableSize(gSoundHeap);
}

void PlaySoundEffect(s32 effectNo) {
    s32 playingCount;
    s32 i;
    s32 other;
    s32 seqArcNo;
    u8 *seqArcNoPtr;

    if (effectNo >= 0x7e) {
        return;
    }
    if (effectNo < 0) {
        return;
    }
    GetSoundHeapFreeSize();
    playingCount = NNS_SndPlayerCountPlayingSeqByPlayerNo(0xa);
    if (playingCount >= 0xe) {
        return;
    }
    i = 0;
    if (gFrameSoundEffects[0] != 0) {
        do {
            other = gFrameSoundEffects[i];
            if (effectNo == other) {
                return;
            }
            i++;
        } while (gFrameSoundEffects[i] != 0);
    }
    gFrameSoundEffects[i] = effectNo;
    seqArcNoPtr = &gSoundEffectTable[0].mSeqArcNo + effectNo * sizeof(struct SoundEffectEntry);
    seqArcNo = *seqArcNoPtr;
    if (seqArcNo == 0) {
        NNS_SndArcPlayerStartSeqArc(&gSoundEffectHandle, seqArcNo, gSoundEffectTable[effectNo].mSeqArcIndex);
    } else {
        NNS_SndArcLoadGroup(gSoundEffectTable[effectNo].mGroupNo, gSoundHeap);
        NNS_SndArcPlayerStartSeqArc(&gSoundEffectHandle, *seqArcNoPtr, gSoundEffectTable[effectNo].mSeqArcIndex);
    }
    NNS_SndPlayerSetChannelPriority(&gSoundEffectHandle, gSoundEffectTable[effectNo].mChannelPriority);
}
