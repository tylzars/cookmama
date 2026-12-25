#include "main/code_020717b0.h"
#include "code_020084c8.h"
#include "main/code_02000b44.h"
#include "main/code_020187d8.h"
#include "main/code_020194b8.h"
#include "main/code_0201a04c.h"
#include "main/code_0202ae20.h"
#include "main/code_0202bb04.h"
#include "main/code_0202c648.h"
#include "main/code_0202d308.h"
#include "main/code_0202ec14.h"
#include "main/code_02037b8c.h"
#include "main/code_020590d4.h"
#include "main/code_0206da6c.h"
#include "main/code_0206e6a4.h"
#include "main/code_0206fccc.h"
#include "main/code_02070850.h"
#include "main/code_0207150c.h"
#include "main/code_02071790.h"
#include "main/code_02072074.h"

struct Unk020bfaf8 data_020bfaf8[24] = {
    {1, 0, 19, {2, 0, 3, 1}, {0, 0, 0, 1, 0}, {"", "", "", ""}},
    {0, 1, 10, {0, -1, -1, -1}, {3, 2, 2, 2, 0}, {"", "", "", ""}},
    {0, 2, 11, {3, 0, 2, 32}, {1, 2, 3, 2, 0}, {"", "", "", "\x82\xbd\x82\xea"}},
    {0, 3, 16, {1, 3, 0, -1}, {1, 2, 2, 2, 0}, {"", "", "", ""}},
    {0, 4, 20, {0, 1, 3, 32}, {1, 3, 3, 2, 0}, {"", "", "", "\x82\xbd\x82\xea"}},
    {1, 5, 21, {0, 1, 2, 3}, {0, 0, 0, 0, 0}, {"", "", "", ""}},
    {1, 6, 12, {4, 0, 2, -1}, {0, 0, 0, 2, 0}, {"", "", "", ""}},
    {1, 7, 12, {0, 1, 2, 3}, {0, 0, 0, 1, 0}, {"", "", "", ""}},
    {1, 8, 15, {1, 3, 2, -1}, {0, 2, 2, 2, 0}, {"", "", "", ""}},
    {0, 9, 18, {0, 2, -1, -1}, {0, 2, 2, 2, 0}, {"", "", "", ""}},
    {0,
     10,
     13,
     {0, 31, 30, -1},
     {1, 2, 2, 2, 0},
     {"", "\x82\xb5\x82\xa8\x81\x41\x82\xb1\x82\xb5\x82\xe5\x82\xa4", "\x83\x8f\x83\x43\x83\x93", ""}},
    {0, 11, 16, {4, 2, 0, -1}, {1, 2, 2, 2, 0}, {"", "", "", ""}},
    {0, 12, 14, {1, 3, -1, -1}, {3, 3, 2, 2, 0}, {"", "", "", ""}},
    {0, 15, 23, {1, 0, 2, 31}, {0, 3, 3, 2, 0}, {"", "", "", "\x82\xb5\x82\xa8"}},
    {0, 16, 14, {1, 4, -1, -1}, {3, 3, 2, 2, 0}, {"", "", "", ""}},
    {0, 17, 14, {2, 1, -1, -1}, {2, 3, 2, 2, 0}, {"", "", "", ""}},
    {0, 19, 25, {0, 1, 2, -1}, {1, 3, 3, 2, 0}, {"", "", "", ""}},
    {0, 20, 17, {2, 3, 0, -1}, {2, 2, 3, 2, 0}, {"", "", "", ""}},
    {0,
     23,
     22,
     {0, 1, 31, 30},
     {2, 2, 2, 2, 0},
     {"", "", "\x82\xb5\x82\xa8\x81\x41\x82\xb1\x82\xb5\x82\xe5\x82\xa4", "\x83\x8f\x83\x43\x83\x93"}},
    {0,
     24,
     24,
     {1, 0, 31, -1},
     {0, 2, 2, 2, 0},
     {"", "", "\x82\xb5\x82\xa8\x81\x41\x82\xb1\x82\xb5\x82\xe5\x82\xa4", ""}},
    {0, 25, 18, {2, -1, -1, -1}, {2, 2, 2, 2, 0}, {"", "", "", ""}},
    {1, 26, 26, {0, 1, 2, 3}, {0, 0, 0, 3, 0}, {"", "", "", ""}},
    {0, 27, 12, {2, 5, -1, -1}, {0, 1, 2, 2, 0}, {"", "", "", ""}},
    {0, 28, 25, {0, 1, -1, -1}, {1, 3, 2, 2, 0}, {"", "", "", ""}},
};
s32 data_02113ddc;
struct Unk02071e7c *data_02113de4;
struct Unk020722b8S *data_02113de8;
struct Unk020d34c4 data_02113e54[1];
struct Unk020d34c4 data_02113ebc[1];
struct Unk020d34c4 data_02113f24[1];
struct Unk020d34c4 data_02113ff4[1];

char *data_020c1fb4[16][5] = {
    {"Minced meat", "Minced meat", "Minced meat", "Minced meat", "Minced meat"},
    {"Minced meat", "Minced meat", "Minced meat", "Minced meat", "Minced meat"},
    {"Flour", "Flour", "Flour", "Flour", "Flour"},
    {"Beaten egg", "Beaten egg", "Beaten egg", "Beaten egg", "Beaten egg"},
    {"Rice", "Rice", "Rice", "Rice", "Rice"},
    {"Minced shrimp ", "Minced shrimp ", "Minced shrimp ", "Minced shrimp ", "Minced shrimp "},
    {"Mayonnaise", "Mayonnaise", "Mayonnaise", "Mayonnaise", "Mayonnaise"},
    {"Chicken", "Chicken", "Chicken", "Chicken", "Chicken"},
    {"Boiled potato", "Boiled potato", "Boiled potato", "Boiled potato", "Boiled potato"},
    {"Flour", "Flour", "Flour", "Flour", "Flour"},
    {"Buckwheat flour", "Buckwheat flour", "Buckwheat flour", "Buckwheat flour", "Buckwheat flour"},
    {"Seeds", "Seeds", "Seeds", "Seeds", "Seeds"},
    {"Oyster sauce", "Oyster sauce", "Oyster sauce", "Oyster sauce", "Oyster sauce"},
    {"Whipped cream", "Whipped cream", "Whipped cream", "Whipped cream", "Whipped cream"},
    {"Ketchup", "Ketchup", "Ketchup", "Ketchup", "Ketchup"},
    {"Broth", "Broth", "Broth", "Broth", "Broth"},
};

void func_02072024(void) {
    struct Unk020722b8W *v1;
    s32 v2;
    s32 v3;

    v1 = GetCurrentTask();
    v2 = v1->mUnk_2c;
    if (v2 == 0x10) {
        return;
    }
    v1->mUnk_2c = v2 + 1;
    v3 = v1->mUnk_2c * 0x1f;
    v1->mUnk_24->mUnk_1a = 0x1f - v3 / 0x10;
}

void func_02071e7c(void) {
    struct Unk020722b8W *v1;
    s32 v2;
    struct Unk0210bc6c *v3;
    struct Unk0210bc6c *v4;
    const struct Unk0207c53c *v5;
    s32 v6;
    s32 v7;
    s32 v8;

    v1 = GetCurrentTask();
    v2 = v1->mUnk_2c;
    if (v2 == 0) {
        v3 = v1->mUnk_20;
        if (v3->mUnk_06 < 0x80) {
            v3->mUnk_04 = v3->mUnk_04 | 0x10;
        }
        if (data_02113de4[data_02113de8->mUnk_04[v1->mUnk_28]].mUnk_04 == 2) {
            func_0202bfe4(v1->mUnk_20, 0);
        } else {
            func_0202bfe4(v1->mUnk_20, 1);
        }
        v1->mUnk_2c = v1->mUnk_2c + 1;
        return;
    }
    if (v2 != 1) {
        return;
    }
    if (func_0202bdf4(v1->mUnk_20) == 0) {
        return;
    }
    func_0202bda4(v1->mUnk_20);
    v4 = v1->mUnk_20;
    v4->mUnk_04 = v4->mUnk_04 & ~0x10;
    func_0202c03c(v1->mUnk_20, data_02113de4[data_02113de8->mUnk_04[v1->mUnk_28]].mUnk_00);
    v5 = data_0207c53c;
    v6 = (u16) (0xc000 / (data_02113ddc + 1) * (v1->mUnk_28 + 1) - 0x2000) >> 4 << 1;
    v7 = -v5->mUnk_00[v6 + 1] * 0x60;
    v1->mUnk_20->mUnk_06 = v7 / 0x1000 + 0x80;
    v8 = -v5->mUnk_00[v6] * 0x60;
    v1->mUnk_20->mUnk_08 = v8 / 0x1000 + 0x88;
    v1->mUnk_20->mUnk_0a = 0xd;
    v1->mUnk_2c = v1->mUnk_2c + 1;
}

void func_02071cb8(void) {
    struct Unk020722b8W *v1;
    struct Unk0210bc6c *v2;
    struct Unk0210bc6c *v3;
    struct Unk0210bc6c *v4;
    s32 v5;
    struct Unk0210bc6c *v6;
    s32 v7;

    v1 = GetCurrentTask();
    if (v1->mUnk_2c == 0) {
        v2 = v1->mUnk_20;
        v2->mUnk_10 = v2->mUnk_06 < 0x80 ? 0x6000 : 0xa000;
        v3 = v1->mUnk_24;
        v3->mUnk_06 = v3->mUnk_06 + (v1->mUnk_20->mUnk_06 < 0x80 ? 8 : -8);
        v4 = v1->mUnk_24;
        v4->mUnk_08 = v4->mUnk_08 + 0x10;
    }
    v5 = v1->mUnk_2c;
    if (v5 < 0x20) {
        v1->mUnk_2c = v5 + 1;
        v6 = func_0202b024(1, data_02113e54, 1, -1, 4);
        v6->mUnk_06 = v1->mUnk_20->mUnk_06;
        v6->mUnk_08 = v1->mUnk_20->mUnk_08;
        return;
    }
    v1->mUnk_2c = 0;
    v7 = (u16) (0xc000 / (data_02113ddc + 1) * (v1->mUnk_28 + 1) - 0x2000) >> 4 << 1;
    v1->mUnk_20->mUnk_06 = -((s16 *) data_0207c53c)[v7 + 1] * 0x60 / 0x1000 + 0x80;
    v1->mUnk_20->mUnk_08 = -((s16 *) data_0207c53c)[v7] * 0x60 / 0x1000 + 0x88;
    v1->mUnk_20->mUnk_0a = 0xd;
    v1->mUnk_20->mUnk_10 = 0;
    v1->mUnk_24->mUnk_06 = v1->mUnk_20->mUnk_06;
    v1->mUnk_24->mUnk_08 = v1->mUnk_20->mUnk_08;
    v1->mUnk_24->mUnk_0a = 0xc;
    v1->mUnk_24->mUnk_0c = 0x1000;
    v1->mUnk_30 = 0;
    v1->mUnk_00 = func_020722b8;
}

void func_02071ba8(void) {
    struct Unk020722b8W *v1;
    const struct Unk0207c53c *v2;
    s32 v3;
    s32 v4;
    s32 v5;

    v1 = GetCurrentTask();
    v1->mUnk_2c = 0;
    v2 = data_0207c53c;
    v3 = (u16) (0xc000 / (data_02113ddc + 1) * (v1->mUnk_28 + 1) - 0x2000) >> 4 << 1;
    v4 = -v2->mUnk_00[v3 + 1] * 0x60;
    v1->mUnk_20->mUnk_06 = v4 / 0x1000 + 0x80;
    v5 = -v2->mUnk_00[v3] * 0x60;
    v1->mUnk_20->mUnk_08 = v5 / 0x1000 + 0x88;
    v1->mUnk_20->mUnk_0a = 0xd;
    v1->mUnk_20->mUnk_10 = 0;
    v1->mUnk_24->mUnk_06 = v1->mUnk_20->mUnk_06;
    v1->mUnk_24->mUnk_08 = v1->mUnk_20->mUnk_08;
    v1->mUnk_24->mUnk_0a = 0xc;
    v1->mUnk_24->mUnk_0c = 0x1000;
    v1->mUnk_30 = 0;
    v1->mUnk_00 = func_020722b8;
}

void func_02071af4(void) {
    struct Unk02071984X *v1;
    struct Unk02072ac8Z *v2;

    v1 = GetCurrentTask();
    v2 = v1->mUnk_24;
    v1->mUnk_1c =
        func_0202b024(4, data_02113ebc, data_02113de4[data_02113de8->mUnk_04[v2->mUnk_24[v2->mUnk_44]]].mUnk_00, -1, 0);
    v1->mUnk_1c->mUnk_06 = 0x48;
    v1->mUnk_1c->mUnk_08 = 0x88;
    v1->mUnk_1c->mUnk_0a = 1;
    func_0202bc6c(v1->mUnk_1c, 0xf, 0xf);
    v1->mUnk_00 = func_02071984;
}

void func_02071984(void) {
    struct Unk02071984X *v1;
    struct Unk02072ac8Z *v2;
    s32 v3;
    struct Unk0210bc6c *v4;
    s32 v5;
    s32 v6;
    s32 v7;

    v1 = GetCurrentTask();
    v2 = v1->mUnk_24;
    if (v2->mUnk_54 == 1) {
        v3 = v1->mUnk_2c;
        if (v3 < 0x3c) {
            v1->mUnk_2c = v3 + 1;
            if (v1->mUnk_2c > 0x14) {
                v4 = func_0202b024(4, data_02113ebc, 0, -1, 4);
                v4->mUnk_06 = v1->mUnk_1c->mUnk_06;
                v4->mUnk_08 = v1->mUnk_1c->mUnk_08;
            }
            func_0202bc6c(v1->mUnk_1c, 0, 0);
            return;
        }
        v5 = v2->mUnk_44;
        if (v5 == data_02113ddc) {
            v1->mUnk_10 = 1;
        } else {
            func_0202c03c(v1->mUnk_1c, data_02113de4[data_02113de8->mUnk_04[v2->mUnk_24[v5]]].mUnk_00);
        }
        v1->mUnk_24->mUnk_54 = 0;
        v1->mUnk_28 = 0;
        v1->mUnk_2c = 0;
        return;
    }
    if (v1->mUnk_28 >= 0xb4) {
        return;
    }
    if (func_02038374() == 0) {
        return;
    }
    v1->mUnk_28 = v1->mUnk_28 + 1;
    v6 = v1->mUnk_28 * 0xf;
    v7 = 0xf - v6 / 0xb4;
    func_0202bc6c(v1->mUnk_1c, v7, v7);
}

void *func_020718dc(void) {
    struct Unk0210bc6c *v1;

    func_0202d308(3, 0x80, 0xb0, 0, data_02113ff4, (u8 *) data_020c1fb4[data_02113de8->mUnk_00 - 0xa][GetLanguage()],
                  -1, 0x10, 1);
    v1 = func_0202b024(1, data_02113f24, 8, -1, 0);
    v1->mUnk_06 = 0x80;
    v1->mUnk_08 = 0xb0;
    return v1;
}

void func_020717ec(void) {
    struct Unk0202f834Z *v1;
    struct Unk020d3328 *v2;
    s32 v3;

    v1 = GetCurrentTask();
    v2 = func_020197fc();
    v3 = 0;
    data_020bf654 = 1;
    data_02113b60 = 0;
    for (; v3 < 0x18; v3++) {
        if (v2->mUnk_14 == data_020bfaf8[v3].mUnk_02) {
            data_020bf654 = v3;
        }
    }
    data_02113b5c = &data_020bfaf8[data_020bf654];
    func_020716e8();
    func_0207150c();
    AddTask(func_0202caf0, 0xff01);
    AddTask(func_0206e77c, 5);
    AddTask(func_0206e494, 5);
    AddCommonTasks(1);
    AddTask(func_020713c0, 0x10);
    v1->mUpdateCallback = func_020717b0;
    v1->mExitCallback = func_02071790;
    func_0202c1a0(1);
}

void func_020717b0(void) {
    struct Unk0202f834Z *v1;
    void (*v2)();

    v1 = GetCurrentTask();
    v2 = data_02113b60;
    if (v2 != 0) {
        v1->mNextSceneFunc = v2;
        v1->mUpdateCallback = FadeOutToNextScene;
        data_02113b60 = 0;
    }
}
