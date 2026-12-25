#include "code_020740f4.h"
#include "code_02008ea4.h"
#include "code_020097ac.h"
#include "code_02009990.h"
#include "code_020740bc.h"
#include "code_020751ac.h"
#include "code_02075720.h"
#include "main/code_0202ec14.h"

struct Unk02100c04 *sCurrent;

NNSSndArc *func_02074448(void) {
    return (NNSSndArc *) sCurrent;
}

NNSSndArcSeqInfo *func_020743e4(s32 a0) {
    struct Unk02100c04 *v1;
    struct Unk020741f0B *v2;
    s32 v3;
    struct Unk020743e4Z *v4;
    s32 v5;
    struct Unk020741f0B *v6;
    NNSSndArcSeqInfo *v7;

    v1 = sCurrent;
    v2 = v1->mUnk_8c;
    v3 = v2->mUnk_08;
    if (v3 == 0) {
        v4 = 0;
    } else {
        v4 = (struct Unk020743e4Z *) ((u8 *) v2 + v3);
    }
    if (!v4) {
        return 0;
    }
    if (a0 < 0) {
        return 0;
    }
    if ((u32) a0 >= v4->mUnk_00) {
        return 0;
    }
    v5 = v4->mUnk_04[a0];
    v6 = v1->mUnk_8c;
    if (v5 == 0) {
        v7 = 0;
    } else {
        v7 = (NNSSndArcSeqInfo *) ((u8 *) v6 + v5);
    }
    return v7;
}

NNSSndArcSeqArcInfo *func_02074380(s32 a0) {
    struct Unk02100c04 *v1;
    struct Unk020741f0B *v2;
    s32 v3;
    struct Unk02074380Z *v4;
    s32 v5;
    struct Unk020741f0B *v6;
    NNSSndArcSeqArcInfo *v7;

    v1 = sCurrent;
    v2 = v1->mUnk_8c;
    v3 = v2->mUnk_0c;
    if (v3 == 0) {
        v4 = 0;
    } else {
        v4 = (struct Unk02074380Z *) ((u8 *) v2 + v3);
    }
    if (!v4) {
        return 0;
    }
    if (a0 < 0) {
        return 0;
    }
    if ((u32) a0 >= v4->mUnk_00) {
        return 0;
    }
    v5 = v4->mUnk_04[a0];
    v6 = v1->mUnk_8c;
    if (v5 == 0) {
        v7 = 0;
    } else {
        v7 = (NNSSndArcSeqArcInfo *) ((u8 *) v6 + v5);
    }
    return v7;
}

NNSSndArcBankInfo *func_0207431c(s32 a0) {
    struct Unk02100c04 *v1;
    struct Unk020741f0B *v2;
    s32 v3;
    struct Unk0207431cZ *v4;
    s32 v5;
    struct Unk020741f0B *v6;
    NNSSndArcBankInfo *v7;

    v1 = sCurrent;
    v2 = v1->mUnk_8c;
    v3 = v2->mUnk_10;
    if (v3 == 0) {
        v4 = 0;
    } else {
        v4 = (struct Unk0207431cZ *) ((u8 *) v2 + v3);
    }
    if (!v4) {
        return 0;
    }
    if (a0 < 0) {
        return 0;
    }
    if ((u32) a0 >= v4->mUnk_00) {
        return 0;
    }
    v5 = v4->mUnk_04[a0];
    v6 = v1->mUnk_8c;
    if (v5 == 0) {
        v7 = 0;
    } else {
        v7 = (NNSSndArcBankInfo *) ((u8 *) v6 + v5);
    }
    return v7;
}

NNSSndArcWaveArcInfo *func_020742b8(s32 a0) {
    struct Unk02100c04 *v1;
    struct Unk020741f0B *v2;
    s32 v3;
    struct Unk020742b8Z *v4;
    s32 v5;
    struct Unk020741f0B *v6;
    NNSSndArcWaveArcInfo *v7;

    v1 = sCurrent;
    v2 = v1->mUnk_8c;
    v3 = v2->mUnk_14;
    if (v3 == 0) {
        v4 = 0;
    } else {
        v4 = (struct Unk020742b8Z *) ((u8 *) v2 + v3);
    }
    if (!v4) {
        return 0;
    }
    if (a0 < 0) {
        return 0;
    }
    if ((u32) a0 >= v4->mUnk_00) {
        return 0;
    }
    v5 = v4->mUnk_04[a0];
    v6 = v1->mUnk_8c;
    if (v5 == 0) {
        v7 = 0;
    } else {
        v7 = (NNSSndArcWaveArcInfo *) ((u8 *) v6 + v5);
    }
    return v7;
}

NNSSndArcPlayerInfo *func_02074254(s32 a0) {
    struct Unk02100c04 *v1;
    struct Unk020741f0B *v2;
    s32 v3;
    struct Unk02074254Z *v4;
    s32 v5;
    struct Unk020741f0B *v6;
    NNSSndArcPlayerInfo *v7;

    v1 = sCurrent;
    v2 = v1->mUnk_8c;
    v3 = v2->mUnk_18;
    if (v3 == 0) {
        v4 = 0;
    } else {
        v4 = (struct Unk02074254Z *) ((u8 *) v2 + v3);
    }
    if (!v4) {
        return 0;
    }
    if (a0 < 0) {
        return 0;
    }
    if ((u32) a0 >= v4->mUnk_00) {
        return 0;
    }
    v5 = v4->mUnk_04[a0];
    v6 = v1->mUnk_8c;
    if (v5 == 0) {
        v7 = 0;
    } else {
        v7 = (NNSSndArcPlayerInfo *) ((u8 *) v6 + v5);
    }
    return v7;
}

NNSSndArcGroupInfo *func_020741f0(s32 a0) {
    struct Unk02100c04 *v1;
    struct Unk020741f0B *v2;
    s32 v3;
    struct Unk020741f0Z *v4;
    s32 v5;
    struct Unk020741f0B *v6;
    NNSSndArcGroupInfo *v7;

    v1 = sCurrent;
    v2 = v1->mUnk_8c;
    v3 = v2->mUnk_1c;
    if (v3 == 0) {
        v4 = 0;
    } else {
        v4 = (struct Unk020741f0Z *) ((u8 *) v2 + v3);
    }
    if (!v4) {
        return 0;
    }
    if (a0 < 0) {
        return 0;
    }
    if ((u32) a0 >= v4->mUnk_00) {
        return 0;
    }
    v5 = v4->mUnk_04[a0];
    v6 = v1->mUnk_8c;
    if (v5 == 0) {
        v7 = 0;
    } else {
        v7 = (NNSSndArcGroupInfo *) ((u8 *) v6 + v5);
    }
    return v7;
}

u32 func_020741c8(u32 a0) {
    struct Unk02074144Y *v1;

    v1 = sCurrent->mUnk_84;
    return a0 >= v1->mUnk_08 ? 0 : v1->mUnk_0c[a0].mUnk_04;
}

s32 func_02074144(u32 a0, void *a1, u32 a2, u32 a3) {
    u32 v1;
    struct Unk02100c04 *v2;
    struct Unk02074144Y *v3;
    struct Unk02074144Z *v4;
    u32 v5;

    v1 = a2;
    v2 = sCurrent;
    v3 = v2->mUnk_84;
    if (a0 >= v3->mUnk_08) {
        return -1;
    }
    v4 = &v3->mUnk_0c[a0];
    v5 = v4->mUnk_04 - a3;
    if (v1 > v5) {
        v1 = v5;
    }
    if (func_020097ac(&v2->mUnk_34, v4->mUnk_00 + a3, 0) == 0) {
        return -1;
    }
    return func_02009818(&v2->mUnk_34, a1, v1);
}

void *func_0207411c(u32 a0) {
    struct Unk02074144Y *v1;

    v1 = sCurrent->mUnk_84;
    return a0 >= v1->mUnk_08 ? 0 : v1->mUnk_0c[a0].mUnk_08;
}

void func_02074100(u32 a0, void *a1) {
    sCurrent->mUnk_84->mUnk_0c[a0].mUnk_08 = a1;
}

void func_020740f4(s32 a0, s32 a1, struct Unk020740f4 *a2) {
    a2->mUnk_8c = 0;
}
