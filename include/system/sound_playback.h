#pragma once

#include "cooking/cooking_state_and_save_data.h"
#include "types.h"
#include "archive_register_load_and_async_end.h"
#include "file_lookup_open_and_read_request.h"
#include "sound_capture_effect.h"
#include "system/task_and_memory_block.h"

struct NNSSndHeap;
struct NNSSndSeqPlayer;
struct SaveData;
struct IrqCheckWordView;
struct Task;
struct NextSceneTask;
struct SceneTask;
struct SoundEffectEntry;
struct TaskSlot;
struct TextEntry;

#define SAVE_DATA_SIZE 0x108
struct IrqCheckWordView {
    /* 0000 */ s32 pad_00[4094];
    /* 3ff8 */ s32 mCheckFlags;
};

struct NextSceneTask {
    /* 00 */ s32 pad_00[4];
    /* 10 */ BOOL mRemoveRequested;
    /* 14 */ s32 pad_14[3];
    /* 20 */ void (*mNextSceneFunc)();
    /* 24 */ s32 pad_24[1];
    /* 28 */ s32 mWaitFrames;
};

struct SceneTask {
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

struct TaskSlot {
    /* 0 */ struct Task *mTask;
};

s32 GetCRC16();
extern u16 gCurrentMusic;
extern u8 *gSoundArchivePath;
extern struct SoundEffectEntry gSoundEffectTable[126];
extern struct TaskSlot *gFreeTaskTop;
extern struct NNSSndSeqPlayer *gSoundEffectHandle;
extern struct NNSSndHeap *gSoundHeap;
extern NNSSndArc gSoundArchive;
extern u16 gCardLockId;
extern struct Task *gCurrentTask;
extern struct Task *gFreeTaskStack[256];
extern struct Task gTaskPool[256];

void PlaySoundEffect(s32 effectNo);
void GetSoundHeapFreeSize(void);
void StopMusicEx(s32 fadeFrames);
u16 *StopMusic(void);
void SetMusicTempoRatio(s32 ratio);
void PlayMusic(u32 seqNo);
void ReleaseSound(void);
void SetupSoundSmallHeap(void);
void InitSound(void);
