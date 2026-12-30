#include "file_path_and_open_close_commands.h"
#include "archive_register_load_and_async_end.h"
#include "multiboot_message_headers_and_request_pieces.h"

PieceSizes gPieceSizes;
MbRequestPieceBuf *req_buf;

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
    if (req_buf == NULL) {
        return;
    }
    MI_CpuFill8(&req_buf->mDataBuf[child - 1], 0, 30);
    req_buf->mDataBmp[child - 1] = 0;
}

u8 *MBi_MakeParentSendBuffer(MBCommParentBlockHeader *message, u8 *output) {
    u8 *cursor = output;

    *cursor++ = message->mType;
    switch (message->mType) {
        case PARENT_MESSAGE_BEGIN_SEND:
            *cursor++ = message->mFid;
            *cursor++ = (message->mFid & 0xff00) >> 8;
            *cursor++ = message->mSeqno;
            *cursor++ = (message->mSeqno & 0xff00) >> 8;
            break;
        case PARENT_MESSAGE_LISTENING:
        case PARENT_MESSAGE_TURNED_DOWN:
        case PARENT_MESSAGE_WELCOMED:
        case PARENT_MESSAGE_SEND_FINISHED:
        case PARENT_MESSAGE_GAVE_UP:
            break;
        default:
            return NULL;
    }
    return cursor;
}

void *MBi_SetRecvBufferFromChild(u8 *bytes, ChildMessage *message, s32 child) {
    u8 *result;

    message->mKind = bytes[0];
    switch (message->mKind) {
        case CHILD_MESSAGE_REQUEST:
            if (IsGetAllRequestData(child) != 0) {
                return &req_buf->mDataBuf[child - 1];
            }
            message->mPieceRequestByte = bytes[1];
            if (message->mPieceRequestByte > gPieceSizes.mPieceCount) {
                return NULL;
            }
            MI_CpuCopy8(bytes + 2, message->mPieceData, gPieceSizes.mPieceSize);
            result = MBi_ReceiveRequestDataPiece(message, child);
            break;
        case CHILD_MESSAGE_ACCEPT_ACK:
            result = bytes + 3;
            *(u16 *) &message->mPieceRequestByte = bytes[1] & 0xff;
            *(u16 *) &message->mPieceRequestByte = *(u16 *) &message->mPieceRequestByte | ((bytes[2] << 8) & 0xff00);
            break;
        case CHILD_MESSAGE_ACK_WITH_DATA:
            result = bytes + 3;
            *(u16 *) &message->mPieceRequestByte = bytes[1] & 0xff;
            *(u16 *) &message->mPieceRequestByte = *(u16 *) &message->mPieceRequestByte | ((bytes[2] << 8) & 0xff00);
            MI_CpuCopy8(result, &message->mPieceData[1], gPieceSizes.mPieceSize);
            result += gPieceSizes.mPieceSize;
            break;
        default:
            return NULL;
    }
    return result;
}

void *MBi_ReceiveRequestDataPiece(ChildMessage *message, s32 child) {
    MbRequestPieceBuf *pieceBuffer = req_buf;
    u8 pieceIndex;

    if (pieceBuffer == NULL) {
        return NULL;
    }
    pieceIndex = message->mPieceRequestByte;
    if (pieceIndex > gPieceSizes.mPieceCount) {
        return NULL;
    }
    MI_CpuCopy8(message->mPieceData, (u8 *) &pieceBuffer->mDataBuf[child - 1] + pieceIndex * gPieceSizes.mPieceSize,
                gPieceSizes.mPieceSize);
    req_buf->mDataBmp[child - 1] |= 1 << pieceIndex;
    if (IsGetAllRequestData(child) != 0) {
        return &req_buf->mDataBuf[child - 1];
    }
    return NULL;
}

BOOL IsGetAllRequestData(s32 child) {
    u16 pieceIndex;

    for (pieceIndex = 0; pieceIndex < gPieceSizes.mPieceCount; pieceIndex++) {
        if ((req_buf->mDataBmp[child - 1] & (1 << pieceIndex)) == 0) {
            return FALSE;
        }
    }
    return TRUE;
}
