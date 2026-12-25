#include "multiboot_request_data_pieces.h"

extern PieceSizes gPieceSizes;
void MI_CpuFill8(void *dstp, u32 data, u32 size);
extern MbRequestPieceBuf *req_buf;
void MI_CpuCopy8(const void *srcp, void *dstp, u32 c);

void MBi_SetChildMPMaxSize(s32 packetSize) {
    gPieceSizes.mPieceSize = packetSize - 2;
    gPieceSizes.mPieceCount = 30 / gPieceSizes.mPieceSize;
    gPieceSizes.mBufSize = 30;
}

void MBi_SetParentPieceBuffer(MbRequestPieceBuf *buffer) {
    req_buf = buffer;
    MI_CpuFill8(buffer, 0, sizeof(*buffer));
}

void MBi_ClearParentPieceBuffer(s32 child) {
    if (req_buf == 0) {
        return;
    }
    MI_CpuFill8(&req_buf->mUnk_000[child - 1], 0, 30);
    req_buf->mDataBmp[child - 1] = 0;
}

u8 *MBi_MakeParentSendBuffer(MBCommParentBlockHeader *message, u8 *output) {
    u8 *c = output;

    *c++ = message->mType;
    switch (message->mType) {
        case 4:
            *c++ = message->mFid;
            *c++ = (message->mFid & 0xff00) >> 8;
            *c++ = message->mSeqno;
            *c++ = (message->mSeqno & 0xff00) >> 8;
            break;
        case 1:
        case 2:
        case 3:
        case 5:
        case 6:
            break;
        default:
            return 0;
    }
    return c;
}

void *MBi_SetRecvBufferFromChild(u8 *bytes, Unk020100d4E *message, s32 child) {
    u8 *r;

    message->mUnk_00 = bytes[0];
    switch (message->mUnk_00) {
        case 7:
            if (IsGetAllRequestData(child) != 0) {
                return &req_buf->mUnk_000[child - 1];
            }
            message->mUnk_02 = bytes[1];
            if (message->mUnk_02 > gPieceSizes.mPieceCount) {
                return 0;
            }
            MI_CpuCopy8(bytes + 2, message->mUnk_03, gPieceSizes.mPieceSize);
            r = MBi_ReceiveRequestDataPiece(message, child);
            break;
        case 8:
            r = bytes + 3;
            *(u16 *) &message->mUnk_02 = bytes[1] & 0xff;
            *(u16 *) &message->mUnk_02 = *(u16 *) &message->mUnk_02 | ((bytes[2] << 8) & 0xff00);
            break;
        case 9:
            r = bytes + 3;
            *(u16 *) &message->mUnk_02 = bytes[1] & 0xff;
            *(u16 *) &message->mUnk_02 = *(u16 *) &message->mUnk_02 | ((bytes[2] << 8) & 0xff00);
            MI_CpuCopy8(r, &message->mUnk_03[1], gPieceSizes.mPieceSize);
            r += gPieceSizes.mPieceSize;
            break;
        default:
            return 0;
    }
    return r;
}

void *MBi_ReceiveRequestDataPiece(Unk020100d4E *message, s32 child) {
    MbRequestPieceBuf *t = req_buf;
    u8 c;

    if (t == 0) {
        return 0;
    }
    c = message->mUnk_02;
    if (c > gPieceSizes.mPieceCount) {
        return 0;
    }
    MI_CpuCopy8(message->mUnk_03, (u8 *) &t->mUnk_000[child - 1] + c * gPieceSizes.mPieceSize, gPieceSizes.mPieceSize);
    req_buf->mDataBmp[child - 1] |= 1 << c;
    if (IsGetAllRequestData(child) != 0) {
        return &req_buf->mUnk_000[child - 1];
    }
    return 0;
}

s32 IsGetAllRequestData(s32 child) {
    u16 i;

    for (i = 0; i < gPieceSizes.mPieceCount; i++) {
        if ((req_buf->mDataBmp[child - 1] & (1 << i)) == 0) {
            return 0;
        }
    }
    return 1;
}
