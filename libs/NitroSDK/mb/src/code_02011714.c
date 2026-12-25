#include "code_02011714.h"
#include "code_020082e8.h"
#include "code_020084c8.h"
#include "code_02004850.h"
#include "code_02008ea4.h"
#include "code_020091a8.h"
#include "code_020097ac.h"
#include "code_020098f8.h"
#include "code_02009990.h"
#include "code_0200c800.h"
#include "code_02011324.h"
#include "multiboot_communication.h"
#include "code_02014594.h"
#include "console_type_detection.h"
#include "main/code_02000a58.h"

const struct Unk02011714Y data_02080ab4[3] = {
    {0x4000, 0x1000},
    {0x7000, 0x1000},
    {0, 0},
};

const struct Unk02011714Y *data_02084eac = data_02080ab4;
char data_02084eb0[4] = "rom";

s32 MB_GetSegmentLength(FSFile *file) {
    RomHeaderStart *v1;
    s32 v2;
    s32 v3;
    RomHeaderStart b0;

    v1 = 0;
    v2 = 0;
    if (file) {
        v3 = file->mPosition - file->mProp.p.mUnk_04;
        if (FS_ReadFile(file, &b0, sizeof(b0)) >= sizeof(b0)) {
            v1 = &b0;
        }
        FS_SeekFile(file, v3, 0);
    } else {
        v1 = &SYSTEM_WORK_PTR->mRomHeader.mHead;
    }
    if (v1 && (u32) (v2 = v1->mMainSize + 0x268 + v1->mSubSize) < 0x10000) {
        v2 = 0x10000;
    }
    return v2;
}

s32 MB_ReadSegment(FSFile *a0, void *a1, u32 a2) {
    CARDRomHeader *v1 = a1;
    s32 v2 = 0;
    u32 v4;
    u8 *v3;
    MBiCacheList *v5;
    struct Unk02011714X *v6;
    s32 v7;
    s32 v8;
    s32 v9;
    s32 v10;
    s32 v11;
    const s8 *v12;
    const struct Unk02011714Y *v13;
    CARDRomHeader *v14;
    u8 *v15;
    MBiSegmentHeaderInfo b16;
    FSFile b32;

    if (a2 >= 0x164) {
        v3 = a1;
        v4 = a2;
        v7 = 0;
        v5 = 0;
        v6 = 0;
        v3 += 0x160;
        v4 -= 0x160;
        if (a0) {
            v8 = a0->mPosition - a0->mProp.p.mUnk_04;
            if (FS_ReadFile(a0, v1, 0x160) < 0x160) {
                v4 = 0;
            }
            v9 = v1->mRomSize;
            if (v9 == 0) {
                v9 = 0x1000000;
            }
        } else {
            v14 = &SYSTEM_WORK_PTR->mRomHeader;
            v9 = v14->mRomSize;
            if (v9 == 0) {
                v9 = 0x1000000;
            }
            v7 = 1;
            FS_InitFile((FSFile *) &b32);
            FS_OpenFileDirect((FSFile *) &b32, FS_FindArchive(data_02084eb0, 3), 0, v9 + 0x88, -1);
            a0 = &b32;
            v8 = b32.mPosition - b32.mProp.w.mUnk_04;
            MI_CpuCopy8(v14, v1, 0x160);
            v1->mRomCtrl |= 0x406000;
        }
        if (v4 < 0x88) {
            v4 = 0;
        } else {
            FS_SeekFile(a0, v8 + v9, 0);
            FS_ReadFile(a0, v3, 0x88);
            v3 += 0x88;
            v4 -= 0x88;
        }
        if (v4 >= 0x70) {
            v5 = (MBiCacheList *) v3;
            MBi_InitCache(v5);
            v3 += 0x70;
            v4 -= 0x70;
            MBi_AttachCacheBuffer(v5, 0, 0x160, (u8 *) v1, 3);
            v12 = (const s8 *) a0->mArc;
            for (v10 = 0; v10 < 3 && v12[v10] != 0; v10++) {
            }
            MI_CpuCopy8(v12, v5->mUnk_10, v10);
            v5->mUnk_14 = v10;
        } else {
            v4 = 0;
        }
        if (v4 < 0x10) {
            v4 = 0;
        } else {
            v6 = (struct Unk02011714X *) v3;
            v6->mUnk_00 = 0;
            v6->mUnk_04 = v1->mHead.mMainRomOffset + (v8 + a0->mProp.p.mUnk_04);
            v6->mUnk_08 = v1->mHead.mSubRomOffset + (v8 + a0->mProp.p.mUnk_04);
            v3 += 0x10;
            v4 -= 0x10;
        }
        if (v4 >= (u32) (v1->mHead.mMainSize + v1->mHead.mSubSize)) {
            v10 = a0->mProp.p.mUnk_04;
            FS_SeekFile(a0, v6->mUnk_04 - v10, 0);
            FS_ReadFile(a0, v3, v1->mHead.mMainSize);
            MBi_AttachCacheBuffer(v5, v6->mUnk_04, v1->mHead.mMainSize, v3, 3);
            v3 += v1->mHead.mMainSize;
            FS_SeekFile(a0, v6->mUnk_08 - v10, 0);
            FS_ReadFile(a0, v3, v1->mHead.mSubSize);
            MBi_AttachCacheBuffer(v5, v6->mUnk_08, v1->mHead.mSubSize, v3, 3);
            v2 = 1;
        } else if (v4 >= 0xcc00) {
            v10 = a0->mProp.p.mUnk_04;
            v11 = v6->mUnk_04;
            FS_SeekFile(a0, v11 - v10, 0);
            FS_ReadFile(a0, v3, 0x4400);
            MBi_AttachCacheBuffer(v5, v11, 0x4400, v3, 3);
            FS_SeekFile(a0, v11 + 0x4400 - v10, 0);
            FS_ReadFile(a0, v3 + 0x4400, 0x4400);
            MBi_AttachCacheBuffer(v5, v11 + 0x4400, 0x4400, v3 + 0x4400, 2);
            FS_SeekFile(a0, v11 + 0x8800 - v10, 0);
            FS_ReadFile(a0, v3 + 0x8800, 0x4400);
            MBi_AttachCacheBuffer(v5, v11 + 0x8800, 0x4400, v3 + 0x8800, 2);
            v2 = 1;
        }
        FS_SeekFile(a0, v8, 0);
        if (v7 != 0) {
            FS_CloseFile(&b32);
            if (v2 != 0) {
                v13 = data_02084eac;
                b16.mRomSrc = v1->mHead.mMainRomOffset;
                b16.mMemSrc = (u8 *) (v1->mHead.mMainRamAddress - v1->mHead.mMainRomOffset);
                b16.mMemDst = (u8 *) ((s32) v5->mList[1].mPtr - v1->mHead.mMainRomOffset);
                b16.mLen = a2;
                MBi_ReadSegmentHeader(&b16, 0x4000, 0x8000, 1);
                for (; v13->mUnk_04 != 0; v13++) {
                    MBi_ReadSegmentHeader(&b16, v13->mUnk_00, v13->mUnk_00 + *(s32 *) &v13->mUnk_04, 0);
                }
                v15 = v5->mList[1].mPtr;
                v15 += (s32) AutoloadCallback - v1->mHead.mMainRamAddress;
                *(u32 *) v15 = 0xe12fff1e;
            }
        }
        if (v2 != 0) {
            DC_FlushRange(v1, a2);
        }
    }
    return v2;
}
