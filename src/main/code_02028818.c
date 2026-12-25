#include "main/code_02028818.h"
#include "main/code_020187d8.h"
#include "main/code_020194b8.h"
#include "main/code_0201f1a4.h"
#include "main/code_02027b44.h"
#include "main/code_02027fac.h"
#include "main/code_0202d308.h"
#include "main/code_0202ec14.h"
#include "main/code_0202f8e4.h"
#include "main/code_02053080.h"

u8 data_020d5228[104];

void func_02028818(void) {
    struct Unk020d3328 *v1 = func_020197fc();
    s32 v3;
    struct Unk02019544 *v4;
    struct Unk0202d4f8 *v5;
    struct Unk02028818X *v2 = &((struct Unk02028818Y *) GetSaveData())->mUnk_ae;
    char *b0[11] = {"0", "1", "2", "3", "4", "5", "6", "7", "8", "9", " "};

    func_0202dd68(4);
    if (data_020d4ef4 == 0) {
        if (data_020d4ef8 != 0) {
            func_0201f4a0(0x2f);
            func_0201f4ec(0x2f, data_020d5228);
            v3 = func_02027ee8(v1->mUnk_10);
            v4 = func_0201955c(v3);
            func_0201f4a0(v4->mUnk_00 + 0x30);
            func_0201f4ec(v4->mUnk_00 + 0x30, data_020d5228);
            v5 = func_0201f4a0(0x32);
            func_02053794(v5->mUnk_18 + 1, b0[10], 1);
            if (v4->mUnk_00 != 0) {
                v5->mUnk_04 = 0x2c;
            } else {
                v5->mUnk_04 = 0x58;
            }
            if (v2->mUnk_02[v3].mUnk_00 > 9) {
                func_02053794(v5->mUnk_18 + 1, b0[v2->mUnk_02[v3].mUnk_00 / 10], 1);
            }
            func_02053794(v5->mUnk_18 + 2, b0[v2->mUnk_02[v3].mUnk_00 % 10], 1);
            func_0201f4ec(0x32, data_020d5228);
        } else {
            func_0201f4a0(0x2c);
            func_0201f4ec(0x2c, data_020d5228);
        }
    } else {
        switch (data_020d4ef8) {
            case 0:
                func_0201f4a0(0x27);
                func_0201f4ec(0x27, data_020d5228);
                break;
            case 1:
                if (GetDownloadState() != 3) {
                    func_0201f4a0(0x28);
                    func_0201f4ec(0x28, data_020d5228);
                } else {
                    func_0201f4a0(0x2b);
                    func_0201f4ec(0x2b, data_020d5228);
                }
                break;
            case 2:
                func_0201f4a0(0x29);
                func_0201f4ec(0x29, data_020d5228);
                break;
        }
    }
}
