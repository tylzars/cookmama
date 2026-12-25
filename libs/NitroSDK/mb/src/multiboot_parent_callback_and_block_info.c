#include "multiboot_parent_callback_and_block_info.h"

void OS_Terminate(void);
s32 _u32_div_f(s32 a, s32 b);
extern u32 MBi_defaultLoadSegList[];
u32 OS_DisableInterrupts(void);
u32 OS_RestoreInterrupts(u32 a);
u32 IsChildAidValid(u32 a);
void MI_CpuCopy8(const void *srcp, void *dstp, u32 c);

void MBi_SetSegmentInfo(SegmentBuffer *source, u32 *kindWord, MbSegmentInfo *range, u32 *nextAddress) {
    u32 *q;
    s32 f1;
    s32 f2;
    u32 end;
    u32 x;
    u32 n;

    switch (*kindWord) {
        case 0:
            q = source->mMainRamRange;
            if (q[0] >= 0x02000000 && q[0] < 0x022c0000 && q[0] + q[1] <= 0x022c0000) {
                range->mUnk_08 = q[1];
                range->mUnk_04 = q[0];
                range->mUnk_00 = range->mUnk_04;
                range->mUnk_0c = 0;
                return;
            }
            OS_Terminate();
            return;
        case 1:
            q = source->mSubRamRange;
            x = q[0];
            n = q[1];
            f1 = 0;
            f2 = 0;
            end = x + n;
            if (x >= 0x02000000 && x < 0x023fe800) {
                if (end > 0x02300000) {
                    if (end < 0x023fe800 && n <= 0x40000) {
                        f2 = 1;
                    } else {
                        f1 = 1;
                    }
                }
            } else if (x >= 0x037f8000 && x < 0x0380f000) {
                if (end <= 0x0380f000) {
                    f2 = 1;
                } else {
                    f1 = 1;
                }
            } else {
                f1 = 1;
            }
            if (f1 == 1) {
                OS_Terminate();
            }
            range->mUnk_08 = q[1];
            range->mUnk_04 = q[0];
            if (f2 == 0) {
                range->mUnk_00 = range->mUnk_04;
            } else {
                range->mUnk_00 = *nextAddress;
                *nextAddress = *nextAddress + range->mUnk_08;
            }
            range->mUnk_0c = 1;
            return;
        case 2:
            range->mUnk_08 = 352;
            range->mUnk_04 = 0x027ffe00;
            range->mUnk_00 = range->mUnk_04;
            range->mUnk_0c = 0;
            return;
    }
}

s32 MBi_MakeBlockInfoTable(DownloadBlockTable *a, DownloadFileEntry *b) {
    u16 *h;
    u8 j;
    u32 sum;
    u8 i;
    MbSegmentInfo *s;
    u16 v;
    h = a->mUnk_0c;
    sum = 0;
    if (b == 0) {
        return 0;
    }
    j = 0;
    do {
        a->mUnk_00[j] = sum;
        sum += b->mUnk_00c[j].mUnk_08;
        j++;
    } while (j < 3);
    h[0] = 0;
    i = 0;
    do {
        s = &b->mUnk_00c[i];
        v = h[i] +
            (u16) _u32_div_f((sum = s->mUnk_08) + GetChildUser_inline(mbc) - 1, mbc->mBlockSizeMax);
        if (IsAbleToLoad(i, s->mUnk_04, sum) == 0) {
            return 0;
        }
        if (i < 2) {
            h[i + 1] = v;
        } else {
            a->mUnk_12 = v;
        }
        i = i + 1;
        i = (u8) i;
    } while (i < 3);
    return 1;
}

s32 MBi_get_blockinfo(Unk0200fbc4B *a, DownloadBlockTable *b, u32 c, DownloadFileEntry *d) {
    s8 i;
    u32 off;
    u32 t;
    MbSegmentInfo *s;

    if (c >= b->mUnk_12) {
        return 0;
    }
    i = 2;
    do {
        if (c >= b->mUnk_0c[i]) {
            break;
        }
        i = i - 1;
    } while (i >= 0);
    if (i < 0) {
        return 0;
    }
    t = c - b->mUnk_0c[i];
    off = t * mbc->mBlockSizeMax;
    s = &d->mUnk_00c[i];
    a->mUnk_04 = s->mUnk_08 - off;
    if (a->mUnk_04 > mbc->mBlockSizeMax) {
        a->mUnk_04 = mbc->mBlockSizeMax;
    }
    a->mUnk_08 = off + b->mUnk_00[i];
    a->mUnk_00 = off + s->mUnk_00;
    a->mUnk_0c = i;
    return 1;
}

s32 MBi_IsAbleToRecv(s32 rangeIndex, u32 address, u32 size) {
    switch (MBi_defaultLoadSegList[rangeIndex]) {
        case 2:
            if (address >= 0x027ffe00 && address + size <= 0x027fff60) {
                return 1;
            }
            break;
        case 0:
            if (address >= 0x02000000 && address + size <= 0x022c0000) {
                return 1;
            }
            break;
        case 1:
            if (address >= 0x022c0000 && address + size <= 0x02300000) {
                return 1;
            }
            if (address >= 0x02000000 && address + size <= 0x02300000) {
                return 1;
            }
            break;
        default:
            return 0;
    }
    return 0;
}

s32 IsAbleToLoad(s32 rangeIndex, u32 address, u32 size) {
    u32 e;

    switch (MBi_defaultLoadSegList[rangeIndex]) {
        case 0:
        case 2:
            return MBi_IsAbleToRecv(rangeIndex, address, size);
        case 1:
            if (address >= 0x02000000 && address < 0x023fe800) {
                e = address + size;
                if (address < 0x02300000) {
                    if (e > 0x02300000) {
                        return 0;
                    }
                }
                if (e <= 0x02300000) {
                    return 1;
                }
                if (e < 0x023fe800) {
                    if (size <= 262144) {
                        return 1;
                    }
                }
                return 0;
            }
            if (address >= 0x037f8000 && address < 0x0380f000) {
                e = address + size;
                if (e <= 0x0380f000) {
                    return 1;
                }
                return 0;
            }
            break;
        default:
            return 0;
    }
    return 0;
}

void MB_CommSetParentStateCallback(void (*a)(s32, s32, s32)) {
    u32 intr;

    intr = OS_DisableInterrupts();
    mbc->mParentCallback = a;
    OS_RestoreInterrupts(intr);
}

u8 *MB_CommGetChildUser(s32 child) {
    u32 intr;

    intr = OS_DisableInterrupts();
    if (mbc != 0) {
        if (IsChildAidValid(child) != 0) {
            MI_CpuCopy8(&mbc->mChildUser[child - 1], mbc->mChildUserBuf, 22);
            OS_RestoreInterrupts(intr);
            return mbc->mChildUserBuf;
        }
    }
    OS_RestoreInterrupts(intr);
    return 0;
}
