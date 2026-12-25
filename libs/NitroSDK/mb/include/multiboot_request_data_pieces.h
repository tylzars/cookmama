#pragma once

#include "types.h"

#define MULTIBOOT_CHILD_PIECE_BUFFER_SIZE 0x1e

typedef struct MBCommParentBlockHeader {
    /* 00 */ u8 mType;
    /* 01 */ u8 mPad1;
    /* 02 */ u16 mFid;
    /* 04 */ u16 mSeqno;
} MBCommParentBlockHeader;

typedef struct ChildMessage {
    /* 00 */ u8 mKind;
    /* 01 */ u8 mPad1;
    /* 02 */ u8 mPieceRequestByte;
    /* 03 */ u8 mPieceData[17];
} ChildMessage;

typedef struct RequestPieceRow {
    /* 00 */ u8 mData[32];
} RequestPieceRow;

typedef struct MbRequestPieceBuf {
    /* 000 */ RequestPieceRow mDataBuf[15];
    /* 1e0 */ u32 mDataBmp[15];
} MbRequestPieceBuf;

typedef struct PieceSizes {
    /* 00 */ s32 mPieceSize;
    /* 04 */ s32 mPieceCount;
    /* 08 */ s32 mBufSize;
} PieceSizes;

BOOL IsGetAllRequestData(s32 child);
void *MBi_ReceiveRequestDataPiece(ChildMessage *message, s32 child);
void *MBi_SetRecvBufferFromChild(u8 *bytes, ChildMessage *message, s32 child);
u8 *MBi_MakeParentSendBuffer(MBCommParentBlockHeader *message, u8 *output);
void MBi_ClearParentPieceBuffer(s32 child);
void MBi_SetParentPieceBuffer(MbRequestPieceBuf *buffer);
void MBi_SetChildMPMaxSize(s32 packetSize);
