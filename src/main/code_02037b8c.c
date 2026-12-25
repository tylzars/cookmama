#include "main/code_02037b8c.h"
#include "code_020084c8.h"
#include "main/code_02000b44.h"
#include "main/code_020187d8.h"
#include "main/code_020194b8.h"
#include "main/code_0201a04c.h"
#include "main/code_0201c690.h"
#include "main/code_0202ae20.h"
#include "main/code_0202d308.h"
#include "main/code_0202dfd8.h"
#include "main/code_0202ec14.h"
#include "main/code_020312f0.h"

char data_020b5e6c[32] = "data/tonaki/obj/MG039_up00.NCLR";
char data_020b5e8c[32] = "data/com/obj/cook_U_oj00.NCLR";
s16 data_0210c8e4;
s16 data_0210c8e8;
s32 data_0210c8ec;
struct Unk0210c8f0B *data_0210c8f0;
s32 data_0210c8f4;
s32 (*data_0210c8f8)();
s32 data_0210c8fc;
u8 data_0210c904[4];
u8 data_0210c908[4];
u8 data_0210c90c[4];
u8 data_0210c910[4];
u8 data_0210c914[4];
struct Unk020d34c4 data_0210c918;
struct Unk020d34c4 data_0210c980;
struct Unk020d34c4 data_0210c9e8;

void func_02038698(void) {
    struct Unk02038698Z *v1;
    s32 v2;
    struct Unk0206dd7c *v3;
    s32 v4;
    s16 v5;

    v1 = func_0202f368();
    v1->mUnk_20 = v1->mUnk_20 + 1;
    if (v1->mUnk_20 < 0x19) {
        return;
    }
    v1->mUnk_20 = 0;
    v2 = v1->mUnk_24;
    v3 = ((struct Unk0206dd7c **) data_0210ca5c)[v2];
    v4 = v3->mUnk_06;
    v5 = v3->mUnk_08 - 3;
    func_0202b1a0(&((struct Unk0206dd7c **) data_0210ca5c)[v2]);
    ((struct Unk0206dd7c **) data_0210ca5c)[v1->mUnk_24] = func_0202b024(3, &data_0210ca80, 0, -1, 0);
    func_0202b014((struct Unk0210bc6c *) ((struct Unk0206dd7c **) data_0210ca5c)[v1->mUnk_24], v4, v5, 1);
    v1->mUnk_10 = 1;
}

void func_02038668(void) {
    struct Unk02031a8cZ *v1;

    v1 = func_0202f368();
    if (func_02019808() != 3) {
        return;
    }
    func_020380f0(func_02019c34);
    v1->mUnk_10 = 1;
}

void func_02038554(void) {
    struct Unk020d3328 *v3;
    s32 v4;
    struct Unk02019338 b0[5] = {
        {{7, "data/com/bg/cook_U_BG00.NCGR", 0, "data/com/bg/cook_U_BG00.NSCR"}, 0, 0, 2},
        {{6, "data/com/bg/cook_U_BG00.NCGR", 0, "data/com/bg/cook_U_BG02.NSCR"}, 0, 6, 6},
        {{5, "data/com/bg/cook_U_BG00.NCGR", "data/com/bg/cook_U_BG00.NCLR", "data/com/bg/cook_U_BG01.NSCR"}, 0, 8, 10},
        {{5, "data/com/bg/cook_U_BG00.NCGR", "data/com/bg/cook_U_BG00.NCLR", "data/com/bg/cook_U_BG03.NSCR"}, 0, 8, 10},
        {{5, "data/com/bg/cook_U_BG00.NCGR", "data/com/bg/cook_U_BG00.NCLR", "data/com/bg/cook_U_BG04.NSCR"}, 0, 8, 10},
    };

    v3 = func_020197fc();
    func_0202e4c4(&b0[0], 0);
    func_0202e4c4(&b0[1], 0);
    v4 = v3->mUnk_28->mUnk_04;
    if (v4 == 0 || v4 == 1 || v4 == 4 || v4 == 5 || v4 == 0xc || v4 == 0x13 || v4 == 0x15 || v4 == 0x17 || v4 == 0x1c ||
        v4 == 0x25 || v4 == 0x2b || v4 == 0x3c || v4 == 0x46) {
        func_0202e4c4(&b0[2], 0);
    } else if (v4 == 6) {
        func_0202e4c4(&b0[4], 0);
    } else {
        func_0202e4c4(&b0[3], 0);
    }
    *(volatile s32 *) 0x4001000 = (*(volatile s32 *) 0x4001000 & ~0x1f00) | 0x1e00;
}

void func_020383bc(s32 a0) {
    struct Unk020226d0 *v1;
    struct Unk020226d0 b4 = {
        {2, "data/com/obj/cook_U_oj00.NCGR", 0, "data/com/obj/cook_U_oj00.NCER", "data/com/obj/cook_U_oj00.NANR"}};
    struct Unk020226d0 b44 = {
        {0, 0, "data/com/obj/MG_mess02.NCBR", "data/com/obj/MG_mess02.NCER", 0, "data/com/obj/MG_mess02.NCLR"}};

    v1 = &b4;
    func_0202e0b8(v1, &data_0210c9e8);
    func_0202e0b8(&b44, &data_0210c918);
    func_0202e404(1, 2, 5, 3, data_020b5e8c);
    data_0210c900.mUnk_00 = func_0202b024(4, &data_0210c9e8, 0, -1, 0);
    func_0202b014(data_0210c900.mUnk_00, 0x80, 0x60, 1);
    data_0210c900.mUnk_08 = func_0202b024(4, &data_0210c9e8, -1, 4, 0);
    func_0202b014(data_0210c900.mUnk_08, 0x80, 0x60, 1);
    data_0210c900.mUnk_0c = func_0202b024(4, &data_0210c9e8, -1, 5, 0);
    func_0202b014(data_0210c900.mUnk_0c, 0x80, 0x60, 1);
    data_0210c900.mUnk_10 = func_0202b024(4, &data_0210c9e8, -1, 3, 0x800);
    func_0202b014(data_0210c900.mUnk_10, 0x80, 0x60, 2);
    data_0210c8fc = a0;
    func_0202f564((s32(*)()) func_02037cb8, 0x15)->mUnk_14 = (s32(*)()) func_02037c34;
}

void *func_020383b0(void) {
    return &data_0210c9e8;
}

void *func_020383a4(void) {
    return &data_0210c918;
}

s32 func_02038394(s32 a0) {
    data_0210c8e4 = a0;
    return a0;
}

s32 func_02038384(s32 a0) {
    data_0210c8f4 = a0;
    return a0;
}

s32 func_02038374(void) {
    return data_0210c8f4;
}

void func_0203835c(s32 a0) {
    data_0210c8e8 = data_0210c8e8 + a0;
}

s32 func_0203834c(void) {
    return data_0210c8e8;
}

void func_0203830c(s32 a0) {
    s32 v1;

    v1 = data_0210c8e4;
    data_0210c8e8 = a0;
    data_0210c900.mUnk_04->mUnk_10 = (a0 << 0x10) / v1;
}

void func_02038288(void) {
    s32 (**v1)();
    void *v2;

    v1 = func_0202f368();
    v2 = func_0202b024(4, &data_0210c9e8, 1, -1, 3);
    data_0210c900.mUnk_04 = v2;
    func_0202b014(v2, 0x48, 0x48, 0);
    data_0210c8fc = data_0210c8fc | 1;
    data_0210c8e8 = 0;
    *v1 = (s32(*)()) func_0203813c;
}

void func_0203813c(void) {
    s32 v1;
    s32 v2;
    s32 v3;

    func_0202f368();
    if (data_0210c8f4 != 1) {
        return;
    }
    data_0210c8e8 = data_0210c8e8 + 1;
    if (data_0210c8e8 == 2) {
        func_0202ebc4(0xe);
        func_0202ec14(0xe);
    }
    v1 = data_0210c8e4;
    if (data_0210c8e8 > v1) {
        data_0210c8e8 = v1;
    }
    data_0210c900.mUnk_04->mUnk_10 = (data_0210c8e8 << 0x10) / v1;
    v2 = data_0210c8e4;
    if (data_0210c8e8 == v2 / 2) {
        func_0202ebc4(0xe);
        func_0202ebc4(0xf);
        func_0202ec14(0xf);
    }
    v3 = (s16) data_0210c8e4 * 3;
    if (data_0210c8e8 == v3 / 4) {
        func_0202ebc4(0xf);
        func_0202ebc4(0x10);
        func_0202ec14(0x10);
    }
    if (data_0210c8e8 < data_0210c8e4) {
        return;
    }
    func_0202ebc4(0x10);
    data_0210c900.mUnk_04->mUnk_10 = 0;
    data_0210c8f4 = 2;
}

void func_02038100(void) {
    struct Unk02008cf8B *v1;
    s32 (*v2)();

    v1 = func_0202f368();
    v2 = data_0210c8f8;
    if (v2 != 0) {
        v1->mUnk_1c = v2;
        v1->mUnk_00 = (s32(*)()) func_0202f834;
        data_0210c8f8 = 0;
    }
}

void func_020380f0(void (*a0)()) {
    data_0210c8f8 = (s32(*)()) a0;
}

void func_02037fd8(void *a0) {
    struct Unk020226d0 *v1;
    struct Unk0210bc6c *v2;
    struct Unk0210bc6c *v3;
    struct Unk0210c8f0B *v4;
    struct Unk020226d0 b4 = {{2, "data/tonaki/obj/MG039_up00.NCGR", 0, "data/tonaki/obj/MG039_up00.NCER"}};

    v1 = &b4;
    func_0202e0b8(v1, &data_0210c980);
    func_0202e404(1, 2, 0, 2, data_020b5e6c);
    v2 = func_0202b024(4, &data_0210c980, 0, -1, 9);
    data_0210c900.mUnk_14 = v2;
    func_0202b014(v2, 0x80, 0x60, 1);
    data_0210c900.mUnk_14->mUnk_0e = 0;
    v3 = data_0210c900.mUnk_14;
    v3->mUnk_0c = v3->mUnk_0e;
    data_0210c900.mUnk_14->mUnk_1a = 0;
    data_0210c8fc = data_0210c8fc | 2;
    v4 = (struct Unk0210c8f0B *) func_0202f564((s32(*)()) func_02037d78, 0x15);
    data_0210c8f0 = v4;
    v4->mUnk_20 = a0;
    data_0210c8f0->mUnk_24 = 0;
    data_0210c8f0->mUnk_14 = (s32(*)()) func_02037cc4;
}

void func_02037f5c(char *a0) {
    struct Unk0210c8f0B *v1;
    s32 v2;
    struct Unk0210c8f0B *v3;

    v1 = data_0210c8f0;
    v2 = v1->mUnk_24;
    if ((v2 & 0x40) != 0) {
        v1->mUnk_24 = v2 & 0xffbf;
    } else if ((v2 & 4) != 0) {
        func_02037cf4(a0);
        return;
    }
    data_0210c8f0->mUnk_1c = a0;
    v3 = data_0210c8f0;
    v3->mUnk_24 = v3->mUnk_24 | 4;
    data_0210c900.mUnk_14->mUnk_1a = 0x1f;
}

void func_02037f40(void) {
    struct Unk0210c8f0B *v1;

    v1 = data_0210c8f0;
    v1->mUnk_24 = v1->mUnk_24 | 8;
}

void func_02037d78(void) {
    s32 v1;
    struct Unk0210c8f0B *v2;
    struct Unk0210bc6c *v3;
    s32 v4;
    u16 v5;
    struct Unk0210bc6c *v6;
    struct Unk0210bc6c *v7;
    struct Unk0210c8f0B *v8;
    struct Unk0210c8f0B *v9;
    struct Unk0210c8f0B *v10;
    struct Unk0210bc6c *v11;
    struct Unk0210bc6c *v12;
    struct Unk0210bc6c *v13;
    struct Unk0210bc6c *v14;

    v1 = data_0210c8f0->mUnk_24;
    if ((v1 & 8) != 0 && (v1 & 0x40) == 0) {
        if ((v1 & 0x10) != 0) {
            func_0202dcb0(4, data_0210c8ec);
            v2 = data_0210c8f0;
            v2->mUnk_24 = v2->mUnk_24 & 0xffef;
        }
        v3 = data_0210c900.mUnk_14;
        v4 = v3->mUnk_0c - 0x199;
        if (v4 >= 0) {
            v5 = v4;
        } else {
            v5 = 0;
        }
        v3->mUnk_0c = v5;
        v6 = data_0210c900.mUnk_14;
        v6->mUnk_0e = v6->mUnk_0c;
        v7 = data_0210c900.mUnk_14;
        if (v7->mUnk_0c != 0) {
            return;
        }
        v7->mUnk_1a = 0;
        v8 = data_0210c8f0;
        v8->mUnk_24 = v8->mUnk_24 & 0xfff7;
        v9 = data_0210c8f0;
        v9->mUnk_24 = v9->mUnk_24 & 0xfffb;
        v10 = data_0210c8f0;
        v10->mUnk_24 = v10->mUnk_24 | 0x40;
        return;
    }
    if ((v1 & 4) == 0) {
        return;
    }
    if ((v1 & 0x10) != 0) {
        return;
    }
    v11 = data_0210c900.mUnk_14;
    v11->mUnk_0c = v11->mUnk_0c + 0x199;
    v12 = data_0210c900.mUnk_14;
    v12->mUnk_0e = v12->mUnk_0c;
    v13 = data_0210c900.mUnk_14;
    if (v13->mUnk_0c < 0x1000) {
        return;
    }
    v13->mUnk_0e = 0x1000;
    v14 = data_0210c900.mUnk_14;
    v14->mUnk_0c = v14->mUnk_0e;
    data_0210c8ec = func_0202d308(4, 0x1e, 0x7a, 0, data_0210c8f0->mUnk_20, (u8 *) data_0210c8f0->mUnk_1c, 0, 0xe, 0);
    data_0210c8f0->mUnk_24 |= 0x10;
}

void func_02037cf4(char *a0) {
    if ((data_0210c8f0->mUnk_24 & 0x10) == 0) {
        return;
    }
    func_0202dcb0(4, data_0210c8ec);
    data_0210c8ec = func_0202d308(4, 0x1e, 0x7a, 0, data_0210c8f0->mUnk_20, (u8 *) a0, 0, 0xe, 0);
}

void func_02037cc4(void) {
    func_0202dcb0(4, data_0210c8ec);
    func_0202e5e0(&data_0210c980);
}

void func_02037cb8(void) {
    func_0202f368();
}

void func_02037c34(void) {
    s32 v1;
    struct Unk0206dd7c **v2;

    v1 = 0;
    v2 = (struct Unk0206dd7c **) &data_0210c900;
    data_0210c8f4 = v1;
    do {
        func_0202b1a0(v2);
        v1++;
        v2++;
    } while (v1 < 6);
    if ((data_0210c8fc & 2) != 0) {
        func_0202e5e0(&data_0210c980);
    }
    func_0202e5e0(&data_0210c9e8);
    func_0202e5e0(&data_0210c918);
    data_0210c8fc = 0;
}

void func_02037b8c(void) {
    if ((data_0210c8fc & 1) != 0) {
        func_0202b1a0((struct Unk0206dd7c **) data_0210c904);
    }
    if ((data_0210c8fc & 2) != 0) {
        func_0202b1a0((struct Unk0206dd7c **) data_0210c914);
        if ((data_0210c8f0->mUnk_24 & 0x10) != 0) {
            func_0202dcb0(4, data_0210c8ec);
        }
    }
    func_0202b1a0((struct Unk0206dd7c **) (&data_0210c900));
    func_0202b1a0((struct Unk0206dd7c **) data_0210c908);
    func_0202b1a0((struct Unk0206dd7c **) data_0210c90c);
    func_0202b1a0((struct Unk0206dd7c **) data_0210c910);
}
