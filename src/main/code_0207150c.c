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

s32 func_020716e8(void) {
    s32 v1;
    u8 b4[28];
    u8 b32[28];

    *(struct Unk020716e8Z *) ((u8 *) b4) = *(struct Unk020716e8Z *) ((u8 *) data_02084b4c);
    func_0202c490();
    func_0202c3c4();
    func_0202e4c4((void *) ((s32) b4), 0);
    func_0202e4c4((void *) ((s32) b32), 0);
    func_02038554();
    func_0202e404(0, 1, 5, 4, (void *) ((s32) data_020bff0c));
    *(volatile s32 *) 0x4000000 = (*(volatile s32 *) 0x4000000 & ~0x1f00) | 0x1d00;
    v1 = reg_GX_POWCNT & ~0x8000;
    reg_GX_POWCNT = v1;
    return v1;
}

void func_0207150c(void) {
    struct Unk02084b84 b0;

    b0 = data_02084b84;
    if (data_02113b5c->mUnk_00 == 1) {
        b0.mUnk_00[0].mUnk_00.mUnk_08[0x16] = 0x34;
        b0.mUnk_00[0].mUnk_00.mUnk_0c[0x16] = 0x34;
        b0.mUnk_00[0].mUnk_00.mUnk_10[0x16] = 0x34;
        b0.mUnk_00[0].mUnk_00.mUnk_14[0x16] = 0x34;
    } else {
        b0.mUnk_00[0].mUnk_00.mUnk_08[0x16] = 0x30;
        b0.mUnk_00[0].mUnk_00.mUnk_0c[0x16] = 0x30;
        b0.mUnk_00[0].mUnk_00.mUnk_10[0x16] = 0x30;
        b0.mUnk_00[0].mUnk_00.mUnk_14[0x16] = 0x30;
    }
    OS_SPrintf((char *) (b0.mUnk_00[1].mUnk_00.mUnk_08 + 0x15), (char *) data_020bfeb8, data_02113b5c->mUnk_04);
    OS_SPrintf((char *) (b0.mUnk_00[1].mUnk_00.mUnk_0c + 0x15), (char *) data_020bfec4, data_02113b5c->mUnk_04);
    OS_SPrintf((char *) (b0.mUnk_00[1].mUnk_00.mUnk_10 + 0x15), (char *) data_020bfed0, data_02113b5c->mUnk_04);
    OS_SPrintf((char *) (b0.mUnk_00[1].mUnk_00.mUnk_14 + 0x15), (char *) data_020bfedc, data_02113b5c->mUnk_04);
    OS_SPrintf((char *) (b0.mUnk_00[2].mUnk_00.mUnk_04 + 0x16), (char *) data_020bfee8, data_02113b5c->mUnk_04);
    OS_SPrintf((char *) (b0.mUnk_00[2].mUnk_00.mUnk_0c + 0x16), (char *) data_020bfef4, data_02113b5c->mUnk_04);
    OS_SPrintf((char *) (b0.mUnk_00[2].mUnk_00.mUnk_14 + 0x16), (char *) data_020bff00, data_02113b5c->mUnk_04);
    func_0202e0b8(&b0.mUnk_00[0], &data_02113b6c);
    func_0202e0b8(&b0.mUnk_00[1], (struct Unk020d34c4 *) data_02113bd4);
    func_0202e0b8(&b0.mUnk_00[2], &data_02113c3c);
    func_0202e0b8(&b0.mUnk_00[3], &data_02113d0c);
    func_020383bc(0);
    func_0206ea34(2, (struct Unk020d34c4 *) data_02113ca4);
    func_0206ea34(1, (struct Unk020d34c4 *) data_02113d74);
}
