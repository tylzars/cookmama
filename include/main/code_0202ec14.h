#pragma once

#include "types.h"
#include "code_02008ea4.h"
#include "code_02009990.h"
#include "main/code_02000b44.h"

struct NNSSndHeap;
struct NNSSndSeqPlayer;
struct Unk02019480Y;
struct Unk0202f208Z;
struct Task;
struct Unk0202f7f8Z;
struct Unk0202f834Z;
struct Unk02074144Y;
struct Unk020741f0B;
struct Unk02074e88;
struct Unk02074e88B;
struct Unk02075e58;
struct SoundEffectEntry;
struct Unk020afd50B;
struct Unk020e8fdcB;
struct Unk02100c04;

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

struct Unk020741f0B {
    /* 00 */ u8 pad_00[0x8];
    /* 08 */ s32 mUnk_08;
    /* 0c */ s32 mUnk_0c;
    /* 10 */ s32 mUnk_10;
    /* 14 */ s32 mUnk_14;
    /* 18 */ s32 mUnk_18;
    /* 1c */ s32 mUnk_1c;
};

struct Unk02074e88B {
    /* 0 */ u8 pad_00[0x4];
};

struct Unk02074e88 {
    /* 00 */ u8 pad_00[0x8];
    /* 08 */ s32 mUnk_08;
    /* 0c */ s32 mUnk_0c;
    /* 10 */ s32 mUnk_10;
    /* 14 */ u8 mUnk_14[0x24];
    /* 38 */ s32 mUnk_38;
    /* 3c */ struct Unk02074e88B mUnk_3c;
};

struct Unk02075e58 {
    /* 0 */ s32 mUnk_00;
    /* 4 */ s32 mUnk_04;
    /* 8 */ s32 mUnk_08;
    /* c */ s32 mUnk_0c;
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

struct Unk02100c04 {
    /* 00 */ s32 pad_00[4];
    /* 10 */ s32 mUnk_10;
    /* 14 */ s32 mUnk_14;
    /* 18 */ s32 mUnk_18;
    /* 1c */ s32 mUnk_1c;
    /* 20 */ s32 mUnk_20;
    /* 24 */ s32 mUnk_24;
    /* 28 */ s32 pad_28[2];
    /* 30 */ s32 mUnk_30;
    /* 34 */ FSFile mUnk_34;
    /* 7c */ FSFileID mUnk_7c;
    /* 84 */ struct Unk02074144Y *mUnk_84;
    /* 88 */ void *mUnk_88;
    /* 8c */ struct Unk020741f0B *mUnk_8c;
};

s32 GetCRC16();
extern u16 gCurrentMusic;
extern u8 *gSoundArchivePath;
extern struct SoundEffectEntry gSoundEffectTable[126];
extern struct Unk020afd50B *gFreeTaskTop;
extern struct NNSSndSeqPlayer *gSoundEffectHandle;
extern struct NNSSndHeap *gSoundHeap;
extern struct Unk02100c04 gSoundArchive;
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
struct Task *AddTaskWithArg(void (*callback)(), u32 priority, struct Unk020e8fdcB *arg);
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
