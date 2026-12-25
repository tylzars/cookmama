#include "multiboot_parent_state_machine_2.h"
#include "code_0200fe88.h"
#include "code_020100d4.h"
#include "multiboot_communication.h"
#include "code_02014594.h"
#include "code_0201478c.h"
#include "code_020145a8.h"
#include "multiboot_parent_callback_and_block_info.h"
#include "multiboot_request_data_pieces.h"

void OS_Terminate(void);
u8 *MBi_MakeParentSendBuffer(MBCommParentBlockHeader *message, u8 *output);
s32 MBi_BlockHeaderEnd(s32 a, u16 b, void *c);
void MBi_calc_sendblock(u32 a);
u32 MBi_ReadFromCache(MBiCacheList *table, s32 offset, void *destination, u32 byteCount);

s32 MBi_CommParentSendBlock(void) {
    Unk0200ff24B m;
    Unk0200fbc4B o;
    void *p;
    u32 addr;
    MBiCacheList *q;
    DataRangeLoadJob *t;
    MBiCacheInfo *best;
    MBiCacheInfo *v1;
    s32 k;
    u8 i;

    if (mbc->mEntryCount == 0) {
        return 21;
    }
    i = 0;
    do {
        mbc->mCurFileid = (mbc->mCurFileid + 1) % 16;
        if (mbc->mFileInfo[mbc->mCurFileid].mEntryUsed != 0 &&
            mbc->mFileInfo[mbc->mCurFileid].mPollbmp != 0) {
            break;
        }
        i++;
    } while (i < 16);
    if (i == 16) {
        return 21;
    }
    MBi_calc_sendblock(mbc->mCurFileid);
    if (MBi_get_blockinfo(&o, &mbc->mFileInfo[mbc->mCurFileid].mBlockInfoTable,
                          mbc->mFileInfo[mbc->mCurFileid].mCurrentb,
                          &mbc->mFileInfo[mbc->mCurFileid]) == 0) {
        return 21;
    }
    m.mUnk_00 = 4;
    m.mUnk_02 = mbc->mCurFileid;
    m.mUnk_04 = mbc->mFileInfo[mbc->mCurFileid].mCurrentb;
    p = MBi_MakeParentSendBuffer((MBCommParentBlockHeader *) &m, (u8 *) mbc);
    addr = (o.mUnk_08 - ((MB_CommPWork *) ((u8 *) mbc + mbc->mCurFileid * sizeof(DownloadFileEntry)))->mFileInfo[0].mBlockInfoTable.mUnk_00[o.mUnk_0c]) +
           ((MB_CommPWork *) ((u8 *) mbc + mbc->mCurFileid * sizeof(DownloadFileEntry)))->mFileInfo[0].mCardMapping[o.mUnk_0c];
    q = ((MB_CommPWork *) ((u8 *) mbc + mbc->mCurFileid * sizeof(DownloadFileEntry)))->mFileInfo[0].mCacheList;
    if (MBi_ReadFromCache(q, addr, p, o.mUnk_04) == 0) {
        t = &mbc->mCurTask;
        if (MBi_IsTaskBusy((struct Unk0200fbc4F *) t) == 0) {
            if (q->mLifetime != 0) {
                q->mLifetime = q->mLifetime - 1;
            } else {
                v1 = q->mList;
                best = 0;
                for (k = 0; k < 4; k++) {
                    if (v1[k].mState == 2) {
                        if (best == 0 || best->mSrc > v1[k].mSrc) {
                            best = &v1[k];
                        }
                    }
                }
                if (best == 0) {
                    OS_Terminate();
                }
                q->mLifetime = 2;
                best->mState = 1;
                best->mSrc = addr & ~31;
                t->mDataRange = best;
                t->mDataRangeTable = q;
                MBi_SetTask((struct Unk0200fbc4F *) t, MBi_ReloadCache, 0, 4);
            }
        }
        return 21;
    }
    return MBi_BlockHeaderEnd(o.mUnk_04 + 6, mbc->mFileInfo[mbc->mCurFileid].mPollbmp,
                              mbc);
}
