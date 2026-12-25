#include "main/code_0201b118.h"
#include "main/code_020187d8.h"
#include "main/code_020194b8.h"
#include "main/code_0201a04c.h"
#include "main/code_0201aac4.h"
#include "main/code_0201f1a4.h"
#include "main/code_0202d308.h"
#include "main/code_02053080.h"

char data_020a9834[4] = {0x25, 0, 0, 0};

void func_0201b174(void) {
    struct Unk020d3328 *v1;
    struct Unk0202d4f8 *v2;

    v1 = func_020197fc();
    if (v1->mUnk_16 == 3) {
        v2 = func_0201f4a0(7);
        func_020537ac(v2->mUnk_18, data_020a9834);
        func_020537b8(v2->mUnk_18, (char *) func_02019684(v1->mUnk_04, v1->mUnk_08));
        func_0201f4ec(7, data_020d3734);
        return;
    }
    func_0201f4a0(4)->mUnk_18 = v1->mUnk_24->mUnk_04;
    func_0201f4ec(4, data_020d3734);
}

void func_0201b118(void) {
    struct Unk020d3328 *v1;

    v1 = func_020197fc();
    func_0202dd68(3);
    func_0201f4a0(5)->mUnk_18 = v1->mUnk_28->mUnk_10;
    func_0201f4ec(5, data_020d3594);
    func_0201f4a0(6)->mUnk_18 = v1->mUnk_28->mUnk_14;
    func_0201f4ec(6, data_020d3594);
}
