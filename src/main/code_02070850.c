#include "main/code_02070850.h"
#include "main/code_02000b44.h"
#include "main/code_020166d8.h"
#include "main/code_020194b8.h"
#include "main/code_0201a04c.h"
#include "main/code_0201d884.h"
#include "main/code_02020c84.h"
#include "main/code_0202a2a0.h"
#include "main/code_0202ae20.h"
#include "main/code_0202bb04.h"
#include "main/code_0202dfd8.h"
#include "main/code_0202ec14.h"
#include "main/code_020312f0.h"
#include "main/code_02033f08.h"
#include "main/code_02037b8c.h"
#include "main/code_020552c0.h"
#include "main/code_02060ab8.h"
#include "main/code_0206ce88.h"
#include "main/code_0206e6a4.h"
#include "main/code_0206fccc.h"

s32 data_020bf654 = 1;
void (*data_02113b60)();
struct Unk020d34c4 data_02113b6c;
struct Unk020d34c4 data_02113bd4;
struct Unk020d34c4 data_02113c3c;
struct Unk020d34c4 data_02113ca4;
struct Unk020d34c4 data_02113d0c;
struct Unk020d34c4 data_02113d74;

char *data_020bf978[1][24][4] = {
    {
        {"", "", "", ""},
        {"", "", "", ""},
        {"", "", "", "Sauce"},
        {"", "", "", ""},
        {"", "", "", "Sauce"},
        {"", "", "", ""},
        {"", "", "", ""},
        {"", "", "", ""},
        {"", "", "", ""},
        {"", "", "", ""},
        {"", "Salt & Pepper", "Wine", ""},
        {"", "", "", ""},
        {"", "", "", ""},
        {"", "", "", "Salt"},
        {"", "", "", ""},
        {"", "", "", ""},
        {"", "", "", ""},
        {"", "", "", ""},
        {"", "", "Salt & Pepper", "Wine"},
        {"", "", "Salt & Pepper", ""},
        {"", "", "", ""},
        {"", "", "", ""},
        {"", "", "", ""},
        {"", "", "", ""},
    },
};

s32 data_02113b64;
s32 data_02113b68;

void func_020714d8(void) {
    s32 v2;
    struct Unk020d34c4 *v1;

    v1 = &data_02113b6c;
    v2 = 0;
    do {
        ReleasePictureFiles(v1);
        v2++;
        v1++;
    } while (v2 < 6);
}

void func_020713c0(void) {
    void (**v1)();
    s32 v2;
    struct Unk020bfaf8 *v3;
    s32 v4;
    s32 v5;
    struct Unk020713c0Y *v6;
    s32 v7;

    v1 = GetCurrentTask();
    func_02019b4c(&data_02113ca4);
    func_02034394(&data_02113d0c, &data_02113d74);
    AddTask(func_02038288, 0x15);
    func_02038394(0xe10);
    v2 = 0;
    v3 = data_02113b5c;
    data_02113b68 = v2;
    data_02113b64 = v2;
    do {
        v4 = v3->mUnk_06[v2];
        if (v4 != -1) {
            v2++;
            if (v4 >= 8) {
                data_02113b64 = data_02113b64 + 1;
            } else {
                data_02113b68 = data_02113b68 + 1;
            }
        } else {
            break;
        }
    } while (v2 < 4);
    func_02071288();
    v5 = 0;
    do {
        if (data_02113b68 == 0) {
            break;
        }
        v6 = (struct Unk020713c0Y *) AddTask(func_02070850, 0x11);
        v6->mUnk_24 = v1;
        v6->mUnk_28 = v5;
        v7 = v5 % data_02113b68;
        v5++;
        v6->mUnk_2c = v7;
    } while (v5 < 0x1e);
    *v1 = func_02071160;
}

void func_02071288(void) {
    struct Unk02060ab8Y *v1;
    s32 v2;
    s32 v3;
    s32 v4;
    s32 v5;
    struct Unk0210bc6c *v6;

    v1 = GetCurrentTask();
    v1->mUnk_1c = func_0202b024(1, &data_02113b6c, 2, -1, 0);
    v1->mUnk_1c->mUnk_06 = 0x80;
    v1->mUnk_1c->mUnk_08 = 0x58;
    v1->mUnk_1c->mUnk_0a = 0x3f;
    v1->mUnk_20 = func_0202b024(1, &data_02113b6c, 3, -1, 0);
    v1->mUnk_20->mUnk_06 = 0x28;
    v1->mUnk_20->mUnk_08 = 0xa8;
    v1->mUnk_20->mUnk_0a = 0xa;
    v2 = data_02113b68;
    v3 = 0;
    v4 = 0x20 - v2 * 6;
    v5 = v4 / 2 + 3 << 3;
    if (v2 <= 0) {
        return;
    }
    do {
        v6 = func_0202b024(4, &data_02113c3c, data_02113b5c->mUnk_06[v3], -1, 0);
        v6->mUnk_06 = v5;
        v6->mUnk_08 = 0xa8;
        v6->mUnk_0a = 1;
        v3++;
        v5 += 0x30;
    } while (v3 < data_02113b68);
}

void func_02071160(void) {
    void (**v1)();
    s32 v2;
    s32 v3;
    s32 v4;
    s32 v5;
    s32 v6;

    v1 = GetCurrentTask();
    if (func_0201e140() != 0) {
        return;
    }
    v2 = 0;
    if (data_02113b68 > 0) {
        v3 = 0x20;
        do {
            func_0206d914(v2, &data_02113bd4, 0xe0, v3, data_02113b5c->mUnk_06[v2]);
            v2++;
            v3 += 0x20;
        } while (v2 < data_02113b68);
    }
    for (v4 = 0; v4 < data_02113b64; v4++) {
        v5 = v4 + data_02113b68;
        v6 = data_02113b5c->mUnk_06[v5] != 0x1f ? 6 : 7;
        func_0206d8ac(v5, &data_02113bd4, 0xe0, (v5 << 5) + 0x20, v6);
    }
    func_02038384(1);
    PlaySoundEffect(0x35);
    *v1 = func_02070d0c;
}

void func_02070d0c(void) {
    struct Unk02070d0cX *v1;
    struct Unk0211399c *v2;
    s32 v3;
    s32 v4;
    s32 v5;
    s32 v6;
    s32 v7;
    struct Unk0210bc6c *v8;
    struct Task *v9;
    s32 v10;
    s32 v11;
    s32 v12;
    s32 v13;
    s32 v14;
    s32 v15;
    s32 v16;
    struct Unk021139dc *v17;
    s32 v18;
    s32 v19;
    s32 v22;
    s32 v23;
    s32 v24;
    s32 v25;
    s32 v20;

    v1 = GetCurrentTask();
    v2 = func_0206e770();
    v3 = 0;
    v4 = func_0206d7c8();
    if (v4 >= 0) {
        if (v4 < data_02113b68) {
            v1->mUnk_54[v4] = 1;
            v1->mUnk_58 = v4 + 1;
            v1->mUnk_5c = 1;
            v1->mUnk_5a = v1->mUnk_5a + 1;
            v5 = data_02113b64;
            if (v5 != 0 && v1->mUnk_5a == data_02113b68) {
                v6 = 0;
                if (v5 > 0) {
                    do {
                        func_0206d76c(v6 + data_02113b68);
                        v6++;
                    } while (v6 < data_02113b64);
                }
            }
        } else {
            v1->mUnk_5a = v1->mUnk_5a + 1;
            v7 = data_02113b5c->mUnk_06[v4] == 0x1f ? 0x1f : 0x1e;
            v8 = func_0202b024(1, &data_02113bd4, 0, v7, 0x40);
            v8->mUnk_06 = 0x80;
            v8->mUnk_08 = 0x60;
            v8->mUnk_0a = 0xa;
            if (data_02113b5c->mUnk_06[v4] != 0x1f) {
                v9 = AddTask(func_0206fdf0, 0x11);
                v10 = data_02113b5c->mUnk_06[v4] == 0x20;
                v9->mUnk_24 = v10;
            } else {
                PlaySoundEffect(0x33);
            }
            func_020342ec((u8 *) data_020bf978[GetLanguage()][data_020bf654][v4], 0x18);
        }
    }
    if (v2->mUnk_04 == 1) {
        if (v1->mUnk_60 == 0) {
            v1->mUnk_60 = 1;
            v12 = v2->mUnk_00 - 0x80;
            v11 = v2->mUnk_02 - v1->mUnk_1c->mUnk_08;
            if (v12 * v12 + v11 * v11 < 0x1000) {
                PlaySoundEffect(0x48);
            }
        } else {
            v14 = v1->mUnk_62 - v2->mUnk_00;
            v13 = v1->mUnk_64 - v2->mUnk_02;
            v15 = (v14 * v14 + v13 * v13) * 0x64;
            v1->mUnk_5e = v15 / 0x40;
        }
        v1->mUnk_62 = v2->mUnk_00;
        v1->mUnk_64 = v2->mUnk_02;
    } else {
        v1->mUnk_60 = 0;
    }
    if (data_02113b5c->mUnk_00 == 0 && ((v16 = v1->mUnk_5a) > 1 || (v16 == 1 && v1->mUnk_5c == 0))) {
        if (v1->mUnk_66 == 0) {
            v17 = func_0206eab8();
            v17->mUnk_00 = v17->mUnk_04 * v17->mUnk_00 + v17->mUnk_08;
            v18 = (u16) ((u32) ((v17->mUnk_00 >> 0x10) * 2) >> 0x10) == 0 ? 0x800 : 0x1000;
            v1->mUnk_68 = v18;
        }
        v1->mUnk_66 = v1->mUnk_66 + v1->mUnk_68;
        v1->mUnk_6c = v1->mUnk_1c->mUnk_08;
        v19 = ((struct Unk02070d0cS *) data_0207c53c)[v1->mUnk_66 >> 4].mUnk_00 << 3;
        v1->mUnk_1c->mUnk_08 = v19 / 0x1000 + 0x58;
        v1->mUnk_6c = v1->mUnk_1c->mUnk_08 - v1->mUnk_6c;
    }
    for (v20 = 0; v20 < data_02113b68; v20++) {
        v22 = v1->mUnk_54[v20];
        if (v22 != 0) {
            if (v22 == 1) {
                v1->mUnk_44[v20] = v1->mUnk_44[v20] + 1;
                v23 = v1->mUnk_44[v20];
                v24 = data_020bf708[data_02113b5c->mUnk_0e[v20]];
                if (v23 > v24 << 2) {
                    if (v23 >= (v24 << 2) + 0x14) {
                        v1->mUnk_44[v20] = v24 << 2;
                    }
                } else if (v23 % v24 == 0 && (v25 = v23 / v24) >= 2) {
                    func_02070b6c(v20, v25 - 2);
                }
            } else {
                v1->mUnk_54[v20] = 1;
            }
        }
    }
    if (func_0202ac30(v1->mUnk_20, 0) != 0) {
        PlaySoundEffect(1);
        func_0202c03c(v1->mUnk_20, 4);
        v3 = 1;
    }
    if (func_02038374() != 2 && v3 != 1) {
        return;
    }
    func_02038384(0);
    v1->mUnk_00 = func_02070c50;
}

void func_02070c50(void) {
    struct Unk02070c50Z *v1;
    s32 v2;

    v1 = GetCurrentTask();
    if (v1->mUnk_3c == 0) {
        if (v1->mUnk_5a == data_02113b68 + data_02113b64) {
            v2 = v1->mUnk_40;
            if (v2 == 0x1e) {
                func_02019818(0);
            } else if (v2 + v1->mUnk_42 == 0x1e) {
                func_02019818(1);
            } else {
                func_02019818(2);
            }
        } else {
            func_02019818(2);
        }
    }
    v1->mUnk_3c = v1->mUnk_3c + 1;
    if (func_02019808() == 3) {
        data_02113b60 = func_02019c34;
        v1->mUnk_10 = 1;
    }
}

void func_02070b6c(s32 a0, s32 a1) {
    struct Unk02070b6cY *v1;
    s32 v4;

    v1 = GetCurrentTask();
    func_0202b1a0(&v1->mUnk_1c[a0 + 2]);
    if (a1 == 0) {
        a1 = 6;
        PlaySoundEffect(9);
    } else if (a1 == 1) {
        a1 = 7;
        PlaySoundEffect(8);
    } else {
        a1 = 8;
        PlaySoundEffect(0xa);
    }
    v4 = 0x20 - data_02113b68 * 6;
    v4 = v4 / 2 + 3;
    v1->mUnk_1c[a0 + 2] = func_0202b024(4, func_020383b0(), 0, a1, 0);
    v1->mUnk_1c[a0 + 2]->mUnk_06 = a0 * 0x30 + (v4 << 3) - 8;
    v1->mUnk_1c[a0 + 2]->mUnk_08 = 0xc0;
    v1->mUnk_1c[a0 + 2]->mUnk_0a = 0;
}

void func_02070850(void) {
    struct Unk02070850Y *v1;
    s32 v2;
    struct Unk021139dc *v3;
    s32 v4;
    struct Unk021139dc *v5;
    u16 v6;
    struct Unk021139dc *v7;
    struct Unk021139dc *v8;
    s32 v9;
    s32 v10;
    s32 v11;
    struct Unk021139dc *v12;
    struct Unk021139dc *v13;
    s32 v14;

    v1 = GetCurrentTask();
    if (data_02113b68 + data_02113b64 == 1) {
        v3 = func_0206eab8();
        v3->mUnk_00 = v3->mUnk_04 * v3->mUnk_00 + v3->mUnk_08;
        v2 = data_02113b5c->mUnk_06[v1->mUnk_2c] + (u16) ((u32) ((v3->mUnk_00 >> 0x10) * 3) >> 0x10);
    } else {
        v2 = data_02113b5c->mUnk_06[v1->mUnk_2c];
    }
    v1->mUnk_30 = v2;
    v4 = data_02113b5c->mUnk_02;
    if (v4 == 0xa || (v4 == 0x13 && v1->mUnk_2c == 0)) {
        v1->mUnk_1c = func_0202b024(1, &data_02113bd4, 0x21, -1, 3);
        v7 = func_0206eab8();
        v7->mUnk_00 = v7->mUnk_04 * v7->mUnk_00 + v7->mUnk_08;
        v6 = (u16) ((u32) ((v7->mUnk_00 >> 0x10) * 0x10) >> 0x10);
    } else {
        v1->mUnk_1c = func_0202b024(1, &data_02113bd4, v1->mUnk_30 * 5 + 8, -1, 3);
        v5 = func_0206eab8();
        v5->mUnk_00 = v5->mUnk_04 * v5->mUnk_00 + v5->mUnk_08;
        v6 = (u32) ((v5->mUnk_00 >> 0x10) * 0x30) >> 0x10;
    }
    v8 = func_0206eab8();
    v8->mUnk_00 = v8->mUnk_04 * v8->mUnk_00 + v8->mUnk_08;
    v9 = (u16) ((u32) ((v8->mUnk_00 >> 0x10) * 0xffff) >> 0x10) >> 4 << 1;
    v10 = v6 * ((s16 *) data_0207c53c)[v9 + 1];
    v1->mUnk_1c->mUnk_06 = v10 / 0x1000 + 0x80;
    v11 = v6 * ((s16 *) data_0207c53c)[v9];
    v1->mUnk_1c->mUnk_08 = v11 / 0x1000 + 0x58;
    v1->mUnk_1c->mUnk_0a = 0xf;
    v12 = func_0206eab8();
    v12->mUnk_00 = v12->mUnk_04 * v12->mUnk_00 + v12->mUnk_08;
    v1->mUnk_1c->mUnk_10 = (u16) ((u32) ((v12->mUnk_00 >> 0x10) * 8) >> 0x10) * 0x2000;
    v1->mUnk_1c->mUnk_1a = 0;
    v1->mUnk_20 = func_0202b024(1, &data_02113bd4, 0, v1->mUnk_30 * 6 + 5, 2);
    v1->mUnk_20->mUnk_06 = v1->mUnk_1c->mUnk_06;
    v1->mUnk_20->mUnk_08 = v1->mUnk_1c->mUnk_08;
    v1->mUnk_20->mUnk_0a = 0x3e;
    v1->mUnk_20->mUnk_10 = v1->mUnk_1c->mUnk_10;
    v1->mUnk_20->mUnk_1a = 0;
    v13 = func_0206eab8();
    v13->mUnk_00 = v13->mUnk_04 * v13->mUnk_00 + v13->mUnk_08;
    v14 = (u16) ((u32) ((v13->mUnk_00 >> 0x10) * 2) >> 0x10) == 0 ? 1 : -1;
    v1->mUnk_38 = v14;
    v1->mUnk_00 = func_020706b4;
}
