#include "main/code_0207150c.h"
#include "code_02003d08.h"
#include "main/code_02000b44.h"
#include "main/code_020194b8.h"
#include "main/code_0201c690.h"
#include "main/code_0202bb04.h"
#include "main/code_0202dfd8.h"
#include "main/code_02037b8c.h"
#include "main/code_0206e6a4.h"
#include "main/code_0206fccc.h"
#include "main/code_02070850.h"
#include "registers.h"

char data_020bfeb8[12] = "%02d.NCBR";
char data_020bfec4[12] = "%02d.NCER";
char data_020bfed0[12] = "%02d.NANR";
char data_020bfedc[12] = "%02d.NCLR";
char data_020bfee8[12] = "%02d.NCGR";
char data_020bfef4[12] = "%02d.NCER";
char data_020bff00[12] = "%02d.NCLR";
u8 data_020bff0c[32] = "data/com/bg/MG_bg02_a00b.NCLR";

s32 func_020716e8(void) {
    s32 v1;
    struct Unk02019338 b4[2] = {
        {{3, "data/com/bg/MG_bg02_a00a.NCGR", "data/com/bg/MG_bg02_a00a.NCLR", "data/com/bg/MG_bg02_a00a.NSCR"},
         0,
         0,
         1},
        {{2, "data/com/bg/MG_bg02_a00b.NCGR", 0, "data/com/bg/MG_bg02_a00b.NSCR"}, 0, 2, 4}};

    func_0202c490();
    func_0202c3c4();
    func_0202e4c4(&b4[0], 0);
    func_0202e4c4(&b4[1], 0);
    func_02038554();
    func_0202e404(0, 1, 5, 4, data_020bff0c);
    reg_GX_DISPCNT = (reg_GX_DISPCNT & ~0x1f00) | 0x1d00;
    v1 = reg_GX_POWCNT & ~0x8000;
    reg_GX_POWCNT = v1;
    return v1;
}

void func_0207150c(void) {
    struct Unk020226d0 b0[4] = {
        {{0, 0, "data/com/obj/MG_a_ksp00*.NCBR", "data/com/obj/MG_a_ksp00.NCER", "data/com/obj/MG_a_ksp00.NANR",
          "data/com/obj/MG_a_ksp00.NCLR"}},
        {{0, 0, "data/yama/sp/MG003_sp10.NCBR", "data/yama/sp/MG003_sp10.NCER", "data/yama/sp/MG003_sp10.NANR",
          "data/yama/sp/MG003_sp10.NCLR"}},
        {{2, "data/yama/obj/MG003_up10.NCGR", 0, "data/yama/obj/MG003_up10.NCER", 0, "data/yama/obj/MG003_up10.NCLR"}},
        {{0, 0, "data/com/obj/MG_b_ksp00.NCBR", "data/com/obj/MG_b_ksp00.NCER", 0, "data/com/obj/MG_b_ksp00.NCLR"}}};

    if (data_02113b5c->mUnk_00 == 1) {
        b0[0].mUnk_00.mUnk_08[0x16] = 0x34;
        b0[0].mUnk_00.mUnk_0c[0x16] = 0x34;
        b0[0].mUnk_00.mUnk_10[0x16] = 0x34;
        b0[0].mUnk_00.mUnk_14[0x16] = 0x34;
    } else {
        b0[0].mUnk_00.mUnk_08[0x16] = 0x30;
        b0[0].mUnk_00.mUnk_0c[0x16] = 0x30;
        b0[0].mUnk_00.mUnk_10[0x16] = 0x30;
        b0[0].mUnk_00.mUnk_14[0x16] = 0x30;
    }
    OS_SPrintf((char *) (b0[1].mUnk_00.mUnk_08 + 0x15), data_020bfeb8, data_02113b5c->mUnk_04);
    OS_SPrintf((char *) (b0[1].mUnk_00.mUnk_0c + 0x15), data_020bfec4, data_02113b5c->mUnk_04);
    OS_SPrintf((char *) (b0[1].mUnk_00.mUnk_10 + 0x15), data_020bfed0, data_02113b5c->mUnk_04);
    OS_SPrintf((char *) (b0[1].mUnk_00.mUnk_14 + 0x15), data_020bfedc, data_02113b5c->mUnk_04);
    OS_SPrintf((char *) (b0[2].mUnk_00.mUnk_04 + 0x16), data_020bfee8, data_02113b5c->mUnk_04);
    OS_SPrintf((char *) (b0[2].mUnk_00.mUnk_0c + 0x16), data_020bfef4, data_02113b5c->mUnk_04);
    OS_SPrintf((char *) (b0[2].mUnk_00.mUnk_14 + 0x16), data_020bff00, data_02113b5c->mUnk_04);
    func_0202e0b8(&b0[0], &data_02113b6c);
    func_0202e0b8(&b0[1], &data_02113bd4);
    func_0202e0b8(&b0[2], &data_02113c3c);
    func_0202e0b8(&b0[3], &data_02113d0c);
    func_020383bc(0);
    func_0206ea34(2, (struct Unk020d34c4 *) data_02113ca4);
    func_0206ea34(1, (struct Unk020d34c4 *) data_02113d74);
}
