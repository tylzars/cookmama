#pragma once

#include "types.h"
#include "code_02008ea4.h"
#include "code_02009990.h"
#include "code_020740bc.h"
#include "main/code_02000b44.h"

struct NNSSndHeap;
struct NNSSndSeqPlayer;
struct Unk02019480Y;
struct Unk0202f208Z;
struct Task;
struct Unk0202f7f8Z;
struct Unk0202f834Z;
struct SoundEffectEntry;
struct Unk020afd50B;
struct TextEntry;

#define SAVE_DATA_SIZE 0x108
struct Unk0202f208Z {
    /* 0000 */ s32 pad_00[4094];
    /* 3ff8 */ s32 mUnk_3ff8;
};

struct Unk0202f7f8Z {
    /* 00 */ s32 pad_00[4];
    /* 10 */ s32 mRemoveRequested;
    /* 14 */ s32 pad_14[3];
    /* 20 */ void (*mNextSceneFunc)();
    /* 24 */ s32 pad_24[1];
    /* 28 */ s32 mWaitFrames;
};

struct Unk0202f834Z {
    /* 00 */ void (*mUpdateCallback)();
    /* 04 */ s32 pad_04[4];
    /* 14 */ void (*mExitCallback)();
    /* 18 */ s32 pad_18[1];
    /* 1c */ void (*mNextSceneFunc)();
    /* 20 */ s32 pad_20[1];
    /* 24 */ s32 mSkipFadeOut;
};

struct SoundEffectEntry {
    /* 0 */ u8 mGroupNo;
    /* 1 */ u8 mSeqArcNo;
    /* 2 */ u8 mUnk_02;
    /* 3 */ u8 mSeqArcIndex;
    /* 4 */ u8 mChannelPriority;
};

struct Unk020afd50B {
    /* 0 */ struct Task *mTask;
};

s32 GetCRC16();
extern u16 gCurrentMusic;
extern u8 *gSoundArchivePath;
extern struct SoundEffectEntry gSoundEffectTable[126];
extern struct Unk020afd50B *gFreeTaskTop;
extern struct NNSSndSeqPlayer *gSoundEffectHandle;
extern struct NNSSndHeap *gSoundHeap;
extern NNSSndArc gSoundArchive;
extern u16 gCardLockId;
extern struct Task *gCurrentTask;
extern struct Task *gFreeTaskStack[256];
extern struct Task gTaskPool[256];
extern u8 gLanguagePlusOne;

void PlaySoundEffect(s32 effectNo);
void GetSoundHeapFreeSize(void);
void StopMusicEx(s32 fadeFrames);
u16 *StopMusic(void);
void SetMusicTempoRatio(s32 ratio);
void PlayMusic(u32 seqNo);
void ReleaseSound(void);
void SetupSoundSmallHeap(void);
void InitSound(void);
void InitVBlankIntr(void);
s32 InitOs(void);
void InitSystem(void);
BOOL ReadSaveData(void);
BOOL WriteSaveData(void);
void InitSaveBackup(s32 a0);
void VBlankIntr(void);
void AddCommonTasks(s32 withPauseTasks);
void SetTasksPaused(s32 paused);
void NopTask(void);
struct Task *GetTaskListHead(void);
void *GetCurrentTask(void);
void RequestRemoveAllTasks(void);
void RemoveRequestedTasks(void);
void RunTasks(void);
struct Task *AddTaskWithArg(void (*callback)(), u32 priority, struct TextEntry *arg);
struct Task *AddTask(void (*callback)(), u32 priority);
struct Task **InitTaskList(void);
s32 GetLanguage(void);
BOOL WriteChangedSaveData(void);
void CopySaveData(struct Unk02019480Y *source, u8 *dest);
s32 GetSaveDataSize(void);
BOOL IsSaveDataValid(void);
void SetSaveDataMagic(void);
struct Unk02019480Y *GetSaveData(void);
u16 *GetSaveDataBuffer(void);
void StartNextScene(void);
void FadeOutToNextScene(void);
void InitGame(void);
