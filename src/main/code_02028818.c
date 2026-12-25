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
    struct TextParams *v5;
    struct Unk02028818X *v2 = &((struct Unk02028818Y *) GetSaveData())->mUnk_ae;
    char *b0[11] = {"0", "1", "2", "3", "4", "5", "6", "7", "8", "9", " "};

    DeleteTextsOfKind(4);
    if (data_020d4ef4 == 0) {
        if (data_020d4ef8 != 0) {
            SetupTextParams(0x2f);
            CreateTextFromTable(0x2f, data_020d5228);
            v3 = func_02027ee8(v1->mUnk_10);
            v4 = func_0201955c(v3);
            SetupTextParams(v4->mUnk_00 + 0x30);
            CreateTextFromTable(v4->mUnk_00 + 0x30, data_020d5228);
            v5 = SetupTextParams(0x32);
            func_02053794(v5->mString + 1, b0[10], 1);
            if (v4->mUnk_00 != 0) {
                v5->mX = 0x2c;
            } else {
                v5->mX = 0x58;
            }
            if (v2->mUnk_02[v3].mUnk_00 > 9) {
                func_02053794(v5->mString + 1, b0[v2->mUnk_02[v3].mUnk_00 / 10], 1);
            }
            func_02053794(v5->mString + 2, b0[v2->mUnk_02[v3].mUnk_00 % 10], 1);
            CreateTextFromTable(0x32, data_020d5228);
        } else {
            SetupTextParams(0x2c);
            CreateTextFromTable(0x2c, data_020d5228);
        }
    } else {
        switch (data_020d4ef8) {
            case 0:
                SetupTextParams(0x27);
                CreateTextFromTable(0x27, data_020d5228);
                break;
            case 1:
                if (GetDownloadState() != 3) {
                    SetupTextParams(0x28);
                    CreateTextFromTable(0x28, data_020d5228);
                } else {
                    SetupTextParams(0x2b);
                    CreateTextFromTable(0x2b, data_020d5228);
                }
                break;
            case 2:
                SetupTextParams(0x29);
                CreateTextFromTable(0x29, data_020d5228);
                break;
        }
    }
}
