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
    struct Unk0202d4f8 *v1;

    func_020197fc();
    func_0202dd68(3);
    v1 = func_0201f4a0(0x23);
    func_020537ac(v1->mUnk_18, data_020aed70);
    func_020537b8(v1->mUnk_18, (char *) func_02019684(data_020d457c, data_020d45a4));
    func_0201f4ec(0x23, data_020d4ac4);
}

void func_02023dac(void) {
    struct Unk0202d4f8 *v1;

    func_020197fc();
    func_0202dd68(3);
    func_0201f4a0(0x35);
    func_0201f4ec(0x35, data_020d4ac4);
    func_0201f4a0(0x37);
    func_0201f4ec(0x37, data_020d4ac4);
    v1 = func_0201f4a0(0x36);
    func_020537ac(v1->mUnk_18, func_02019758(func_02018f0c())->mUnk_04);
    func_0201f4ec(0x36, data_020d4ac4);
}

void func_02023ab0(void) {
    struct Unk020d3328 *v1;
    s32 v2;
    s32 v3;
    struct Unk020a7358 *v4;
    struct Unk0202d4f8 *v5;
    struct Unk020a7358 *v6;
    struct Unk0202d4f8 *v7;
    struct Unk0202d4f8 *v8;
    struct Unk0202d4f8 *v9;

    v1 = func_020197fc();
    func_0202dd68(4);
    if (func_02018f0c() != 0) {
        if (func_020194b8() == 0x4c) {
            func_0202ec14(0x14);
            func_0201f4a0(0x38);
            func_0201f4ec(0x38, data_020d4bfc);
            return;
        }
        func_0201f4a0(0x34);
        func_0201f4ec(0x34, data_020d4bfc);
        return;
    }
    v2 = data_020d45a4;
    if (v2 == 0) {
        if (v1->mUnk_16 == 3) {
            v3 = data_020d457c;
            if (v3 != 0) {
                v4 = func_02019758(v3);
                v5 = func_0201f4a0(0x1d);
                v5->mUnk_18 = v4->mUnk_08;
                func_0201f4ec(0x1d, data_020d4bfc);
                if (func_02053788(v5->mUnk_18, data_020aed60)) {
                    func_0201f4a0(0x1f);
                    func_0201f4ec(0x1f, data_020d4bfc);
                    return;
                }
                func_0201f4a0(0x1e);
                func_0201f4ec(0x1e, data_020d4bfc);
                return;
            }
            func_0201f4a0(0x19);
            func_0201f4ec(0x19, data_020d4bfc);
            return;
        }
        func_0201f4a0(0x19);
        func_0201f4ec(0x19, data_020d4bfc);
        return;
    }
    if (data_020d4598 != 0) {
        func_0201f4a0(0x24);
        func_0201f4ec(0x24, data_020d4bfc);
        return;
    }
    v6 = func_02019758(v2);
    if (v1->mUnk_16 == 3) {
        if (data_020d457c != 0) {
            v7 = func_0201f4a0(0x20);
            v7->mUnk_18 = v6->mUnk_08;
            func_0201f4ec(0x20, data_020d4bfc);
            if (func_02053788(v7->mUnk_18, data_020aed64)) {
                func_0201f4a0(0x22);
                func_0201f4ec(0x22, data_020d4bfc);
                return;
            }
            func_0201f4a0(0x21);
            func_0201f4ec(0x21, data_020d4bfc);
            return;
        }
        v8 = func_0201f4a0(0x1a);
        v8->mUnk_18 = v6->mUnk_08;
        func_0201f4ec(0x1a, data_020d4bfc);
        if (func_02053788(v8->mUnk_18, data_020aed68)) {
            func_0201f4a0(0x1c);
            func_0201f4ec(0x1c, data_020d4bfc);
            return;
        }
        func_0201f4a0(0x1b);
        func_0201f4ec(0x1b, data_020d4bfc);
        return;
    }
    v9 = func_0201f4a0(0x1a);
    v9->mUnk_18 = v6->mUnk_08;
    func_0201f4ec(0x1a, data_020d4bfc);
    if (func_02053788(v9->mUnk_18, data_020aed6c)) {
        func_0201f4a0(0x1c);
        func_0201f4ec(0x1c, data_020d4bfc);
        return;
    }
    func_0201f4a0(0x1b);
    func_0201f4ec(0x1b, data_020d4bfc);
}
