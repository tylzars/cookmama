#pragma once

#include "types.h"

#define MULTIBOOT_CHILD_PIECE_BUFFER_SIZE 0x1e

typedef struct MBCommParentBlockHeader {
    /* 00 */ u8 mType;
    /* 01 */ u8 mUnk_01;
    /* 02 */ u16 mFid;
    /* 04 */ u16 mSeqno;
} MBCommParentBlockHeader;

typedef struct Unk020100d4E {
    /* 00 */ u8 mUnk_00;
    /* 01 */ u8 mUnk_01;
    /* 02 */ u8 mUnk_02;
    /* 03 */ u8 mUnk_03[17];
} Unk020100d4E;

typedef struct Unk02014974B {
    /* 00 */ u8 mUnk_00[32];
} Unk02014974B;

typedef struct MbRequestPieceBuf {
    /* 000 */ Unk02014974B mUnk_000[15];
    /* 1e0 */ u32 mDataBmp[15];
} MbRequestPieceBuf;

typedef struct PieceSizes {
    /* 00 */ s32 mPieceSize;
    /* 04 */ s32 mPieceCount;
    /* 08 */ s32 mBufSize;
} PieceSizes;

s32 IsGetAllRequestData(s32 child);
void *MBi_ReceiveRequestDataPiece(Unk020100d4E *message, s32 child);
void *MBi_SetRecvBufferFromChild(u8 *bytes, Unk020100d4E *message, s32 child);
u8 *MBi_MakeParentSendBuffer(MBCommParentBlockHeader *message, u8 *output);
void MBi_ClearParentPieceBuffer(s32 child);
void MBi_SetParentPieceBuffer(MbRequestPieceBuf *buffer);
void MBi_SetChildMPMaxSize(s32 packetSize);
