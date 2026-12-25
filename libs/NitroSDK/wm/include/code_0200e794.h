#pragma once

#include "types.h"

struct Unk0200e16c;
struct Unk0200f330;

struct Unk0200e16c {
    /* 000 */ s32 mUnk_00;
    /* 004 */ struct Unk0200f330 *mStatusArea;
    /* 008 */ u8 pad_08[0x8];
    /* 010 */ s32 mUnk_10;
    /* 014 */ u8 pad_14[0xb4];
    /* 0c8 */ void (*mIndicationCallback)(void *);
    /* 0cc */ void (*mPortCallbacks[16])();
    /* 10c */ s32 mPortCallbackArgs[16];
    /* 14c */ s32 mUnk_14c;
    /* 150 */ u16 mUnk_150;
};

struct Unk0200f330 {
    /* 000 */ u16 mState;
    /* 002 */ u8 pad_02[0xa];
    /* 00c */ s32 mMpFlag;
    /* 010 */ u8 pad_10[0x2c];
    /* 03c */ u16 mUnk_3c;
    /* 03e */ u16 mMpRecvBufSize;
    /* 040 */ u8 pad_40[0x3c];
    /* 07c */ void *mUnk_7c;
    /* 080 */ u8 pad_80[0x6];
    /* 086 */ u8 mUnk_86[0x16];
    /* 09c */ u16 mUnk_9c;
    /* 09e */ u8 pad_9e[0x1e];
    /* 0bc */ u16 mLinkLevel;
    /* 0be */ u8 pad_be[0x8];
    /* 0c6 */ u16 mUnk_c6;
    /* 0c8 */ u8 pad_c8[0x30];
    /* 0f8 */ u16 mMaxEntry;
    /* 0fa */ u8 pad_fa[0x88];
    /* 182 */ u16 mConnectedChildren;
    /* 184 */ u8 pad_184[0x4];
    /* 188 */ u16 mOwnMemberIndex;
};

s32 WM_GetLinkLevel(void);
