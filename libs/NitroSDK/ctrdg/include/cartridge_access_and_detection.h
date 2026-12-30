#pragma once

#include "registers.h"

// The id of an empty slot, and the header byte that says where a cartridge keeps its id.
#define CARTRIDGE_NO_ID_HALFWORD 0xffff
#define CARTRIDGE_ID_SELECTOR_HEADER_HALFWORD 0x96

typedef struct CTRDGLockByProc {
    /* 00 */ u32 mLocked;
    /* 04 */ u32 mIrq;
} CTRDGLockByProc;

// The access times of the slot while they are changed for a check.
typedef struct CTRDGRomCycle {
    /* 0 */ u32 mFirstAccess;
    /* 4 */ u32 mSecondAccess;
} CTRDGRomCycle;

typedef union CartridgeHeaderBuffer {
    struct {
        /* 00 */ u8 mUnk_00[4];
        /* 04 */ u8 mBiosBytes[0x9c];
    };
    struct {
        /* 00 */ u8 pad_00_b[0x80];
        /* 80 */ u8 mUnk_80[0x2c];
        /* ac */ u32 mIdWord;
        /* b0 */ u16 mMakerCode;
        /* b2 */ u8 mIdSelector;
        /* b3 */ u8 pad_b3[0x2];
        /* b5 */ u8 mExLsiId[3];
        /* b8 */ u8 mUnk_b8[6];
        /* be */ u16 mIdHalfword;
    };
} CartridgeHeaderBuffer;

extern s32 (*CTRDG_UserCallback)(s32);

void CTRDGi_SendtoPxi(u32 data);
void CTRDGi_UnlockByProcessor(u16 lockID, CTRDGLockByProc *info);
void CTRDGi_LockByProcessor(u16 lockID, CTRDGLockByProc *info);
void CTRDGi_RestoreAccessCycle(CTRDGRomCycle *savedCycle);
void CTRDGi_ChangeLatestAccessCycle(CTRDGRomCycle *savedCycle);
BOOL CTRDG_IsExisting(void);
void CTRDGi_InitCommon(void);
void CTRDG_TerminateForPulledOut(void);
void CTRDGi_PulledOutCallback(s32 tag, s32 data);
void CTRDGi_CallbackForInitModuleInfo(u32 tag, u32 data);

extern u16 CTRDGi_Work[2];
