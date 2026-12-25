#include "main/code_02062f34.h"
#include "code_020015b0.h"
#include "code_020084c8.h"
#include "main/code_02000b44.h"
#include "main/code_020187d8.h"
#include "main/code_020194b8.h"
#include "main/code_0201a04c.h"
#include "main/code_0201c690.h"
#include "main/code_0201d884.h"
#include "main/code_02020c84.h"
#include "main/code_0202a2a0.h"
#include "main/code_0202ae20.h"
#include "main/code_0202bb04.h"
#include "main/code_0202c648.h"
#include "main/code_0202d308.h"
#include "main/code_0202dfd8.h"
#include "main/code_0202ec14.h"
#include "main/code_02037b8c.h"
#include "main/code_02062284.h"
#include "main/code_0206ce88.h"
#include "main/code_0206da6c.h"
#include "main/code_0206e6a4.h"
#include "registers.h"

struct PictureFiles data_021127ec;
struct PictureFiles data_02112854;
s32 data_02112990;
struct PictureFiles data_02112994;
void (*data_020bd2c8[4])(void) = {func_02062d18, func_02062a74, func_020628cc, func_020626dc};
void (*data_02112780)();
struct PictureFiles data_02112784;
struct PictureFiles data_021128bc;
struct PictureFiles data_02112924;

void func_02063b84(void) {
    struct Unk02063b84Y *v1;
    s32 v2;

    v1 = GetCurrentTask();
    v1->mUnk_24 = v1->mUnk_24 + 1;
    v2 = v1->mUnk_24 * 0x1f;
    v1->mUnk_1c->mAlpha = 0x1f - v2 / 0x20;
    if (v1->mUnk_24 != 0x20) {
        return;
    }
    FreePictureAndClearPointer(&v1->mUnk_1c);
    v1->mUnk_10 = 1;
}

void func_020639b0(void) {
    struct Unk020639b0W *v1;
    s32 v2;
    struct Unk0211399c *v3;
    u32 v4;
    u32 v5;
    u32 v6;
    u32 v7;
    s32 v8;

    v1 = GetCurrentTask();
    v3 = func_0206e770();
    v2 = v1->mUnk_68;
    if (v2 == 0) {
        if (v3->mUnk_04 != 1) {
            return;
        }
        v4 = v3->mUnk_00;
        if (v4 < 0x68) {
            return;
        }
        if (v4 > 0x98) {
            return;
        }
        v5 = v3->mUnk_02;
        if (v5 < 0x90) {
            return;
        }
        if (v5 > 0xa0) {
            return;
        }
        v1->mUnk_30->mUnk_20 = 1;
        v1->mUnk_68 = 1;
        v1->mUnk_6e = v3->mUnk_02;
        return;
    }
    if (v2 == 1) {
        if (v3->mUnk_04 != 1) {
            v1->mUnk_68 = 0;
            v1->mUnk_30->mUnk_20 = 3;
            return;
        }
        v6 = v3->mUnk_02;
        if (v6 > v1->mUnk_6e) {
            v1->mUnk_68 = 0;
            v1->mUnk_30->mUnk_20 = 3;
            return;
        }
        v7 = v3->mUnk_00;
        if (v7 >= 0x68 && v7 <= 0x98) {
            if (v6 <= 0x68) {
                PlaySoundEffect(0x21);
                v1->mUnk_58->mUnk_1a = 0;
                SetPictureCell(v1->mUnk_54, 2);
                v1->mUnk_68 = 2;
            }
            v1->mUnk_6e = v3->mUnk_02;
            return;
        }
        v1->mUnk_68 = 0;
        v1->mUnk_30->mUnk_20 = 3;
        return;
    }
    v8 = 0;
    v1->mUnk_68 = v8;
    v1->mUnk_30->mUnk_10 = 1;
    if (data_02112990 != 2) {
        v1->mUnk_64 = 5;
        do {
            v1->mUnk_34[v8] = AddTask(func_020638bc, 0x10);
            v1->mUnk_34[v8]->mUnk_20 = (struct Unk0206c5e8W *) v8;
            v8++;
        } while (v8 < 8);
        return;
    }
    v1->mUnk_64 = 6;
}

void func_020638bc(void) {
    struct Unk020638bcY *v1;
    s32 v2;
    s32 v3;

    v1 = GetCurrentTask();
    v1->mUnk_1c = CreatePicture(1, &data_02112994, 0, 1, 0);
    v2 = (u16) ((v1->mUnk_20 << 0x10) / 0x10 + 0x8800) >> 4 << 1;
    v1->mUnk_1c->mX = (s16) ((s16 *) data_0207c53c)[v2 + 1] * 0x30 / 0x1000 + 0x80;
    v3 = 5;
    v1->mUnk_1c->mY = (s16) ((s16 *) data_0207c53c)[v2] * 0x30 / 0x1000 + 0x80;
    v1->mUnk_1c->mPriority = v3;
    v3 = v1->mUnk_20 == 0 ? 0x1f : 0;
    v1->mUnk_1c->mAlpha = v3;
    v1->mUnk_14 = func_020638a0;
    v1->mUnk_00 = func_020638b0;
}

void func_020638b0(void) {
    GetCurrentTask();
}

void func_020638a0(struct Unk020638bcY *a0) {
    FreePictureAndClearPointer(&a0->mUnk_1c);
}

void func_020637b4(void) {
    struct Unk020637b4X *v1;
    struct Unk020637b4Y *v2;
    struct Unk020637b4Y *v3;
    u32 v4;

    v1 = GetCurrentTask();
    if (IsPicturePressed(v1->mUnk_34[v1->mUnk_68]->mUnk_1c, 0) == 0) {
        return;
    }
    PlaySoundEffect(0xb);
    FreePictureAnim(v1->mUnk_34[v1->mUnk_68]->mUnk_1c);
    v2 = v1->mUnk_34[v1->mUnk_68];
    SetPictureCell(v2->mUnk_1c, v2->mUnk_20 + 0xa);
    v1->mUnk_34[v1->mUnk_68]->mUnk_1c->mX = 0x80;
    v1->mUnk_34[v1->mUnk_68]->mUnk_1c->mY = 0x80;
    v3 = v1->mUnk_34[v1->mUnk_68];
    v3->mUnk_1c->mPriority = 0x12 - v3->mUnk_20;
    v1->mUnk_68 = v1->mUnk_68 + 1;
    v4 = v1->mUnk_68;
    if (v4 < 8) {
        v1->mUnk_34[v4]->mUnk_1c->mAlpha = 0x1f;
    } else {
        v1->mUnk_68 = 0;
        v1->mUnk_64 = 6;
    }
}

void func_0206365c(void) {
    struct Unk0206365cT *v1;
    s32 v2;

    v1 = GetCurrentTask();
    v1->mUnk_70 = v1->mUnk_70 + 1;
    if (v1->mUnk_68 == 0) {
        if (v1->mUnk_70 == 0x1e) {
            v1->mUnk_70 = 0;
            v1->mUnk_68 = 1;
        }
        return;
    }
    v1->mUnk_54->mX = 0x80 - v1->mUnk_70 * 0xc0 / 0x20;
    if (data_02112990 != 2) {
        for (v2 = 0; v2 < 8; v2++) {
            v1->mUnk_34[v2]->mUnk_1c->mUnk_06 -= 6;
        }
    }
    if (v1->mUnk_70 != 0x20) {
        return;
    }
    func_0206ce88();
    v1->mUnk_70 = 0;
    v1->mUnk_68 = 0;
    SetPictureCell(v1->mUnk_54, 0);
    v1->mUnk_54->mX = 0x80;
    v1->mUnk_54->mAlpha = 0;
    if (data_02112990 != 2) {
        for (v2 = 0; v2 < 8; v2++) {
            v1->mUnk_34[v2]->mUnk_1c->mUnk_1a = 0;
            v1->mUnk_34[v2]->mUnk_10 = 1;
        }
    }
    v1->mUnk_60 = v1->mUnk_60 + 1;
    if (v1->mUnk_60 < 5 || func_020197fc()->mUnk_16 == 4) {
        v1->mUnk_64 = 0;
        return;
    }
    v1->mUnk_64 = 7;
}

void func_02063650(void) {
    GetCurrentTask();
}

void func_020635a8(void) {
    struct Unk02008cf8B *v1;
    struct Unk020d3328 *v2;

    v1 = GetCurrentTask();
    v2 = func_020197fc();
    data_02112780 = 0;
    if (v2->mUnk_16 == 4) {
        v2->mUnk_30.mUnk_01 = 5;
    }
    func_020634c8();
    func_0206343c();
    AddTask(AdvanceFadeIn, 0xff01);
    AddTask(func_0206e77c, 5);
    AddTask(func_0206e494, 5);
    AddCommonTasks(1);
    AddTask(func_0206335c, 0x10);
    v1->mUnk_00 = func_0206356c;
    v1->mUnk_14 = func_02063550;
    SetDisplaysOn(1);
}

void func_0206356c(void) {
    struct Unk02008cf8B *v1;
    void (*v2)();

    v1 = GetCurrentTask();
    v2 = data_02112780;
    if (v2 != 0) {
        v1->mUnk_1c = v2;
        v1->mUnk_00 = FadeOutToNextScene;
        data_02112780 = 0;
    }
}

void func_02063550(void) {
    DeleteAllTexts();
    FreeAllPictures();
    func_02063408();
}

s32 func_020634c8(void) {
    s32 v1;
    struct BackgroundFileNames b4 = {
        {3, "data/com/bg/MG_bg02_a00a.NCGR", "data/com/bg/MG_bg02_a00a.NCLR", "data/com/bg/MG_bg02_a00a.NSCR"},
        0,
        0,
        1};

    ResetDisplayAndVramPools();
    InitDisplayAndVramPools();
    LoadBackground(&b4, 0);
    func_02038554();
    *(volatile s32 *) 0x4000000 = (*(volatile s32 *) 0x4000000 & ~0x1f00) | 0x1900;
    G2x_SetBlendAlpha_(&reg_G2_BLDCNT, 0, 9, 0, 0);
    v1 = reg_GX_POWCNT & ~0x8000;
    reg_GX_POWCNT = v1;
    return v1;
}

void func_0206343c(void) {
    struct PictureFileNames b0[4] = {
        {{0, 0, "data/com/obj/MG_a_ksp03.NCBR", "data/com/obj/MG_a_ksp03.NCER", 0, "data/com/obj/MG_a_ksp03.NCLR"}},
        {{0, 0, "data/yama/sp/MG036_sp00.NCBR", "data/yama/sp/MG036_sp00.NCER", 0, "data/yama/sp/MG036_sp00.NCLR"}},
        {{0, 0, "data/yama/sp/MG036_sp01.NCBR", "data/yama/sp/MG036_sp01.NCER", "data/yama/sp/MG036_sp01.NANR",
          "data/yama/sp/MG036_sp01.NCLR"}},
        {{0, 0, "data/yama/sp/MG036_sp10.NCBR", "data/yama/sp/MG036_sp10.NCER", "data/yama/sp/MG036_sp10.NANR",
          "data/yama/sp/MG036_sp10.NCLR"}},
    };

    LoadPictureFiles(&b0[0], &data_02112784);
    LoadPictureFiles(&b0[1], (struct PictureFiles *) &data_021127ec);
    LoadPictureFiles(&b0[2], (struct PictureFiles *) (&data_02112854));
    LoadPictureFiles(&b0[3], &data_021128bc);
    func_020383bc(0);
    func_0206df2c();
    func_0206ea34(2, &data_02112924);
}

void func_02063408(void) {
    s32 v2;
    struct PictureFiles *v1;

    v1 = &data_02112784;
    v2 = 0;
    do {
        ReleasePictureFiles(v1);
        v2++;
        v1++;
    } while (v2 < 5);
}

void func_0206335c(void) {
    struct Unk0206335cY *v1 = GetCurrentTask();
    struct Unk020d3328 *v2 = func_020197fc();
    s32 b0[5] = {40, 30, 25, 20, 15};

    func_02019b4c(&data_02112924);
    AddTask(func_02038288, 0x15);
    func_02038394(0x4b0);
    if (v2->mUnk_16 == 4) {
        data_0211277c = b0[v2->mUnk_30.mUnk_00];
    } else {
        data_0211277c = 0x28;
    }
    func_0206d550(0x24, 4);
    func_0206313c();
    v1->mUnk_00 = func_020630f8;
}

void func_0206313c(void) {
    struct Unk0206313cX *v1;
    struct Unk0210bc6c *v2;
    s32 v3;

    v1 = GetCurrentTask();
    v2 = CreatePicture(1, &data_02112784, 0, -1, 0);
    v2->mX = 0xb8;
    v2->mY = 0x60;
    v2->mPriority = 0x32;
    v1->mUnk_1c[0] = CreatePicture(1, &data_021127ec, 3, -1, 0);
    v1->mUnk_1c[0]->mX = 0x40;
    v1->mUnk_1c[0]->mY = 0x60;
    v1->mUnk_1c[0]->mPriority = 0x2d;
    v1->mUnk_1c[1] = CreatePicture(1, &data_021127ec, 2, -1, 0);
    v1->mUnk_1c[1]->mX = 0x40;
    v1->mUnk_1c[1]->mY = 0x60;
    v1->mUnk_1c[1]->mPriority = 0x2d;
    v1->mUnk_1c[2] = CreatePicture(1, &data_021128bc, 3, -1, 0);
    v1->mUnk_1c[2]->mX = 0x44;
    v1->mUnk_1c[2]->mY = 0x58;
    v1->mUnk_1c[2]->mPriority = 0x28;
    v1->mUnk_1c[2]->mAlpha = 0;
    for (v3 = 0; v3 < 4; v3++) {
        v1->mUnk_1c[v3 + 3] = CreatePicture(1, &data_021128bc, v3 * 7 + 6, -1, 0x80);
        v1->mUnk_1c[v3 + 3]->mX = 0x44;
        v1->mUnk_1c[v3 + 3]->mY = 0x58;
        v1->mUnk_1c[v3 + 3]->mPriority = 0x23;
        v1->mUnk_1c[v3 + 3]->mAlpha = 0;
        v1->mUnk_1c[v3 + 7] = CreatePicture(1, &data_021128bc, 0, -1, 0x80);
        v1->mUnk_1c[v3 + 7]->mX = ((v3 & 1) != 0 ? 0x18 : -0x20) + 0xc0;
        v1->mUnk_1c[v3 + 7]->mY = v3 * 0x24 + 0x29;
        v1->mUnk_1c[v3 + 7]->mPriority = 0x23;
    }
}

void func_020630f8(void) {
    void (**v1)();

    v1 = GetCurrentTask();
    if (IsIntroPlaying() != 0) {
        return;
    }
    func_02038384(1);
    func_0206de68(0x88, 0x60, 0, 4);
    *v1 = func_02063010;
}

void func_02063010(void) {
    struct Unk02063010X *v1;
    s32 v2;
    s32 v3;
    s32 v4;

    v1 = GetCurrentTask();
    data_020bd2c8[v1->mUnk_68]();
    for (v2 = 0; v2 < 4; v2++) {
        v3 = v2 + 7;
        if (v1->mUnk_1c[v3]->mUnk_1a != 0) {
            func_02062348(v3);
        }
    }
    if (v1->mUnk_24->mUnk_1a != 0) {
        func_02062348(2);
    }
    v4 = v1->mUnk_68;
    if (v4 == 2) {
        return;
    }
    if (v4 == 3) {
        return;
    }
    if (func_02038374() != 2 && v1->mUnk_60 + v1->mUnk_64 != 4) {
        if (func_020197fc()->mUnk_16 != 4) {
            return;
        }
        if (v1->mUnk_64 == 0) {
            return;
        }
    }
    v1->mUnk_6c = 0;
    func_02038384(0);
    v1->mUnk_00 = func_02062f34;
}

void func_02062f34(void) {
    struct Unk02062f34Z *v1;
    struct Unk020d3328 *v2;
    s32 v3;

    v1 = GetCurrentTask();
    v2 = func_020197fc();
    if (v1->mUnk_6c == 0) {
        if (v2->mUnk_16 == 4) {
            v2->mUnk_30.mUnk_02 = v2->mUnk_30.mUnk_00;
            if (v1->mUnk_60 == 4) {
                if (v2->mUnk_30.mUnk_00 == v2->mUnk_30.mUnk_01 - 1) {
                    v2->mUnk_30.mUnk_04 = 2;
                }
                func_02019818(0);
            } else {
                v2->mUnk_30.mUnk_04 = 1;
                func_02019818(2);
            }
        } else {
            v3 = v1->mUnk_60;
            if (v3 == 4) {
                func_02019818(0);
            } else if (v3 == 3) {
                func_02019818(1);
            } else {
                func_02019818(2);
            }
        }
    }
    v1->mUnk_6c = v1->mUnk_6c + 1;
    if (func_02019808() == 3) {
        data_02112780 = func_02019c34;
        v1->mUnk_10 = 1;
    }
}
