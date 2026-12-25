#pragma once

#include "types.h"
#include "code_0200b284.h"
#include "main/code_020194b8.h"
#include "main/code_0201c690.h"

struct PictureSource;
struct Unk0202e6ac;
struct Unk0206da6cX;
struct Unk0206da6cY;
struct Unk0206dbb0Z;
struct Unk0206de84Z;
struct StageMessageWork;
struct Unk0206df94X;
struct Unk0206df94Y;
struct Unk0206df94Z;
struct Unk0206e0b4Y;
struct Unk0206e0b4Z;
struct PictureFiles;
struct Unk0210bc6c;
struct KeyState;
struct Unk02113978;

struct Unk0206da6cX {
    /* 0 */ s16 mUnk_00;
    /* 2 */ u8 pad_02[0x2];
};

struct Unk0206da6cY {
    /* 00 */ s32 pad_00[8];
    /* 20 */ struct Unk0210bc6c *mUnk_20;
    /* 24 */ s32 mUnk_24;
    /* 28 */ s32 mUnk_28;
};

struct Unk0206dbb0Z {
    /* 00 */ s32 pad_00[9];
    /* 24 */ s32 mUnk_24;
    /* 28 */ s32 mUnk_28;
};

struct Unk0206de84Z {
    /* 00 */ s32 pad_00[5];
    /* 14 */ void (*mUnk_14)();
    /* 18 */ s32 pad_18[1];
    /* 1c */ u8 *mUnk_1c;
    /* 20 */ s32 pad_20[1];
    /* 24 */ s32 mUnk_24;
    /* 28 */ s32 pad_28[1];
    /* 2c */ s32 mUnk_2c;
};

struct StageMessageWork {
    /* 00 */ s32 pad_00[4];
    /* 10 */ s32 mRemoveRequested;
    /* 14 */ s32 pad_14[2];
    /* 1c */ struct Unk0206df94Z *mCell0Picture;
    /* 20 */ struct Unk0206df94Y *mRemainingPicture;
    /* 24 */ struct Unk0206df94X *mCell1Picture;
    /* 28 */ s32 mStateFrames;
};

struct Unk0206df94X {
    /* 0 */ s32 pad_00[3];
    /* c */ u16 mUnk_0c;
    /* e */ u16 mUnk_0e;
};

struct Unk0206df94Y {
    /* 0 */ s32 pad_00[3];
    /* c */ u16 mUnk_0c;
    /* e */ u16 mUnk_0e;
};

struct Unk0206df94Z {
    /* 0 */ s32 pad_00[3];
    /* c */ u16 mUnk_0c;
    /* e */ u16 mUnk_0e;
};

struct Unk0206e0b4Y {
    /* 00 */ s32 pad_00[7];
    /* 1c */ struct Unk0206e0b4Z *mUnk_1c;
    /* 20 */ struct Unk0206e0b4Z *mUnk_20;
    /* 24 */ struct Unk0206e0b4Z *mUnk_24;
};

struct Unk0206e0b4Z {
    /* 0 */ u8 pad_00[0x6];
    /* 6 */ u16 mUnk_06;
    /* 8 */ u16 mUnk_08;
    /* a */ u8 pad_0a[0x2];
    /* c */ u16 mUnk_0c;
    /* e */ u16 mUnk_0e;
};

struct KeyState {
    /* 0 */ u16 mDown;
    /* 2 */ u16 mPressed;
    /* 4 */ u16 mRepeat;
    /* 6 */ u16 mPressedOrRepeat;
};

struct Unk02113978 {
    /* 00 */ s32 mUnk_00;
    /* 04 */ struct Unk0202e6ac *mUnk_04;
    /* 08 */ s32 mUnk_08;
    /* 0c */ s32 mUnk_0c;
    /* 10 */ s32 mUnk_10;
    /* 14 */ s32 mUnk_14;
    /* 18 */ s32 mUnk_18;
};

extern void (*gStageMessageNextScene)();
extern struct PictureFiles gStageMessageFiles;
extern struct KeyState gKeys;
extern u16 gKeyHeldFrames[];
extern s8 gMicSample;
extern struct Unk0202e6ac *gMicSampleBuffer;
extern s32 gMicWaitFrames;
extern PMSleepCallbackInfo gMicSleepCallbackInfo;
extern struct Unk02113978 gMicAutoParam;

void UpdateYaji(void);
void SetYajiStateEx(s32 state, s32 slot);
void SetYajiState(s32 state);
void ShowYajiAnimEx(s32 x, s32 y, s32 anim, s32 slot);
void ShowYajiAnim8Ex(s32 x, s32 y, s32 slot);
void ShowYajiAnim8(s32 x, s32 y);
void ShowYajiAnim0Ex(s32 x, s32 y, s32 slot);
void ShowYajiAnim0(s32 x, s32 y);
void ShowYajiEx(s32 x, s32 y, s32 cell, s32 anim, s32 slot);
void ShowYaji(s32 x, s32 y, s32 cell, s32 anim);
void CreateYaji(void *files, s32 slot);
void CreateSharedYaji(s32 slot);
void CreateFirstYaji(void *files);
void LoadYaji(void);
void StageMessagePopIn(void);
void StageMessageWaitFadeIn(void);
void StageMessageCreatePictures(void);
void StageMessageStart(void);
void StageMessageRelease(void);
void StageMessageLoad(void);
s32 StageMessageInitDisplay(void);
void StageMessageExit(void);
void StageMessageUpdate(void);
void StageMessageInit(void);
s32 GetKeys(s32 index);
void UpdateKeyPressAndRepeat(void);
void UpdateKeys(void);
void StartMicTask(void);
s32 GetMicSample(void);
void UpdateMicSample(void);
void StopMicSampling(void);
void StartMicSampling(void);
void ResetMicWaitFrames(void);
void InitMic(void);
