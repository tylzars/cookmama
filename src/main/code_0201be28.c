#include "main/code_0201be28.h"
#include "main/code_020187d8.h"
#include "main/code_020194b8.h"
#include "main/code_0201a04c.h"
#include "main/code_0202ae20.h"
#include "main/code_0202bb04.h"

// non-matching: order: 16 words differ (first +0xf0)
void func_0201be28(struct Unk0201be28Y *a0) {
    func_020197fc();
    a0->mUnk_2c = func_0202b024(1, &data_020d34c4, -1, 0, 0);
    func_0202b014(a0->mUnk_2c, 0x80, 0x60, 0x1e);
    func_0202bea8(a0->mUnk_2c, 0);
    a0->mUnk_30 = func_0202b024(1, &data_020d34c4, -1, 1, 0);
    func_0202b014(a0->mUnk_30, 0x80, 0x60, 0x1e);
    func_0202bea8(a0->mUnk_30, 0);
    a0->mUnk_34 = func_0202b024(1, &data_020d34c4, 1, -1, 0);
    func_0202b014(a0->mUnk_34, 0x80, 0x60, 0x3c);
    a0->mUnk_38 = func_0202b024(1, &data_020d34c4, 0, -1, 1);
    func_0202b014(a0->mUnk_38, 0x80, 0x64, 0x3c);
    a0->mUnk_38->mUnk_0c = 0x1080;
    a0->mUnk_38->mUnk_0e = 0x1200;
    a0->mUnk_3c = func_0202b024(1, &data_020d34c4, 4, -1, 0);
    func_0202b014(a0->mUnk_3c, 0x80, 0x60, 0x1d);
    a0->mUnk_3c = func_0202b024(4, data_020d35fc, -1, 5, 0);
    func_0202b014(a0->mUnk_3c, 0x80, 0x60, 2);
    func_0202bea8(a0->mUnk_3c, 0x3000);
    a0->mUnk_40 = func_0202b024(4, data_020d3664, -1, 3, 0x800);
    func_0202b014(a0->mUnk_40, 0x80, 0x60, 0);
    a0->mUnk_44 = func_0202b024(4, data_020d35fc, -1, 1, 0);
    func_0202b014(a0->mUnk_44, 0x80, 0x60, 2);
    func_0202bea8(a0->mUnk_44, 0x3000);
    a0->mUnk_48 = func_0202b024(4, data_020d35fc, -1, 2, 0);
    func_0202b014(a0->mUnk_48, 0x80, 0x60, 1);
    func_0202bea8(a0->mUnk_48, 0);
    a0->mUnk_48->mUnk_1a = 0;
}
