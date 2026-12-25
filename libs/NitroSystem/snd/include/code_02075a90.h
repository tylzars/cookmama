#pragma once

#include "types.h"
#include "main/code_0202ec14.h"
#include "code_020730bc.h"
#include "code_02075720.h"

struct Unk02114aa8;

struct Unk02114aa8 {
    /* 000 */ u8 pad_00[0x4c8];
    /* 4c8 */ OSMutex mUnk_4c8;
    /* 4e0 */ NNSFndList mUnk_4e0;
};

extern struct Unk02114aa8 *data_02114aa8;
extern struct Unk02114aa8 sStrmThread;
extern NNSSndStrmPlayer data_02114fa4[4];
extern const s16 gVolumeDecibelTable[];

void FreeChannel(NNSSndStrmPlayer *player);
void ReleaseStreamPlayer(NNSSndStrmPlayer *player);
void ForceStopStream(NNSSndStrmPlayer *player);
void FreePlayer(NNSSndStrmPlayer *player);
void NNSi_SndArcStrmMain(void);
void RemoveCommandByPlayer(NNSFndList *commandList, NNSSndStrmPlayer *player);
