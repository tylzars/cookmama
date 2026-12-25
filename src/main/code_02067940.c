#include "main/code_02067940.h"
#include "main/code_02000b44.h"
#include "main/code_020166d8.h"
#include "main/code_020194b8.h"
#include "main/code_0201a04c.h"
#include "main/code_0201d884.h"
#include "main/code_02020c84.h"
#include "main/code_0202ae20.h"
#include "main/code_0202bb04.h"
#include "main/code_0202ec14.h"
#include "main/code_02033f08.h"
#include "main/code_02037b8c.h"
#include "main/code_020552c0.h"
#include "main/code_02066cf4.h"
#include "main/code_0206ce88.h"
#include "main/code_0206da6c.h"
#include "main/code_0206e6a4.h"

void (*data_02112eec)();
s32 data_02112ef0;
struct Unk020be37c *data_02112ef4;
struct Unk020d34c4 data_02112ef8;
struct Unk020d34c4 data_02112fc8[1];

char *data_020be46c[5][12][2] = {
    {
        {"Salt & Pepper", "Soy sauce"},
        {"Salt & Pepper", "Curry powder"},
        {"Ketchup", "FALSE"},
        {"Ketchup", "FALSE"},
        {"Salt & Pepper", "FALSE"},
        {"FALSE", "FALSE"},
        {"Chili sauce", "Potato starch"},
        {"Wine", "Tomato puree"},
        {"FALSE", "FALSE"},
        {"FALSE", "FALSE"},
        {"Salt & Pepper", "Soy sauce"},
        {"Salt & Pepper", "Soy sauce"},
    },
    {
        {"Salt & Pepper", "Soy sauce"},
        {"Salt & Pepper", "Curry powder"},
        {"Ketchup", "FALSE"},
        {"Ketchup", "FALSE"},
        {"Salt & Pepper", "FALSE"},
        {"FALSE", "FALSE"},
        {"Chili sauce", "Potato starch"},
        {"Wine", "Tomato puree"},
        {"FALSE", "FALSE"},
        {"FALSE", "FALSE"},
        {"Salt & Pepper", "Soy sauce"},
        {"Salt & Pepper", "Soy sauce"},
    },
    {
        {"Salt & Pepper", "Soy sauce"},
        {"Salt & Pepper", "Curry powder"},
        {"Ketchup", "FALSE"},
        {"Ketchup", "FALSE"},
        {"Salt & Pepper", "FALSE"},
        {"FALSE", "FALSE"},
        {"Chili sauce", "Potato starch"},
        {"Wine", "Tomato puree"},
        {"FALSE", "FALSE"},
        {"FALSE", "FALSE"},
        {"Salt & Pepper", "Soy sauce"},
        {"Salt & Pepper", "Soy sauce"},
    },
    {
        {"Salt & Pepper", "Soy sauce"},
        {"Salt & Pepper", "Curry powder"},
        {"Ketchup", "FALSE"},
        {"Ketchup", "FALSE"},
        {"Salt & Pepper", "FALSE"},
        {"FALSE", "FALSE"},
        {"Chili sauce", "Potato starch"},
        {"Wine", "Tomato puree"},
        {"FALSE", "FALSE"},
        {"FALSE", "FALSE"},
        {"Salt & Pepper", "Soy sauce"},
        {"Salt & Pepper", "Soy sauce"},
    },
    {
        {"Salt & Pepper", "Soy sauce"},
        {"Salt & Pepper", "Curry powder"},
        {"Ketchup", "FALSE"},
        {"Ketchup", "FALSE"},
        {"Salt & Pepper", "FALSE"},
        {"FALSE", "FALSE"},
        {"Chili sauce", "Potato starch"},
        {"Wine", "Tomato puree"},
        {"FALSE", "FALSE"},
        {"FALSE", "FALSE"},
        {"Salt & Pepper", "Soy sauce"},
        {"Salt & Pepper", "Soy sauce"},
    },
};

void func_02068368(void) {
    struct Unk02067e54V *v1 = GetCurrentTask();
    s32 v2;
    s32 v3;
    s32 v4;
    s32 v8;
    s32 v9;
    s32 v12;
    s16 b24[3] = {0xe, 0x20, 0xe};
    s16 b30[3] = {0x77, 0x63, 0x6c};
    s32 b36[3] = {8, 11, 13};

    v1->mUnk_1c[0] = func_0202b024(1, &data_02112ef8, 2, -1, 0);
    v1->mUnk_1c[0]->mUnk_06 = 0x80;
    v1->mUnk_1c[0]->mUnk_08 = 0x48;
    v1->mUnk_1c[0]->mUnk_0a = 0x32;
    v1->mUnk_1c[1] = func_0202b024(1, &data_02112ef8, 5, -1, 0);
    v1->mUnk_1c[1]->mUnk_06 = 0x80;
    v1->mUnk_1c[1]->mUnk_08 = 0x48;
    v1->mUnk_1c[1]->mUnk_0a = 0x2d;
    v1->mUnk_1c[2] = func_0202b024(1, data_02112f60, 0, 2, 0);
    v1->mUnk_1c[2]->mUnk_06 = 0x80;
    v1->mUnk_1c[2]->mUnk_08 = 0x48;
    v1->mUnk_1c[2]->mUnk_0a = 0x2b;
    v1->mUnk_1c[3] = func_0202b024(1, data_02112fc8, 0, -1, 0);
    v1->mUnk_1c[3]->mUnk_06 = 0x80;
    v1->mUnk_1c[3]->mUnk_08 = 0x40;
    v1->mUnk_1c[3]->mUnk_0a = 0x1e;
    for (v2 = 0, v3 = 4, v4 = 5; v2 < 3; v2++) {
        v8 = b36[v2];
        v1->mUnk_1c[v3] = func_0202b024(1, &data_02112ef8, 0, v8, 0x10);
        v9 = b24[v2];
        v1->mUnk_1c[v3]->mUnk_06 = 0x80 - v9;
        v12 = b30[v2];
        v1->mUnk_1c[v3]->mUnk_08 = v12;
        v1->mUnk_1c[v3]->mUnk_0a = v2 == 0 ? 0x28 : 0x37;
        v1->mUnk_1c[v4] = func_0202b024(1, &data_02112ef8, 0, v8, 0);
        v1->mUnk_1c[v4]->mUnk_06 = v9 + 0x80;
        v1->mUnk_1c[v4]->mUnk_08 = v12;
        v1->mUnk_1c[v4]->mUnk_0a = v2 == 0 ? 0x28 : 0x37;
        v3 += 2;
        v4 += 2;
    }
}

void func_020682a8(void) {
    struct Unk02067e54V *v1;
    s32 v2;
    s32 v3;

    v1 = GetCurrentTask();
    if (func_0201e140() != 0) {
        return;
    }
    func_02038384(1);
    PlaySoundEffect(0x27);
    func_0206de68(0x80, 0x88, 0, 0);
    v2 = 0;
    v3 = 0x20;
    do {
        if (data_02112ef4->mUnk_04[v2].mUnk_02 != 0) {
            func_0206d8ac(v2, data_02112f60, 0xe0, v3, v2);
            v1->mUnk_58++;
        }
        v2++;
        v3 += 0x30;
    } while (v2 < 2);
    v1->mUnk_00 = func_02067e54;
}

void func_02067e54(void) {
    struct Unk02067e54V *v1;
    struct Unk0211399c *v2;
    u32 v3;
    s32 v4;
    u32 v5;
    s32 v6;
    s32 v7;
    s32 v8;
    s32 v9;
    s32 v10;
    s32 v11;
    s32 v12;
    s32 v13;
    s32 v14;
    struct Unk02067940X *v15;
    s32 v16;
    s32 v17;
    s32 v18;
    s32 v19;
    s32 v20;
    s32 v21;

    v1 = GetCurrentTask();
    v2 = func_0206e770();
    if (v2->mUnk_04 == 1) {
        v3 = v2->mUnk_00;
        if (v3 >= 0x60 && v3 <= 0xa0) {
            v4 = v1->mUnk_44;
            if (v4 == 0) {
                v5 = v2->mUnk_02;
                if (v5 >= 0x60 && v5 <= 0xb8) {
                    func_0206dc78(2);
                    v1->mUnk_44 = 1;
                }
            } else {
                v6 = v2->mUnk_02 - v1->mUnk_48;
                if (v4 == 1) {
                    if (v6 <= -2) {
                        v1->mUnk_44 = 2;
                    }
                } else if (v4 == 2 && v6 >= 2) {
                    v1->mUnk_44 = 4;
                    if (v1->mUnk_50 != 1) {
                        v7 = v1->mUnk_4c;
                        func_0202bfe4(v1->mUnk_1c[3], v7 / 0xf0);
                    } else {
                        v8 = v1->mUnk_4c;
                        func_0202bfe4(v1->mUnk_1c[3], v8 / 0xf0 + 4);
                    }
                    PlaySoundEffect(0x2b);
                }
            }
            v1->mUnk_48 = v2->mUnk_02;
        }
    } else if ((u32) (v1->mUnk_44 - 1) <= 1) {
        func_0206dc78(-1);
        v1->mUnk_44 = 0;
    }
    v9 = v1->mUnk_44;
    if (v9 == 4) {
        if (func_0202bdf4(v1->mUnk_1c[3]) == 1) {
            v10 = v1->mUnk_4c;
            func_02067bcc(-(v10 / 0xf0));
            PlaySoundEffect(0x29);
            func_0206dc78(-1);
            v1->mUnk_44 = 0;
            v1->mUnk_54 = 0;
            return;
        }
        v11 = v1->mUnk_54;
        if (v11 >= 0xa) {
            return;
        }
        v1->mUnk_54 = v11 + 1;
        v12 = v1->mUnk_54 << 0xf;
        v13 = data_0207c53c[v12 / 0xa >> 4].mUnk_00[0] * 0x18;
        v1->mUnk_1c[2]->mUnk_08 = 0x48 - v13 / 0x1000;
        v1->mUnk_1c[1]->mUnk_08 = v1->mUnk_1c[2]->mUnk_08;
        v1->mUnk_1c[0]->mUnk_08 = v1->mUnk_1c[1]->mUnk_08;
        v1->mUnk_1c[3]->mUnk_08 = v1->mUnk_1c[0]->mUnk_08 - 8;
        return;
    }
    if (v9 == 3) {
        return;
    }
    v14 = func_0206d7c8();
    if (v14 != -1) {
        func_020342ec((u8 *) data_020be46c[GetLanguage()][data_02112ef0][v14], 0x80);
        func_0206dc78(2);
        v15 = (struct Unk02067940X *) AddTask(func_02067af4, 0x11);
        v15->mUnk_20 = v1;
        v15->mUnk_24 = v14;
        v1->mUnk_44 = 3;
        v1->mUnk_58 = v1->mUnk_58 - 1;
    } else {
        v16 = v1->mUnk_4c;
        func_02067bcc(v16 / 0xf0);
        v17 = v1->mUnk_4c;
        if (v17 < 0x2d0) {
            v1->mUnk_4c = v17 + 1;
            if (v1->mUnk_4c == 0x2d0) {
                func_0206d788(0);
                func_0206d788(1);
                v18 = v1->mUnk_4c;
                func_02067bcc(-(v18 / 0xf0));
                func_0206dc78(2);
            }
            v19 = v1->mUnk_4c;
            if (v19 % 0xf0 == 0) {
                if (v19 / 0xf0 == 1) {
                    func_0206d76c(0);
                    func_0206d76c(1);
                }
                func_0202bda4(v1->mUnk_1c[3]);
                if (v1->mUnk_50 != 1) {
                    v20 = v1->mUnk_4c * 0xa;
                    func_0202c03c(v1->mUnk_1c[3], v20 / 0xf0);
                } else {
                    v21 = v1->mUnk_4c * 0xa;
                    func_0202c03c(v1->mUnk_1c[3], v21 / 0xf0 + 0x28);
                }
            }
        }
    }
    if (func_02038374() != 2 && v1->mUnk_4c != 0x2d0) {
        return;
    }
    func_02038384(0);
    v1->mUnk_00 = func_02067d80;
}

void func_02067d80(void) {
    struct Unk02067e54V *v1;
    s32 v2;
    s32 v3;
    s32 v4;

    v1 = GetCurrentTask();
    if (v1->mUnk_54 == 0) {
        if (v1->mUnk_58 == 0) {
            v2 = v1->mUnk_4c;
            v3 = v2 / 0xf0;
            if (v3 == 1) {
                func_02019818(0);
            } else if (v3 != 3) {
                func_02019818(1);
            } else {
                func_02019818(2);
            }
        } else {
            func_02019818(2);
        }
    }
    v4 = v1->mUnk_4c;
    func_02067bcc(v4 / 0xf0);
    v1->mUnk_54 = v1->mUnk_54 + 1;
    if (func_02019808() == 3) {
        data_02112eec = func_02019c34;
        v1->mUnk_10 = 1;
    }
}

static inline u16 func_02067bcc_inline(struct Unk021139dc *v1, u16 v2) {
    v1->mUnk_00 = v1->mUnk_04 * v1->mUnk_00 + v1->mUnk_08;
    if (v2 == 0) {
        return v1->mUnk_00 >> 0x10;
    }
    return (u32) ((v1->mUnk_00 >> 0x10) * v2) >> 0x10;
}

void func_02067bcc(s32 a0) {
    s32 v1;
    struct Unk02067e54V *v2;
    struct Unk0210bc6c *v9;
    s32 v5;
    s32 v6;
    s32 v7;
    s32 v8;
    s32 v4;

    v1 = a0;
    v2 = GetCurrentTask();
    if (v1 == 0) {
        return;
    }
    if (v1 > 0) {
        if (func_02067bcc_inline(func_0206eab8(), 0x14) != 0) {
            return;
        }
        v4 = 1;
    } else {
        v1 *= -1;
        v4 = 5;
    }
    if (v1 == 3) {
        v5 = 7;
    } else {
        v5 = 6;
    }
    v6 = 0;
    if (v4 <= 0) {
        return;
    }
    v7 = 0;
    v8 = 0;
    do {
        v9 = func_0202b024(1, &data_02112ef8, v8, v5, 0x40);
        v9->mUnk_06 = v2->mUnk_1c[3]->mUnk_06 - ((u32) v2->mUnk_1c[3]->mUnk_14 >> 1) +
                      func_02067bcc_inline(func_0206eab8(), v2->mUnk_1c[3]->mUnk_14);
        v9->mUnk_08 = v2->mUnk_1c[3]->mUnk_08 - ((u32) v2->mUnk_1c[3]->mUnk_16 >> 1) +
                      func_02067bcc_inline(func_0206eab8(), v2->mUnk_1c[3]->mUnk_16);
        v6++;
        v9->mUnk_0a = v7;
    } while (v6 < v4);
}

void func_02067af4(void) {
    struct Unk02067940X *v1;
    s32 v2;

    v1 = GetCurrentTask();
    v2 = v1->mUnk_24;
    if (data_02112ef4->mUnk_04[v2].mUnk_02 == 2) {
        v1->mUnk_1c = func_0202b024(1, data_02112f60, 0, 1, 0);
        v1->mUnk_1c->mUnk_06 = 0x80;
        v1->mUnk_1c->mUnk_08 = 0x48;
        v1->mUnk_1c->mUnk_0a = 0x14;
    } else {
        v1->mUnk_1c = func_0202b024(1, data_02112f60, v2 + 2, -1, 0);
        v1->mUnk_1c->mUnk_06 = 0x80;
        v1->mUnk_1c->mUnk_08 = -0x10;
        v1->mUnk_1c->mUnk_0a = 0x14;
        PlaySoundEffect(0x19);
    }
    v1->mUnk_00 = func_02067940;
}

void func_02067940(void) {
    struct Unk02067940X *v1;
    s32 v2;
    s32 v3;
    struct Unk02067e54V *v4;
    s32 v5;
    s32 v6;
    struct Unk02067e54V *v7;
    s32 v8;

    v1 = GetCurrentTask();
    v1->mUnk_28 = v1->mUnk_28 + 1;
    v2 = v1->mUnk_28;
    if (v2 <= 0x1e) {
        if (data_02112ef4->mUnk_04[v1->mUnk_24].mUnk_02 == 2) {
            return;
        }
        v3 = ((s16 *) data_0207c53c)[((v2 << 0xe) / 0x1e >> 4 << 1) + 1] * 0x58;
        v1->mUnk_1c->mUnk_08 = 0x48 - v3 / 0x1000;
        return;
    }
    if (data_02112ef4->mUnk_04[v1->mUnk_24].mUnk_00 == 0) {
        v4 = v1->mUnk_20;
        if (v4->mUnk_50 != 1) {
            v5 = v4->mUnk_4c;
            func_0202bfe4(v4->mUnk_1c[3], v5 / 0xf0);
        } else {
            v6 = v4->mUnk_4c;
            func_0202bfe4(v4->mUnk_1c[3], v6 / 0xf0 + 4);
        }
    } else {
        v7 = v1->mUnk_20;
        v8 = v7->mUnk_4c;
        func_0202bfe4(v7->mUnk_1c[3], v8 / 0xf0 + 7);
        v1->mUnk_20->mUnk_50 = 1;
    }
    func_0202b1a0(&v1->mUnk_1c);
    if (data_02112ef4->mUnk_04[v1->mUnk_24].mUnk_02 != 3) {
        v1->mUnk_10 = 1;
    } else {
        func_020678d8();
        v1->mUnk_00 = func_02067848;
        v1->mUnk_24 = 0;
        v1->mUnk_28 = 0;
    }
    v1->mUnk_20->mUnk_44 = 4;
}
