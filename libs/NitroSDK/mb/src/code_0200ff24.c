#include "code_0200ff24.h"
#include "code_020100d4.h"
#include "code_02012770.h"
#include "multiboot_request_data_pieces.h"

extern u8 prev_fid;
void MI_CpuCopy8(const void *srcp, void *dstp, u32 c);
u8 *MBi_MakeParentSendBuffer(MBCommParentBlockHeader *message, u8 *output);
extern Unk0200ff24 *mbc;
s32 MBi_BlockHeaderEnd(s32 a, u16 b, void *c);
void MI_CpuFill8(void *dstp, u32 data, u32 size);

s32 MBi_CommParentSendDLFileInfo(void) {
    u8 cnt[16];
    Unk0200ff24B m;
    u16 i;
    u8 j;
    u8 idx;
    s8 sel;
    u16 mask;
    void *p;

    mask = 0;
    sel = -1;
    MI_CpuFill8(cnt, 0, 16);
    for (i = 1; i <= 15; i++) {
        if (mbc->mChildState[i - 1] == 5) {
            cnt[mbc->mEntryOfChild[i - 1]]++;
        }
    }
    idx = prev_fid;
    for (j = 0; j < 16; j++) {
        idx = (idx + 1) % 16;
        if (mbc->mEntries[idx].mUnk_5ca != 0) {
            if (cnt[idx] != 0) {
                sel = idx;
                break;
            }
        }
    }
    if (sel == -1) {
        return 21;
    }
    prev_fid = sel;
    for (i = 1; i <= 15; i++) {
        if (mbc->mChildState[i - 1] == 5) {
            if (sel == mbc->mEntryOfChild[i - 1]) {
                mask = mask | (1 << i);
            }
        }
    }
    m.mUnk_00 = 3;
    m.mUnk_02 = sel;
    p = MBi_MakeParentSendBuffer((MBCommParentBlockHeader *) &m, (u8 *) mbc);
    if (p != 0) {
        MI_CpuCopy8(&mbc->mEntries[sel], p, 228);
    }
    return MBi_BlockHeaderEnd(234, mask, mbc);
}
