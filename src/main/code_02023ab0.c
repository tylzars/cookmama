#include "main/code_02023ab0.h"
#include "main/code_020187d8.h"
#include "main/code_020194b8.h"
#include "main/code_0201f1a4.h"
#include "main/code_020222d8.h"
#include "main/code_020232a0.h"
#include "main/code_0202d308.h"
#include "main/code_0202ec14.h"
#include "main/code_02053080.h"

char data_020aed60[4] = "$";
char data_020aed64[4] = "$";
char data_020aed68[4] = "$";
char data_020aed6c[4] = "$";
char data_020aed70[4] = "%";
u8 data_020d4ac4[104];
u8 data_020d4bfc[104];

void func_02023e1c(void) {
    struct TextParams *v1;

    func_020197fc();
    DeleteTextsOfKind(3);
    v1 = SetupTextParams(0x23);
    func_020537ac(v1->mString, data_020aed70);
    func_020537b8(v1->mString, func_02019684(data_020d457c, data_020d45a4));
    CreateTextFromTable(0x23, data_020d4ac4);
}

void func_02023dac(void) {
    struct TextParams *v1;

    func_020197fc();
    DeleteTextsOfKind(3);
    SetupTextParams(0x35);
    CreateTextFromTable(0x35, data_020d4ac4);
    SetupTextParams(0x37);
    CreateTextFromTable(0x37, data_020d4ac4);
    v1 = SetupTextParams(0x36);
    func_020537ac(v1->mString, func_02019758(func_02018f0c())->mUnk_04);
    CreateTextFromTable(0x36, data_020d4ac4);
}

void func_02023ab0(void) {
    struct Unk020d3328 *v1;
    s32 v2;
    s32 v3;
    struct Unk020a7358 *v4;
    struct TextParams *v5;
    struct Unk020a7358 *v6;
    struct TextParams *v7;
    struct TextParams *v8;
    struct TextParams *v9;

    v1 = func_020197fc();
    DeleteTextsOfKind(4);
    if (func_02018f0c() != 0) {
        if (func_020194b8() == 0x4c) {
            PlaySoundEffect(0x14);
            SetupTextParams(0x38);
            CreateTextFromTable(0x38, data_020d4bfc);
            return;
        }
        SetupTextParams(0x34);
        CreateTextFromTable(0x34, data_020d4bfc);
        return;
    }
    v2 = data_020d45a4;
    if (v2 == 0) {
        if (v1->mUnk_16 == 3) {
            v3 = data_020d457c;
            if (v3 != 0) {
                v4 = func_02019758(v3);
                v5 = SetupTextParams(0x1d);
                v5->mString = v4->mUnk_08;
                CreateTextFromTable(0x1d, data_020d4bfc);
                if (func_02053788(v5->mString, data_020aed60)) {
                    SetupTextParams(0x1f);
                    CreateTextFromTable(0x1f, data_020d4bfc);
                    return;
                }
                SetupTextParams(0x1e);
                CreateTextFromTable(0x1e, data_020d4bfc);
                return;
            }
            SetupTextParams(0x19);
            CreateTextFromTable(0x19, data_020d4bfc);
            return;
        }
        SetupTextParams(0x19);
        CreateTextFromTable(0x19, data_020d4bfc);
        return;
    }
    if (data_020d4598 != 0) {
        SetupTextParams(0x24);
        CreateTextFromTable(0x24, data_020d4bfc);
        return;
    }
    v6 = func_02019758(v2);
    if (v1->mUnk_16 == 3) {
        if (data_020d457c != 0) {
            v7 = SetupTextParams(0x20);
            v7->mString = v6->mUnk_08;
            CreateTextFromTable(0x20, data_020d4bfc);
            if (func_02053788(v7->mString, data_020aed64)) {
                SetupTextParams(0x22);
                CreateTextFromTable(0x22, data_020d4bfc);
                return;
            }
            SetupTextParams(0x21);
            CreateTextFromTable(0x21, data_020d4bfc);
            return;
        }
        v8 = SetupTextParams(0x1a);
        v8->mString = v6->mUnk_08;
        CreateTextFromTable(0x1a, data_020d4bfc);
        if (func_02053788(v8->mString, data_020aed68)) {
            SetupTextParams(0x1c);
            CreateTextFromTable(0x1c, data_020d4bfc);
            return;
        }
        SetupTextParams(0x1b);
        CreateTextFromTable(0x1b, data_020d4bfc);
        return;
    }
    v9 = SetupTextParams(0x1a);
    v9->mString = v6->mUnk_08;
    CreateTextFromTable(0x1a, data_020d4bfc);
    if (func_02053788(v9->mString, data_020aed6c)) {
        SetupTextParams(0x1c);
        CreateTextFromTable(0x1c, data_020d4bfc);
        return;
    }
    SetupTextParams(0x1b);
    CreateTextFromTable(0x1b, data_020d4bfc);
}
