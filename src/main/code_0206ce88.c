#include "main/code_0206ce88.h"
#include "code_02003d08.h"
#include "code_02006440.h"
#include "main/code_02000b44.h"
#include "main/code_020187d8.h"
#include "main/code_020194b8.h"
#include "main/code_0201a04c.h"
#include "main/code_0201c690.h"
#include "main/code_0201d884.h"
#include "main/code_0202a2a0.h"
#include "main/code_0202ae20.h"
#include "main/code_0202bb04.h"
#include "main/code_0202dfd8.h"
#include "main/code_0202ec14.h"
#include "main/code_02037b8c.h"
#include "main/code_02043afc.h"

struct Unk02113844B *data_02113844[0xa];
struct PictureFiles data_0211386c[1];

char *data_020bedb8 = "data/yama/obj/MG002_ic00.NCLR";
char data_020bee5c[20] = "%02d_ic%02d.NCGR";
char data_020bee70[20] = "%02d_ic%02d.NCER";
char data_020bee84[20] = "%02d_ic%02d.NCLR";
struct Unk0206ce88X *data_02113798;
struct PictureFiles data_0211379c;
struct Unk02113804 *data_02113804[0x10];

void func_0206da44(struct Unk02113844B *a0) {
    FreePictureAndClearPointer(&a0->mUnk_20);
    data_02113844[a0->mUnk_2c] = 0;
}

void func_0206da04(struct Unk02113844B *a0) {
    FreePictureAndClearPointer(&a0->mUnk_20);
    if (a0->mUnk_2c == 0) {
        ReleasePictureFiles(data_0211386c);
    }
    data_02113844[a0->mUnk_2c] = 0;
}

void func_0206d914(s32 a0, void *a1, s32 a2, s32 a3, s32 a4) {
    if (a0 >= 0x10) {
        return;
    }
    if (data_02113804[a0]) {
        return;
    }
    data_02113804[a0] = (struct Unk02113804 *) AddTask(func_0206d734, 0x12);
    data_02113804[a0]->mUnk_1c = CreatePicture(1, a1, a4, -1, 1);
    data_02113804[a0]->mUnk_1c->mX = a2;
    data_02113804[a0]->mUnk_1c->mY = a3;
    data_02113804[a0]->mUnk_1c->mPriority = 0xa;
    data_02113804[a0]->mUnk_1c->mScaleY = 0;
    data_02113804[a0]->mUnk_1c->mScaleX = data_02113804[a0]->mUnk_1c->mScaleY;
    data_02113804[a0]->mUnk_20 = a0;
    data_02113804[a0]->mUnk_24 = a0 * 3;
    data_02113804[a0]->mUnk_14 = func_0206d580;
}

struct Unk02113804 *func_0206d8e0(s32 a0, void *a1, s32 a2, s32 a3, s32 a4) {
    struct Unk02113804 *v1;

    func_0206d914(a0, a1, a2, a3, a4);
    v1 = data_02113804[a0];
    v1->mUnk_28 = 2;
    return v1;
}

void func_0206d8ac(s32 a0, void *a1, s32 a2, s32 a3, s32 a4) {
    func_0206d914(a0, a1, a2, a3, a4);
    data_02113804[a0]->mUnk_2c = 1;
}

s32 func_0206d878(s32 a0) {
    s32 v1;

    for (v1 = 0; v1 < 0x10; v1++) {
        if (!data_02113804[v1]) {
            a0 = v1;
            break;
        }
    }
    if (a0 == 0x10) {
        a0 = -1;
    }
    return a0;
}

s32 func_0206d7c8(void) {
    s32 v1;
    s32 v2;

    v1 = -1;
    for (v2 = 0; v2 < 0x10; v2++) {
        if (data_02113804[v2] && data_02113804[v2]->mUnk_28 != 1 && data_02113804[v2]->mUnk_2c != 1 &&
            IsPicturePressed(data_02113804[v2]->mUnk_1c, 0) != 0) {
            if (data_02113804[v2]->mUnk_28 != 2) {
                data_02113804[v2]->mUnk_24 = 0;
                data_02113804[v2]->mUnk_00 = func_0206d598;
                data_02113804[v2]->mUnk_28 = 1;
            }
            v1 = v2;
            break;
        }
    }
    return v1;
}

void func_0206d788(s32 a0) {
    struct Unk02113804 *v1;

    v1 = data_02113804[a0];
    if (!v1) {
        return;
    }
    v1->mUnk_24 = 0;
    data_02113804[a0]->mUnk_00 = func_0206d598;
    data_02113804[a0]->mUnk_28 = 1;
}

void func_0206d76c(s32 a0) {
    struct Unk02113804 *v1;

    v1 = data_02113804[a0];
    if (v1) {
        v1->mUnk_2c = 0;
    }
}

void func_0206d734(void) {
    struct Unk02113804 *v1;
    s32 v2;

    v1 = GetCurrentTask();
    if (IsIntroPlaying() != 0) {
        return;
    }
    v2 = v1->mUnk_24;
    if (v2 > 0) {
        v1->mUnk_24 = v2 - 1;
    } else {
        v1->mUnk_00 = func_0206d6a4;
    }
}

void func_0206d6a4(void) {
    struct Unk02113804 *v1;

    v1 = GetCurrentTask();
    if (v1->mUnk_2c == 1 && v1->mUnk_24 == 8) {
        return;
    }
    v1->mUnk_24 = v1->mUnk_24 + 1;
    v1->mUnk_1c->mScaleY = data_0207c53c[(v1->mUnk_24 << 0xe) / 16 >> 4].mUnk_00[0];
    v1->mUnk_1c->mScaleX = v1->mUnk_1c->mScaleY;
    if (v1->mUnk_24 == 0x10) {
        v1->mUnk_24 = 0;
        v1->mUnk_00 = func_0206d60c;
    }
}

void func_0206d60c(void) {
    struct Unk02113804 *v1;
    s32 v2;
    s32 v3;
    struct Unk0210bc6c *v4;

    v1 = GetCurrentTask();
    v1->mUnk_24 = v1->mUnk_24 + 1;
    if (v1->mUnk_24 == 0x1e) {
        v1->mUnk_24 = 0;
    }
    v2 = v1->mUnk_24;
    v3 = ((s16 *) data_0207c53c)[((v2 << 0x10) / 0x1e >> 4 << 1) + 1] << 0xa;
    v1->mUnk_1c->mScaleY = v3 / 0x1000 + 0xc00;
    v4 = v1->mUnk_1c;
    v4->mScaleX = v4->mScaleY;
}

void func_0206d598(void) {
    struct Unk02113804 *v1;
    s32 v2;
    struct Unk0210bc6c *v3;

    v1 = GetCurrentTask();
    v1->mUnk_24 = v1->mUnk_24 + 1;
    v2 = v1->mUnk_24;
    v1->mUnk_1c->mScaleY = 0x1000 - (v2 << 0xc) / 0x1e;
    v3 = v1->mUnk_1c;
    v3->mScaleX = v3->mScaleY;
    if (v1->mUnk_24 != 0x1e) {
        return;
    }
    FreePictureAndClearPointer(&v1->mUnk_1c);
    v1->mUnk_10 = 1;
}

void func_0206d580(struct Unk02113804 *a0) {
    data_02113804[a0->mUnk_20] = 0;
}

void func_0206d550(s32 a0, s32 a1) {
    s32 v1;

    v1 = 0;
    if (a0 == 0x3e || a0 == 0x24) {
        v1 = 2;
    } else if (a0 == 0x36) {
        v1 = 1;
    }
    func_0206d4f0(a0, a1, v1);
}

void func_0206d4f0(s32 a0, s32 a1, s32 a2) {
    struct Unk0206ce88X *v1;

    if (a1 > 0x14) {
        OS_Terminate();
    }
    func_0206d3c4(a0);
    v1 = (struct Unk0206ce88X *) AddTask(func_0206d384, 0x10);
    data_02113798 = v1;
    v1->mUnk_6c = a1;
    data_02113798->mUnk_74 = a2;
    data_02113798->mUnk_14 = func_0206d4c8;
}

void func_0206d4c8(void) {
    data_02113798 = 0;
    FreeAllPictures();
    func_0206d3b0();
}

void func_0206d3c4(s32 a0) {
    struct PictureFileNames b4[2] = {{{2, "data/yama/obj/MG000_ic00.NCGR", 0, "data/yama/obj/MG000_ic00.NCER"}},
                                     {{2, "data/yama/obj/MG002_ic00.NCGR", 0, "data/yama/obj/MG002_ic00.NCER"}}};
    struct Unk020d3328 *v3;

    v3 = func_020197fc();
    if (a0 != 0) {
        OS_SPrintf((char *) (b4[0].mSource.mCharsName + 0x11), data_020bee5c, a0, v3->mUnk_14);
        OS_SPrintf((char *) (b4[0].mSource.mCellsName + 0x11), data_020bee70, a0, v3->mUnk_14);
        OS_SPrintf(data_020bedb8 + 0x11, data_020bee84, a0, v3->mUnk_14);
        LoadPictureFiles(&b4[0], &data_0211379c);
        LoadPaletteRange(1, 2, 8, 1, data_020bedb8);
        return;
    }
    LoadPictureFiles(&b4[1], &data_0211379c);
    LoadPaletteRange(1, 2, 8, 1, data_020bedb8);
}

void func_0206d3b0(void) {
    ReleasePictureFiles(&data_0211379c);
}

void func_0206d384(void) {
    func_0206d0c0();
    data_02113798->mUnk_00 = func_0206d0bc;
}

void func_0206d0c0(void) {
    struct Unk0210bc6c *v1;
    s32 i;
    s32 v2;
    s32 x;
    s32 y;

    if (data_02113798->mUnk_74 == 2) {
        return;
    }
    v1 = CreatePicture(4, func_020383b0(), 5, -1, 0);
    v1->mX = 0x80;
    v1->mY = 0x60;
    v1->mPriority = 1;
    if (func_020197fc()->mUnk_16 == 4) {
        v1 = CreatePicture(4, &data_0211379c, 0, -1, 0);
        v1->mX = 0x28;
        v1->mY = 0x8c;
        v1 = CreatePicture(4, func_020383b0(), 0x10, -1, 0);
        v1->mX = 0x48;
        v1->mY = 0x8c;
        data_02113798->mUnk_1c[0] = CreatePicture(4, func_020383b0(), 6, -1, 0);
        data_02113798->mUnk_1c[0]->mX = 0x6c;
        data_02113798->mUnk_1c[0]->mY = 0x8c;
        data_02113798->mUnk_1c[1] = CreatePicture(4, func_020383b0(), 6, -1, 0);
        data_02113798->mUnk_1c[1]->mX = 0x60;
        data_02113798->mUnk_1c[1]->mY = 0x8c;
        data_02113798->mUnk_1c[1]->mAlpha = 0;
        return;
    }
    if (data_02113798->mUnk_74 != 0) {
        return;
    }
    for (i = 0; i < data_02113798->mUnk_6c; i++) {
        data_02113798->mUnk_1c[i] = CreatePicture(4, &data_0211379c, 0, -1, 0);
        if (data_02113798->mUnk_6c <= 5) {
            x = 0x80 / (data_02113798->mUnk_6c + 1) * (i + 1) + 8;
            y = 0x8c;
        } else {
            v2 = ((data_02113798->mUnk_6c + 1) & ~1) / 2;
            if (i < v2) {
                x = (i + 1) * 0x70 / (v2 + 1) + 0x10;
                y = 0x80;
            } else {
                x = (i - v2 + 1) * 0x70 / (data_02113798->mUnk_6c / 2 + 1) + 0x10;
                y = 0x94;
            }
        }
        data_02113798->mUnk_1c[i]->mX = x;
        data_02113798->mUnk_1c[i]->mY = y;
        data_02113798->mUnk_1c[i]->mPriority = 0;
    }
}

void func_0206d0bc(void) {}

void func_0206ce88(void) {
    s32 v1;
    s32 x;
    s32 y;

    if (data_02113798->mUnk_74 == 2) {
        return;
    }
    if (func_020197fc()->mUnk_16 == 4) {
        if (data_02113798->mUnk_70 < 0x63) {
            data_02113798->mUnk_70++;
        }
        if (data_02113798->mUnk_70 == 0xa) {
            data_02113798->mUnk_1c[1]->mAlpha = 0x1f;
        }
        SetPictureCell(data_02113798->mUnk_1c[0], data_02113798->mUnk_70 % 0xa + 6);
        SetPictureCell(data_02113798->mUnk_1c[1], data_02113798->mUnk_70 / 0xa + 6);
        return;
    }
    if (data_02113798->mUnk_74 == 0) {
        data_02113798->mUnk_1c[data_02113798->mUnk_70]->mAlpha = 0;
        data_02113798->mUnk_70++;
        return;
    }
    data_02113798->mUnk_1c[data_02113798->mUnk_70] = CreatePicture(4, &data_0211379c, 0, -1, 0);
    if (data_02113798->mUnk_6c <= 5) {
        x = 0x80 / (data_02113798->mUnk_6c + 1) * (data_02113798->mUnk_70 + 1) + 8;
        y = 0x8c;
    } else {
        v1 = ((data_02113798->mUnk_6c + 1) & ~1) / 2;
        if (data_02113798->mUnk_70 < v1) {
            x = (data_02113798->mUnk_70 + 1) * 0x70 / (v1 + 1) + 0x10;
            y = 0x80;
        } else {
            x = (data_02113798->mUnk_70 - v1 + 1) * 0x70 / (data_02113798->mUnk_6c / 2 + 1) + 0x10;
            y = 0x94;
        }
    }
    data_02113798->mUnk_1c[data_02113798->mUnk_70]->mX = x;
    data_02113798->mUnk_1c[data_02113798->mUnk_70]->mY = y;
    data_02113798->mUnk_1c[data_02113798->mUnk_70]->mPriority = 0;
    data_02113798->mUnk_70++;
}
