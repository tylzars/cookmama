#include "main/code_0205cc84.h"
#include "code_020015b0.h"
#include "code_020084c8.h"
#include "main/code_02000b44.h"
#include "main/code_020187d8.h"
#include "main/code_020194b8.h"
#include "main/code_0201a04c.h"
#include "main/code_0201c690.h"
#include "main/code_02020c84.h"
#include "main/code_0202ae20.h"
#include "main/code_0202bb04.h"
#include "main/code_0202c648.h"
#include "main/code_0202d308.h"
#include "main/code_0202dfd8.h"
#include "main/code_0202ec14.h"
#include "main/code_02037b8c.h"
#include "main/code_020517bc.h"
#include "main/code_0205b34c.h"
#include "main/code_0205bfd4.h"
#include "main/code_0205d8ec.h"
#include "main/code_0206ce88.h"
#include "main/code_0206da6c.h"
#include "main/code_0206e6a4.h"
#include "registers.h"

u8 data_020bc7f0[32] = "data/com/bg/MG_bg01_a00b.NCLR";
struct PictureFiles data_02111f00;

void func_0205d760(void) {
    struct Unk0205da78Y *v1;
    s32 v2;
    struct Unk0211399c *v3;
    u32 v4;
    u32 v5;
    u32 v6;
    u32 v7;

    v1 = GetCurrentTask();
    v3 = func_0206e770();
    v2 = v1->mUnk_48;
    if (v2 == 0) {
        if (v3->mUnk_04 != 1) {
            return;
        }
        v4 = v3->mUnk_00;
        if (v4 < 0x70) {
            return;
        }
        if (v4 > 0xa0) {
            return;
        }
        v5 = v3->mUnk_02;
        if (v5 < 0xb0) {
            return;
        }
        if (v5 > 0xc0) {
            return;
        }
        v1->mUnk_30->mUnk_20 = 1;
        v1->mUnk_48 = 1;
        v1->mUnk_4c = v3->mUnk_02;
        return;
    }
    if (v2 == 1) {
        if (v3->mUnk_04 != 1) {
            v1->mUnk_48 = 0;
            v1->mUnk_30->mUnk_20 = 3;
            return;
        }
        v6 = v3->mUnk_02;
        if (v6 > v1->mUnk_4c) {
            v1->mUnk_48 = 0;
            v1->mUnk_30->mUnk_20 = 3;
            return;
        }
        v7 = v3->mUnk_00;
        if (v7 >= 0x70 && v7 <= 0xa0) {
            if (v6 <= 0x88) {
                SetPictureAnim(v1->mUnk_34, 3);
                PlaySoundEffect(0x21);
                v1->mUnk_48 = 2;
            }
            v1->mUnk_4c = v3->mUnk_02;
            return;
        }
        v1->mUnk_48 = 0;
        v1->mUnk_30->mUnk_20 = 3;
        return;
    }
    if (IsPictureAnimFinished(v1->mUnk_34) == 0) {
        return;
    }
    v1->mUnk_4e = 0;
    v1->mUnk_48 = 0;
    v1->mUnk_30->mUnk_20 = 7;
    v1->mUnk_44 = v1->mUnk_44 + 1;
}

void func_0205d5d4(void) {
    struct Unk0205da78Y *v1;
    s32 v2;
    struct Unk0211399c *v3;
    u32 v4;
    u32 v5;
    u32 v6;
    u32 v7;

    v1 = GetCurrentTask();
    v3 = func_0206e770();
    v2 = v1->mUnk_48;
    if (v2 == 0) {
        if (v3->mUnk_04 != 1) {
            return;
        }
        v4 = v3->mUnk_00;
        if (v4 < 0x90) {
            return;
        }
        if (v4 > 0xa0) {
            return;
        }
        v5 = v3->mUnk_02;
        if (v5 < 0x70) {
            return;
        }
        if (v5 > 0xa0) {
            return;
        }
        v1->mUnk_30->mUnk_20 = 1;
        v1->mUnk_48 = 1;
        v1->mUnk_4a = v3->mUnk_00;
        return;
    }
    if (v2 == 1) {
        if (v3->mUnk_04 != 1) {
            v1->mUnk_48 = 0;
            v1->mUnk_30->mUnk_20 = 3;
            return;
        }
        v6 = v3->mUnk_00;
        if (v6 > v1->mUnk_4a) {
            v1->mUnk_48 = 0;
            v1->mUnk_30->mUnk_20 = 3;
            return;
        }
        v7 = v3->mUnk_02;
        if (v7 >= 0x70 && v7 <= 0xa0) {
            if (v6 <= 0x68) {
                SetPictureAnim(v1->mUnk_34, 4);
                PlaySoundEffect(0x21);
                v1->mUnk_48 = 2;
            }
            v1->mUnk_4a = v3->mUnk_00;
            return;
        }
        v1->mUnk_48 = 0;
        v1->mUnk_30->mUnk_20 = 3;
        return;
    }
    if (IsPictureAnimFinished(v1->mUnk_34) == 0) {
        return;
    }
    v1->mUnk_4e = 0;
    v1->mUnk_48 = 0;
    v1->mUnk_30->mUnk_20 = 8;
    v1->mUnk_44 = v1->mUnk_44 + 1;
}

void func_0205d448(void) {
    struct Unk0205da78Y *v1;
    s32 v2;
    struct Unk0211399c *v3;
    u32 v4;
    u32 v5;
    u32 v6;
    u32 v7;

    v1 = GetCurrentTask();
    v3 = func_0206e770();
    v2 = v1->mUnk_48;
    if (v2 == 0) {
        if (v3->mUnk_04 != 1) {
            return;
        }
        v4 = v3->mUnk_00;
        if (v4 > 0x60) {
            return;
        }
        if (v4 < 0x50) {
            return;
        }
        v5 = v3->mUnk_02;
        if (v5 < 0x70) {
            return;
        }
        if (v5 > 0xa0) {
            return;
        }
        v1->mUnk_30->mUnk_20 = 1;
        v1->mUnk_48 = 1;
        v1->mUnk_4a = v3->mUnk_00;
        return;
    }
    if (v2 == 1) {
        if (v3->mUnk_04 != 1) {
            v1->mUnk_48 = 0;
            v1->mUnk_30->mUnk_20 = 3;
            return;
        }
        v6 = v3->mUnk_00;
        if (v6 < v1->mUnk_4a) {
            v1->mUnk_48 = 0;
            v1->mUnk_30->mUnk_20 = 3;
            return;
        }
        v7 = v3->mUnk_02;
        if (v7 >= 0x70 && v7 <= 0xa0) {
            if (v6 >= 0x88) {
                SetPictureAnim(v1->mUnk_34, 5);
                PlaySoundEffect(0x21);
                v1->mUnk_48 = 2;
            }
            v1->mUnk_4a = v3->mUnk_00;
            return;
        }
        v1->mUnk_48 = 0;
        v1->mUnk_30->mUnk_20 = 3;
        return;
    }
    if (IsPictureAnimFinished(v1->mUnk_34) == 0) {
        return;
    }
    v1->mUnk_4e = 0;
    v1->mUnk_48 = 0;
    v1->mUnk_30->mUnk_20 = 9;
    v1->mUnk_44 = v1->mUnk_44 + 1;
}

void func_0205d2a4(void) {
    struct Unk0205da78Y *v1;
    s32 v2;
    struct Unk0211399c *v3;
    u32 v4;
    u32 v5;
    u32 v6;
    u32 v7;

    v1 = GetCurrentTask();
    v3 = func_0206e770();
    v2 = v1->mUnk_48;
    if (v2 == 0) {
        if (v3->mUnk_04 != 1) {
            return;
        }
        v4 = v3->mUnk_00;
        if (v4 < 0x66) {
            return;
        }
        if (v4 > 0x96) {
            return;
        }
        v5 = v3->mUnk_02;
        if (v5 > 0x78) {
            return;
        }
        if (v5 < 0x68) {
            return;
        }
        v1->mUnk_30->mUnk_20 = 1;
        v1->mUnk_48 = 1;
        v1->mUnk_4c = v3->mUnk_02;
        return;
    }
    if (v2 == 1) {
        if (v3->mUnk_04 != 1) {
            v1->mUnk_48 = 0;
            v1->mUnk_30->mUnk_20 = 3;
            return;
        }
        v6 = v3->mUnk_02;
        if (v6 < v1->mUnk_4c) {
            v1->mUnk_48 = 0;
            v1->mUnk_30->mUnk_20 = 3;
            return;
        }
        v7 = v3->mUnk_00;
        if (v7 >= 0x66 && v7 <= 0x96) {
            if (v6 >= 0xa0) {
                SetPictureAnim(v1->mUnk_34, 7);
                v1->mUnk_48 = 2;
            }
            v1->mUnk_4c = v3->mUnk_02;
            return;
        }
        v1->mUnk_48 = 0;
        v1->mUnk_30->mUnk_20 = 3;
        return;
    }
    v1->mUnk_4e = v1->mUnk_4e + 1;
    if (v1->mUnk_4e == 0x18) {
        PlaySoundEffect(0x42);
    }
    if (IsPictureAnimFinished(v1->mUnk_34) == 0) {
        return;
    }
    v1->mUnk_4e = 0;
    v1->mUnk_48 = 0;
    v1->mUnk_30->mUnk_10 = 1;
    v1->mUnk_44 = v1->mUnk_44 + 1;
}

void func_0205d184(void) {
    struct Unk0205da78Y *v1;
    s32 v2;

    v1 = GetCurrentTask();
    v1->mUnk_4e = v1->mUnk_4e + 1;
    if (v1->mUnk_48 == 0) {
        if (v1->mUnk_4e == 0x1e) {
            v1->mUnk_4e = 0;
            v1->mUnk_48 = 1;
        }
        return;
    }
    v2 = v1->mUnk_4e * 0xa8;
    v1->mUnk_34->mX = 0x88 - v2 / 0x1e;
    if (v1->mUnk_4e != 0x1e) {
        return;
    }
    func_0206ce88();
    v1->mUnk_4e = 0;
    v1->mUnk_48 = 0;
    FreePictureAnim(v1->mUnk_34);
    SetPictureCell(v1->mUnk_34, 0);
    v1->mUnk_34->mAlpha = 0;
    v1->mUnk_34->mX = 0x88;
    FreePictureAnim(v1->mUnk_38);
    SetPictureCell(v1->mUnk_38, 4);
    v1->mUnk_38->mAlpha = 0;
    v1->mUnk_40 = v1->mUnk_40 + 1;
    if (v1->mUnk_40 < 5 || func_020197fc()->mUnk_16 == 4) {
        v1->mUnk_44 = 0;
        return;
    }
    v1->mUnk_44 = v1->mUnk_44 + 1;
}

void func_0205d178(void) {
    GetCurrentTask();
}

void func_0205d0fc(void) {
    struct Unk0205ba0cY *v1;

    v1 = GetCurrentTask();
    v1->mUnk_1c = CreatePicture(1, &data_02111fd4, 2, -1, 0);
    v1->mUnk_1c->mX = 0xa0;
    v1->mUnk_1c->mY = 0x88;
    v1->mUnk_1c->mAlpha = 0;
    v1->mUnk_20 = 0;
    v1->mUnk_14 = func_0205cf14;
    v1->mUnk_00 = func_0205cf24;
}

void func_0205cf24(void) {
    struct Unk0205ba0cY *v1;
    s32 v2;
    s32 v3;
    s32 v4;

    v1 = GetCurrentTask();
    v2 = v1->mUnk_20;
    if (v2 != 0) {
        if (v2 == 1) {
            v1->mUnk_1c->mAlpha = 0;
            v1->mUnk_20 = 2;
            return;
        }
        if (v2 == 3) {
            v1->mUnk_24 = 0;
            v1->mUnk_20 = 0;
            return;
        }
        if (v2 == 5) {
            SetPictureCell(v1->mUnk_1c, 0);
            v1->mUnk_1c->mX = 0x88;
            v1->mUnk_1c->mY = 0x70;
            v1->mUnk_24 = 0;
            v1->mUnk_20 = 0;
            return;
        }
        if (v2 == 6) {
            SetPictureCell(v1->mUnk_1c, 1);
            v1->mUnk_1c->mX = 0x88;
            v1->mUnk_1c->mY = 0xa0;
            v1->mUnk_24 = 0;
            v1->mUnk_20 = 0;
            return;
        }
        if (v2 == 7) {
            SetPictureCell(v1->mUnk_1c, 2);
            v1->mUnk_1c->mX = 0x80;
            v1->mUnk_1c->mY = 0x88;
            v1->mUnk_24 = 0;
            v1->mUnk_20 = 0;
            return;
        }
        if (v2 == 8) {
            SetPictureCell(v1->mUnk_1c, 3);
            v1->mUnk_1c->mX = 0x70;
            v1->mUnk_1c->mY = 0x88;
            v1->mUnk_24 = 0;
            v1->mUnk_20 = 0;
            return;
        }
        if (v2 != 9) {
            return;
        }
        SetPictureCell(v1->mUnk_1c, 0);
        v1->mUnk_1c->mX = 0x7e;
        v1->mUnk_1c->mY = 0x88;
        v1->mUnk_24 = 0;
        v1->mUnk_20 = 0;
        return;
    }
    v1->mUnk_24 = v1->mUnk_24 + 1;
    if (v1->mUnk_24 >= 0x20) {
        v1->mUnk_24 = 0;
    }
    v3 = v1->mUnk_24 << 0xf;
    v4 = data_0207c53c[v3 / 32 >> 4].mUnk_00[0] * 0x1f;
    v1->mUnk_1c->mAlpha = v4 / 0x1000;
}

void func_0205cf14(struct Unk0205ba0cY *a0) {
    FreePictureAndClearPointer(&a0->mUnk_1c);
}

void func_0205ce80(void) {
    struct Unk0202f834Z *v1;

    v1 = GetCurrentTask();
    data_02111e2c = 0;
    func_0205cd64();
    func_0205ccfc();
    AddTask(AdvanceFadeIn, 0xff01);
    AddTask(func_0206e77c, 5);
    AddTask(func_0206e494, 5);
    AddCommonTasks(1);
    AddTask(func_0205cc84, 0x10);
    v1->mUpdateCallback = func_0205ce44;
    v1->mExitCallback = func_0205ce28;
    SetDisplaysOn(1);
}

void func_0205ce44(void) {
    struct Unk0202f834Z *v1;
    void (*v2)();

    v1 = GetCurrentTask();
    v2 = data_02111e2c;
    if (v2 != 0) {
        v1->mNextSceneFunc = v2;
        v1->mUpdateCallback = FadeOutToNextScene;
        data_02111e2c = 0;
    }
}

void func_0205ce28(void) {
    DeleteAllTexts();
    FreeAllPictures();
    func_0205ccc8();
}

s32 func_0205cd64(void) {
    s32 v1;
    struct BackgroundFileNames b4[2] = {
        {{3, "data/com/bg/MG_bg00_a00a.NCGR", "data/com/bg/MG_bg00_a00a.NCLR", "data/com/bg/MG_bg00_a00a.NSCR"},
         0,
         0,
         1},
        {{2, "data/com/bg/MG_bg01_a00b.NCGR", 0, "data/com/bg/MG_bg01_a00b.NSCR"}, 0, 2, 4},
    };

    ResetDisplayAndVramPools();
    InitDisplayAndVramPools();
    func_02038554();
    LoadBackground(&b4[0], 0);
    LoadBackground(&b4[1], 0);
    LoadPaletteRange(0, 1, 5, 2, data_020bc7f0);
    reg_GX_DISPCNT = (reg_GX_DISPCNT & ~0x1f00) | 0x1d00;
    G2x_SetBlendAlpha_(&reg_G2_BLDCNT, 0, 0xc, 0, 0);
    v1 = reg_GX_POWCNT & ~0x8000;
    reg_GX_POWCNT = v1;
    return v1;
}

void func_0205ccfc(void) {
    struct PictureFileNames b0[2] = {
        {{0, 0, "data/yama/sp/MG024_sp10.NCBR", "data/yama/sp/MG024_sp10.NCER", "data/yama/sp/MG024_sp10.NANR",
          "data/yama/sp/MG024_sp10.NCLR"}},
        {{0, 0, "data/yama/sp/MG024_sp00.NCBR", "data/yama/sp/MG024_sp00.NCER", "data/yama/sp/MG024_sp00.NANR",
          "data/yama/sp/MG024_sp00.NCLR"}},
    };

    LoadPictureFiles(&b0[0], &data_02111e30);
    LoadPictureFiles(&b0[1], &data_02111e98);
    func_020383bc(0);
    func_0206ea34(2, &data_02111f00);
}

void func_0205ccc8(void) {
    s32 v2;
    struct PictureFiles *v1;

    v1 = &data_02111e30;
    v2 = 0;
    do {
        ReleasePictureFiles(v1);
        v2++;
        v1++;
    } while (v2 < 3);
}

void func_0205cc84(void) {
    void (**v1)();

    v1 = GetCurrentTask();
    func_02019b4c(&data_02111f00);
    AddTask(func_02038288, 0x15);
    func_02038394(0x258);
    func_0205cba8();
    *v1 = func_0205cb64;
}
