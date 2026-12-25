#include "code_0207755c.h"
#include "code_020775bc.h"
#include "main/code_0202bb04.h"
#include "sprite_animation_control.h"

void func_0207755c(NNSG2dCellAnimation *a0) {
    struct Unk0207755cZ *v1;
    struct Unk0207755cZ *v2;

    if (((((struct Unk0207755cY *) a0)->mUnk_10 > 0) ^ ((struct Unk0207755cY *) a0)->mUnk_04) != 0) {
        v1 = ((struct Unk0207755cY *) a0)->mUnk_18;
        ((struct Unk0207755cY *) a0)->mUnk_00 = v1->mUnk_0c + (v1->mUnk_02 << 3);
    } else {
        v2 = ((struct Unk0207755cY *) a0)->mUnk_18;
        ((struct Unk0207755cY *) a0)->mUnk_00 = v2->mUnk_0c + (v2->mUnk_00 << 3) - 8;
    }
    ((struct Unk0207755cY *) a0)->mUnk_0c = 0;
    NNS_G2dTickAnimCtrl((NNSG2dCellAnimation *) ((struct Unk0207755cY *) a0), 0);
}
