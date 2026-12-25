#pragma once

#include "types.h"
#include "main/code_0202ec14.h"
#include "main/code_0202f74c.h"
#include "main/code_0202f6d0.h"
#include "main/code_0202f000.h"
#include "code_020730bc.h"
#include "code_02075720.h"

struct StreamThread;

// A thread of the stream player: the mutex locked while a player is stopped and the thread's load commands.
struct StreamThread {
    /* 000 */ u8 pad_00[0x4c8];
    /* 4c8 */ OSMutex mMutex;
    /* 4e0 */ NNSFndList mCommandList;
};

extern struct StreamThread *sPrepareThread;
extern struct StreamThread sStrmThread;
extern NNSSndStrmPlayer sStrmPlayer[4];
extern const s16 gVolumeDecibelTable[];

void FreeChannel(NNSSndStrmPlayer *player);
void ReleaseStreamPlayer(NNSSndStrmPlayer *player);
void ForceStopStream(NNSSndStrmPlayer *player);
void FreePlayer(NNSSndStrmPlayer *player);
void NNSi_SndArcStrmMain(void);
void RemoveCommandByPlayer(NNSFndList *commandList, NNSSndStrmPlayer *player);
