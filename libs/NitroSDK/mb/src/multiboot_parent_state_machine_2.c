#include "multiboot_parent_state_machine_2.h"
#include "code_020100d4.h"
#include "code_02012770.h"
#include "code_02014400.h"
#include "code_0201478c.h"
#include "multiboot_parent_callback_and_block_info.h"
#include "multiboot_request_data_pieces.h"

void MBi_ReloadCache(Unk0200fbc4 *job);
void func_02006440(void);
u8 *MBi_MakeParentSendBuffer(MBCommParentBlockHeader *message, u8 *output);
s32 MBi_get_blockinfo(Unk0200fbc4B *a, Unk0200fbc4C *b, u32 c, Unk0200fbc4D *d);
extern Unk0200ff24 *mbc;
s32 MBi_BlockHeaderEnd(s32 a, u16 b, void *c);
u32 MBi_IsTaskBusy(Unk0200fbc4F *a);
void MBi_calc_sendblock(u32 a);
u32 MBi_ReadFromCache(MBiCacheList *table, s32 offset, void *destination, u32 byteCount);
void MBi_SetTask(Unk0200fbc4F *a, void *b, void (*c)(void), u32 d);

s32 MBi_CommParentSendBlock(void) {
    Unk0200ff24B m;
    Unk0200fbc4B o;
    void *p;
    u32 addr;
    Unk0200fbc4H *q;
    Unk0200fbc4 *t;
    MBiCacheInfo *best;
    MBiCacheInfo *v1;
    s32 k;
    u8 i;

    if (mbc->mEntryCount == 0) {
        return 21;
    }
    i = 0;
    do {
        mbc->mSendEntryIndex = (mbc->mSendEntryIndex + 1) % 16;
        if (mbc->mEntries[mbc->mSendEntryIndex].mUnk_5ca != 0 &&
            mbc->mEntries[mbc->mSendEntryIndex].mUnk_5c4 != 0) {
            break;
        }
        i++;
    } while (i < 16);
    if (i == 16) {
        return 21;
    }
    MBi_calc_sendblock(mbc->mSendEntryIndex);
    if (MBi_get_blockinfo(&o, &mbc->mEntries[mbc->mSendEntryIndex].mUnk_5a4,
                          mbc->mEntries[mbc->mSendEntryIndex].mUnk_5c0,
                          &mbc->mEntries[mbc->mSendEntryIndex]) == 0) {
        return 21;
    }
    m.mUnk_00 = 4;
    m.mUnk_02 = mbc->mSendEntryIndex;
    m.mUnk_04 = mbc->mEntries[mbc->mSendEntryIndex].mUnk_5c0;
    p = MBi_MakeParentSendBuffer((MBCommParentBlockHeader *) &m, (u8 *) mbc);
    addr = (o.mUnk_08 - UNK_ENTRY(mbc->mSendEntryIndex).mUnk_5a4.mUnk_00[o.mUnk_0c]) +
           UNK_ENTRY(mbc->mSendEntryIndex).mUnk_5d0[o.mUnk_0c];
    q = UNK_ENTRY(mbc->mSendEntryIndex).mUnk_5cc;
    if (MBi_ReadFromCache((MBiCacheList *) q, addr, p, o.mUnk_04) == 0) {
        t = &mbc->mTaskInfo;
        if (MBi_IsTaskBusy((struct Unk0200fbc4F *) t) == 0) {
            if (q->mUnk_00 != 0) {
                q->mUnk_00 = q->mUnk_00 - 1;
            } else {
                v1 = q->mUnk_30;
                best = 0;
                for (k = 0; k < 4; k++) {
                    if (v1[k].mState == 2) {
                        if (best == 0 || best->mSrc > v1[k].mSrc) {
                            best = &v1[k];
                        }
                    }
                }
                if (best == 0) {
                    func_02006440();
                }
                q->mUnk_00 = 2;
                best->mState = 1;
                best->mSrc = addr & ~31;
                t->mUnk_10 = best;
                t->mUnk_14 = q;
                MBi_SetTask((struct Unk0200fbc4F *) t, MBi_ReloadCache, 0, 4);
            }
        }
        return 21;
    }
    return MBi_BlockHeaderEnd(o.mUnk_04 + 6, mbc->mEntries[mbc->mSendEntryIndex].mUnk_5c4,
                              mbc);
}
