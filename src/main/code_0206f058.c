#include "main/code_0206f058.h"
#include "code_020015b0.h"
#include "code_020084c8.h"
#include "main/code_02000b44.h"
#include "main/code_020166d8.h"
#include "main/code_020187d8.h"
#include "main/code_020194b8.h"
#include "main/code_0201a04c.h"
#include "main/code_0201c690.h"
#include "main/code_0201d884.h"
#include "main/code_02020c84.h"
#include "main/code_0202ae20.h"
#include "main/code_0202bb04.h"
#include "main/code_0202d308.h"
#include "main/code_0202dfd8.h"
#include "main/code_0202ec14.h"
#include "main/code_02037b8c.h"
#include "main/code_0205b34c.h"
#include "main/code_0206c3d4.h"
#include "main/code_0206da6c.h"
#include "main/code_0206e6a4.h"
#include "registers.h"

struct Unk020d34c4 data_02113a8c;

u8 data_020bf374[32] = "data/com/bg/MG_bg01_b00b.NCLR";
struct Unk020d34c4 data_02113a24;
struct Unk020d34c4 data_02113af4[1];

void func_0206fc90(void) {
    struct Unk0202f834Z *v1;
    void (*v2)();

    v1 = GetCurrentTask();
    v2 = data_02113a18;
    if (v2 != 0) {
        v1->mNextSceneFunc = v2;
        v1->mUpdateCallback = FadeOutToNextScene;
        data_02113a18 = 0;
    }
}

void func_0206fc74(void) {
    func_0202dd48();
    func_0202b0f0();
    func_0206facc();
}

s32 func_0206fbb0(void) {
    s32 v1;
    struct Unk02019338 b4[2] = {
        {{3, "data/com/bg/MG_bg01_b00a.NCGR", "data/com/bg/MG_bg01_b00a.NCLR", "data/com/bg/MG_bg01_b00a.NSCR"},
         0,
         0,
         1},
        {{2, "data/com/bg/MG_bg01_b00b.NCGR", 0, "data/com/bg/MG_bg01_b00b.NSCR"}, 0, 1, 3}};

    func_0202c490();
    func_0202c3c4();
    func_02038554();
    LoadBackground(&b4[0], 0);
    LoadBackground(&b4[1], 0);
    LoadPaletteRange(0, 1, 5, 5, data_020bf374);
    reg_GX_DISPCNT = (reg_GX_DISPCNT & ~0x1f00) | 0x1d00;
    G2x_SetBlendAlpha_(&reg_G2_BLDCNT, 0, 0xc, 0, 0);
    v1 = reg_GX_POWCNT & ~0x8000;
    reg_GX_POWCNT = v1;
    return v1;
}

void func_0206fb00(void) {
    struct Unk020226d0 b0[2] = {{{0, 0, "data/yama/sp/MG000_sp00.NCBR", "data/yama/sp/MG000_sp00.NCER",
                                  "data/yama/sp/MG000_sp00.NANR", "data/yama/sp/MG000_sp00.NCLR"}},
                                {{0, 0, "data/yama/sp/MG000_sp10.NCBR", "data/yama/sp/MG000_sp10.NCER",
                                  "data/yama/sp/MG000_sp10.NANR", "data/yama/sp/MG000_sp10.NCLR", 0, 97280}}};

    b0[1].mUnk_00.mUnk_08[0x16] = data_02113a1c + 0x30;
    b0[1].mUnk_00.mUnk_0c[0x16] = data_02113a1c + 0x30;
    b0[1].mUnk_00.mUnk_10[0x16] = data_02113a1c + 0x30;
    b0[1].mUnk_00.mUnk_14[0x16] = data_02113a1c + 0x30;
    LoadPictureFiles(&b0[0], &data_02113a24);
    LoadPictureFiles(&b0[1], &data_02113a8c);
    func_020383bc(0);
    func_0206ea34(2, data_02113af4);
}

void func_0206facc(void) {
    s32 v2;
    struct Unk020d34c4 *v1;

    v1 = &data_02113a24;
    v2 = 0;
    do {
        ReleasePictureFiles(v1);
        v2++;
        v1++;
    } while (v2 < 3);
}

void func_0206fa5c(void) {
    void (**v1)();

    v1 = GetCurrentTask();
    func_02019b4c(data_02113af4);
    func_0206ce78(v1 + 18, data_02113a20->mUnk_1c);
    AddTask(func_02038288, 0x15);
    func_02038394(data_02113a20->mUnk_00);
    func_0206df1c(&data_02113a24);
    func_0206f7c4();
    *v1 = func_0206f56c;
}

void func_0206f7c4(void) {
    struct Unk0205b34cX *v1;
    struct Unk020bf1b4 *v2;
    s32 v3;
    struct Unk020bf1b4 *v4;
    struct Unk020bf1b4 *v5;
    struct Unk020bf1b4 *v6;

    v1 = GetCurrentTask();
    v1->mUnk_1c = func_0202b024(2, &data_02113a8c, 0, -1, 0);
    v1->mUnk_1c->mUnk_06 = 0x68 - data_02113a20->mUnk_06 / 2;
    v1->mUnk_1c->mUnk_08 = 0x54 - data_02113a20->mUnk_08 / 2;
    v1->mUnk_1c->mUnk_0a = 0x14;
    v2 = data_02113a20;
    func_0202b464(v1->mUnk_1c, v2->mUnk_02, v2->mUnk_04, v2->mUnk_06, v2->mUnk_08);
    v1->mUnk_1c->mUnk_24->mUnk_18 = data_02113a20->mUnk_12;
    if (data_02113a20->mUnk_0e != 0) {
        v1->mUnk_20 = func_0202b024(2, &data_02113a8c, 0, -1, 0);
        v1->mUnk_20->mUnk_06 = v1->mUnk_1c->mUnk_06;
        v3 = data_02113a1c;
        if (v3 == 1 || v3 == 8) {
            v1->mUnk_20->mUnk_08 = 0x56;
        } else {
            v1->mUnk_20->mUnk_08 = data_02113a20->mUnk_08 / 2 + 0x54;
        }
        v1->mUnk_20->mUnk_0a = 0x19;
        v4 = data_02113a20;
        func_0202b464(v1->mUnk_20, v4->mUnk_0a, v4->mUnk_0c, v4->mUnk_0e, v4->mUnk_10);
        v1->mUnk_20->mUnk_24->mUnk_18 = data_02113a20->mUnk_12;
    }
    v1->mUnk_24 = func_0202b024(1, &data_02113a24, 0, -1, 0);
    v5 = data_02113a20;
    v1->mUnk_24->mUnk_06 = v5->mUnk_06 / 2 + 0x4c - v5->mUnk_14;
    v1->mUnk_24->mUnk_08 = 0x4c;
    v1->mUnk_24->mUnk_0a = 0xb;
    v1->mUnk_28 = func_0202b024(1, &data_02113a24, 1, -1, 0);
    v1->mUnk_28->mUnk_06 = v1->mUnk_24->mUnk_06 + 4;
    v1->mUnk_28->mUnk_08 = v1->mUnk_24->mUnk_08 + 4;
    v1->mUnk_28->mUnk_0a = 0xc;
    v1->mUnk_28->mUnk_1a = 8;
    v1->mUnk_2c = func_0202b024(1, &data_02113a24, 2, -1, 0);
    v6 = data_02113a20;
    v1->mUnk_2c->mUnk_06 = v6->mUnk_06 / 2 + 0x68 - v6->mUnk_14;
    v1->mUnk_2c->mUnk_08 = 0x80;
    v1->mUnk_2c->mUnk_0a = 0xb;
}

void func_0206f56c(void) {
    struct Unk0206f058U *v1;
    s32 v2;
    struct Unk020bf1b4 *v3;
    struct Unk0210bc6c *v4;
    s32 v5;
    s32 v6;
    s32 v7;
    struct Unk021139dc *v8;
    s32 v9;
    struct Unk021139dc *v10;
    s32 v11;

    v1 = GetCurrentTask();
    v2 = v1->mUnk_4c;
    if (v2 < 0x1e) {
        v1->mUnk_4c = v2 + 1;
        v3 = data_02113a20;
        v1->mUnk_24->mUnk_06 = v3->mUnk_06 / 2 + 0x4c - v3->mUnk_14;
        v4 = v1->mUnk_24;
        v5 = 0x1e - v1->mUnk_4c;
        v4->mUnk_06 = v4->mUnk_06 - (v5 << 7) / 0x1e;
        v6 = (0x1e - v1->mUnk_4c) * 0x94;
        v1->mUnk_24->mUnk_08 = v6 / 0x1e + 0x4c;
        v1->mUnk_28->mUnk_06 = v1->mUnk_24->mUnk_06 + 4;
        v1->mUnk_28->mUnk_08 = v1->mUnk_24->mUnk_08 + 4;
        v7 = v1->mUnk_4c * 0x1f;
        v1->mUnk_2c->mUnk_1a = v7 / 0x1e;
        return;
    }
    func_020197fc()->mUnk_1c = 0;
    if (func_0201e140() != 0) {
        return;
    }
    v1->mUnk_4c = 0;
    func_02038384(1);
    v1->mUnk_34 = data_02113a20->mUnk_18;
    if (func_020197fc()->mUnk_16 == 4) {
        if (data_02113a20->mUnk_1a != 0) {
            v10 = func_0206eab8();
            v10->mUnk_00 = v10->mUnk_04 * v10->mUnk_00 + v10->mUnk_08;
            v11 = data_02113a20->mUnk_18 * ((u16) (((v10->mUnk_00 >> 0x10) * 2) >> 0x10) + 1);
            v1->mUnk_34 = v1->mUnk_34 + v11 / 2;
        }
    } else if (data_02113a20->mUnk_1a != 0) {
        v8 = func_0206eab8();
        v8->mUnk_00 = v8->mUnk_04 * v8->mUnk_00 + v8->mUnk_08;
        v9 = data_02113a20->mUnk_18 * (u16) (((v8->mUnk_00 >> 0x10) * 3) >> 0x10);
        v1->mUnk_34 = v1->mUnk_34 + v9 / 2;
    }
    func_0206de68(v1->mUnk_2c->mUnk_06, 0x80, 0, 0);
    v1->mUnk_00 = func_0206f058;
}

void func_0206f058(void) {
    struct Unk0206f058U *v1;
    struct Unk0211399c *v2;
    s32 v3;
    s32 v4;
    s32 v7;
    s32 v8;
    s32 v9;
    struct Unk021139dc *v12;
    s32 v13;
    struct Unk021139dc *v14;
    s32 v15;
    s32 v16;
    s32 v17;
    struct Unk020bf1b4 *v18;
    struct Unk020bf1b4 *v19;
    s32 v20;
    s32 v21;
    s32 v22;
    s32 v23;
    s32 v24;
    s32 v25;
    struct Unk020bf1b4 *v26;
    s32 v27;
    struct Unk020bf1b4 *v28;
    s32 v29;
    s32 v30;

    v1 = GetCurrentTask();
    v2 = func_0206e770();
    v3 = 0;
    v4 = 0;
    if (v2->mUnk_04 == 1) {
        if (v2->mUnk_00 >= v1->mUnk_2c->mUnk_06 - 0x20 && v2->mUnk_00 <= v1->mUnk_2c->mUnk_06 + 0x20 &&
            (v7 = v1->mUnk_40) <= 1) {
            if (v7 == 0) {
                func_0206dc78(2);
                v1->mUnk_44 = v2->mUnk_02;
                v1->mUnk_38 = 0;
                v1->mUnk_40 = 1;
                v1->mUnk_3c = v2->mUnk_02 - 0x80;
                v1->mUnk_50 = 0;
            } else {
                v8 = v2->mUnk_02;
                v9 = v1->mUnk_44;
                if (v9 != v8) {
                    v1->mUnk_3c = v1->mUnk_3c + (v8 - v9);
                    v1->mUnk_38 = v1->mUnk_38 + (v2->mUnk_02 - v1->mUnk_44);
                    if (v1->mUnk_38 > 4) {
                        v1->mUnk_38 = 4;
                    }
                    if (v1->mUnk_38 < -4) {
                        v1->mUnk_38 = -4;
                    }
                    if (v1->mUnk_44 < v2->mUnk_02 && v1->mUnk_3c < 0x10) {
                        v4 = v2->mUnk_02 - v1->mUnk_44;
                        if (v4 >= 4 && v1->mUnk_50 != 1) {
                            PlaySoundEffect(0x43);
                            v1->mUnk_50 = 1;
                        }
                    } else if (v1->mUnk_44 > v2->mUnk_02 && v1->mUnk_3c > -0x10 &&
                               (v4 = v1->mUnk_44 - v2->mUnk_02) >= 4 && v1->mUnk_50 != 2) {
                        PlaySoundEffect(0x43);
                        v1->mUnk_50 = 2;
                    }
                    v1->mUnk_30 = v1->mUnk_30 + v4;
                    v1->mUnk_44 = v2->mUnk_02;
                }
                if (v1->mUnk_30 >= v1->mUnk_34) {
                    v1->mUnk_30 = 0;
                    v1->mUnk_34 = data_02113a20->mUnk_18;
                    if (func_020197fc()->mUnk_16 == 4) {
                        if (data_02113a20->mUnk_1a != 0) {
                            v14 = func_0206eab8();
                            v14->mUnk_00 = v14->mUnk_04 * v14->mUnk_00 + v14->mUnk_08;
                            v15 = data_02113a20->mUnk_18 * ((u16) (((v14->mUnk_00 >> 0x10) * 2) >> 0x10) + 1);
                            v1->mUnk_34 = v1->mUnk_34 + v15 / 2;
                        }
                    } else if (data_02113a20->mUnk_1a != 0) {
                        v12 = func_0206eab8();
                        v12->mUnk_00 = v12->mUnk_04 * v12->mUnk_00 + v12->mUnk_08;
                        v13 = data_02113a20->mUnk_18 * (u16) (((v12->mUnk_00 >> 0x10) * 3) >> 0x10);
                        v1->mUnk_34 = v1->mUnk_34 + v13 / 2;
                    }
                    func_0206ed6c();
                    v16 = data_02113a20->mUnk_1c;
                    v17 = v1->mUnk_48;
                    if (v17 >= v16) {
                        v3 = 1;
                    } else {
                        v1->mUnk_40 = 2;
                        v18 = data_02113a20;
                        v1->mUnk_24->mUnk_06 = v18->mUnk_06 / 2 + 0x4c - v18->mUnk_14 * (v1->mUnk_48 + 1);
                        v1->mUnk_28->mUnk_06 = v1->mUnk_24->mUnk_06 + 4;
                        v19 = data_02113a20;
                        v1->mUnk_2c->mUnk_06 = v19->mUnk_06 / 2 + 0x68 - v19->mUnk_14 * (v1->mUnk_48 + 1);
                    }
                }
            }
            if (v1->mUnk_3c > 0x10) {
                v1->mUnk_3c = 0x10;
            }
            if (v1->mUnk_3c < -0x10) {
                v1->mUnk_3c = -0x10;
            }
        } else {
            v20 = v1->mUnk_38;
            if (v20 < 0) {
                v1->mUnk_38 = v20 + 1;
            }
            v21 = v1->mUnk_38;
            if (v21 > 0) {
                v1->mUnk_38 = v21 - 1;
            }
        }
    } else {
        v22 = v1->mUnk_40;
        if (v22 == 2) {
            func_0206de68(v1->mUnk_2c->mUnk_06, 0x80, v3, v3);
        } else if (v22 == 1) {
            func_0206dc78(-1);
        }
        v1->mUnk_40 = 0;
        v23 = v1->mUnk_38;
        if (v23 < 0) {
            v1->mUnk_38 = v23 + 1;
        }
        v24 = v1->mUnk_38;
        if (v24 > 0) {
            v1->mUnk_38 = v24 - 1;
        }
    }
    v1->mUnk_2c->mUnk_08 = v1->mUnk_3c + 0x80;
    v25 = v1->mUnk_38;
    v1->mUnk_24->mUnk_08 = v25 / 2 + 0x4c;
    v1->mUnk_28->mUnk_08 = v1->mUnk_24->mUnk_08 + 4;
    v1->mUnk_1c->mUnk_08 = 0x54 - data_02113a20->mUnk_08 / 2 + v1->mUnk_38;
    v26 = data_02113a20;
    if (v26->mUnk_0e != 0) {
        v27 = data_02113a1c;
        if (v27 == 1 || v27 == 8) {
            v1->mUnk_20->mUnk_08 = v1->mUnk_38 + 0x56;
        } else {
            v1->mUnk_20->mUnk_08 = v26->mUnk_08 / 2 + 0x54 + v1->mUnk_38;
        }
    }
    v28 = data_02113a20;
    if (v28->mUnk_0e != 0) {
        v1->mUnk_20->mUnk_16 = v28->mUnk_10 - v1->mUnk_38;
        v29 = v1->mUnk_38;
        if (v29 >= 0) {
            v30 = (0x1f - v29) & 0xff;
            func_0202b004(v1->mUnk_20, v30, v30, v30);
        }
    }
    if (v3 != 1 && func_02038374() != 2) {
        return;
    }
    func_02038384(0);
    v1->mUnk_00 = func_0206ef28;
}
