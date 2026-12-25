#include "main/code_0203089c.h"
#include "main/code_020166d8.h"
#include "main/code_0201a04c.h"
#include "main/code_0201c078.h"
#include "main/code_02020c84.h"
#include "main/code_0202a2a0.h"
#include "main/code_0202ae20.h"
#include "main/code_0202bb04.h"
#include "main/code_0202dfd8.h"
#include "main/code_0202ec14.h"
#include "main/code_0203058c.h"
#include "main/code_02033f08.h"
#include "main/code_02036f34.h"
#include "main/code_0206ce88.h"
#include "main/code_0206e6a4.h"

struct Unk020b0234 data_020b0234 = {0x60, -1, 0xa0, 0x27};
s16 data_0210b1a4[20];

s16 data_020b022c[4] = {0x24, 0x1c, 0x10, 8};
s16 data_020b023c[6] = {0xb, 0xc, 0xd, 0x10, 0x11, 0};
struct Unk020b056c data_020b056c[20] = {
    {3, 200, 0x1000}, {4, 200, 0x2000}, {4, 200, 0x2000}, {1, 200, 0x1000}, {4, 200, 0x2000},
    {0, 200, 0x1000}, {4, 200, 0x2000}, {0, 0, 0},        {0, 0, 0},        {0, 0, 0},
    {0, 0, 0},        {0, 0, 0},        {0, 0, 0},        {0, 0, 0},        {0, 0, 0},
    {0, 0, 0},        {0, 0, 0},        {0, 0, 0},        {0, 0, 0},        {0, 0, 0},
};

void func_0203089c(void) {
    struct Unk020306d0Z *v1;
    s32 v26;
    s32 v24;
    s32 v2;
    s32 v5;
    s32 v7;
    s32 v3;
    struct Unk020b056c *v41;
    long v43;
    s32 v40;
    s32 v6;
    s32 v8;
    s32 v9;
    s32 v10;
    struct RandomState *v11;
    struct RandomState *v12;
    s32 v13;
    s32 v14;
    struct Unk0210bc6c *v15;
    struct Unk0210bc6c *v16;
    struct Unk0210bc6c *v17;
    s32 v18;
    struct Unk0210bc6c *v19;
    u32 v20;
    s32 v21;
    s32 v22;
    s32 v23;
    s32 v42;
    struct Unk0210bc6c *v44;
    s32 v45;
    s32 v46;
    struct Unk0210bc6c *v47;
    u32 v48;
    s32 v49;
    struct Unk0210bc6c *v50;
    struct Unk0210bc6c *v51;
    s32 v52;
    s32 v53;
    s32 v54;
    struct Unk0210bc6c *v58;
    struct Unk0210bc6c *v59;
    s32 v60;

    v1 = GetCurrentTask();
    GetTouch();
    GetPressedTouch();
    v2 = 0;
    v3 = v1->mUnk_30;
    {
        char *b84[5] = {"Egg", "Egg", "Egg", "Egg", "Egg"};

        v5 = 0;
        v6 = v1->mUnk_24;
        v7 = 0;
        if ((v6 & 0x400) != 0) {
            v8 = IsPictureDown((void *) (data_0210b1cc.mUnk_00[0]), v2) != 0 ? 6 : 2;
            for (v9 = 0; v9 < v8; v9++) {
                v10 = v9 + 0x2e;
                if (IsPictureAnimFinished(data_0210b1cc.mUnk_00[v10]) != 0) {
                    v11 = GetRandomState();
                    v11->mValue = v11->mMultiplier * v11->mValue + v11->mIncrement;
                    if ((u16) ((u32) ((v11->mValue >> 0x10) * 0xa) >> 0x10) == 0) {
                        SetPictureAnim(data_0210b1cc.mUnk_00[v10], 6);
                        v12 = GetRandomState();
                        v12->mValue = v12->mMultiplier * v12->mValue + v12->mIncrement;
                        data_0210b1cc.mUnk_00[v10]->mX = (u16) ((u32) ((v12->mValue >> 0x10) * 0x50) >> 0x10) + 0x58;
                    }
                }
            }
        }
        if (UpdateHeatKnob(data_0210b1cc.mUnk_00, &v1->mUnk_30, v3, 0x35, 0x3e, 0x3f) == 1 &&
            (v1->mUnk_24 & 0x400) != 0) {
            v13 = v3;
            if (v13 == 0) {
                StopSound(0x26);
            } else if (v13 == 1) {
                StopSound(0x27);
            } else {
                StopSound(0x28);
            }
            v14 = v1->mUnk_30;
            if (v14 == 0) {
                PlaySoundEffect(0x26);
            } else if (v14 == 1) {
                PlaySoundEffect(0x27);
            } else {
                PlaySoundEffect(0x28);
            }
        }
        if ((v1->mUnk_28 & 0x100) == 0) {
            func_020306d0();
        }
        if ((v1->mUnk_24 & 0x800) != 0 && func_0206d7c8() == 0) {
            v1->mUnk_28 |= 1;
        }
        if ((v1->mUnk_24 & 0x200) != 0 && IsPictureAnimFinished(data_0210b1cc.mUnk_00[0x41]) != 0) {
            v15 = data_0210b1cc.mUnk_00[0x40];
            if (v15->mY < 0) {
                v16 = data_0210b1cc.mUnk_00[0x41];
                PlacePicture(v15, (s16) (v16->mX - 0x14), v16->mY, (s16) (data_0210b1cc.mUnk_00[0]->mPriority - 1));
            }
            v17 = data_0210b1cc.mUnk_00[0x40];
            v17->mY = v17->mY + 4;
            if (data_0210b1cc.mUnk_00[0x40]->mY >= 0x37) {
                FreePictureAndClearPointer(&data_0210b1cc.mUnk_00[0x41]);
                StopSound(0x35);
                v18 = v1->mUnk_30;
                if (v18 == 0) {
                    PlaySoundEffect(0x26);
                } else if (v18 == 1) {
                    PlaySoundEffect(0x27);
                } else {
                    PlaySoundEffect(0x28);
                }
                data_0210b1cc.mUnk_00[0]->mY = 0x37;
                v1->mUnk_24 &= 0xfdff;
                v1->mUnk_24 |= 0x400;
                data_0210b1cc.mUnk_00[0x40]->mY = -0x32;
            }
        }
        if ((v1->mUnk_24 & 0x400) != 0 && (v1->mUnk_28 & 0x100) == 0) {
            v19 = data_0210b1cc.mUnk_00[0];
            v20 = v19->mScaleX;
            if (v20 < 0x1000) {
                v19->mScaleX = v20 + 0xc8;
            } else {
                v19->mScaleX = 0x1000;
            }
            v21 = v1->mUnk_2e;
            if (v21 < 0x64) {
                v1->mUnk_2e = v21 + 1;
                if (v1->mUnk_2e == 0x32) {
                    SetPictureCell(data_0210b1cc.mUnk_00[0], 2);
                }
                if (v1->mUnk_2e == 0x64) {
                    SetPictureCell(data_0210b1cc.mUnk_00[0], 3);
                }
            }
        }
        v1->mUnk_2c = v1->mUnk_2c + 1;
        v22 = v1->mUnk_34;
        if (v22 < v1->mUnk_36) {
            if (v1->mUnk_2c >= data_020b056c[(s16) v22].mUnk_02) {
                data_0210b1cc.mUnk_00[v1->mUnk_34 + 4] =
                    CreatePicture(4, &data_0210b410, data_020b023c[data_020b056c[(s16) v22].mUnk_00], -1, 0);
                PlacePicture(data_0210b1cc.mUnk_00[v1->mUnk_34 + 4], 0xfa, 0xb4, 1);
                data_0210b1cc.mUnk_00[v1->mUnk_34 + 0x18] = CreatePicture(4, &data_0210b410, 9, -1, 1);
                PlacePicture(data_0210b1cc.mUnk_00[v1->mUnk_34 + 0x18], 0xfa, 0xb4, 1);
                v23 = v1->mUnk_34;
                data_0210b1cc.mUnk_00[v23 + 0x18]->mScaleX = data_020b056c[(s16) v23].mUnk_04;
                if (data_020b056c[(s16) v1->mUnk_34].mUnk_00 == 3) {
                    func_0206d8ac(0, &data_0210b3a8, 0xdc, 0x14, 0);
                }
                v1->mUnk_34 = v1->mUnk_34 + 1;
                v1->mUnk_2c = 0;
            }
        }
        v24 = GetNoteScrollCount(v1->mUnk_3a, v1->mUnk_2c);
        for (v26 = 0; v26 < v24; v26++) {
            v40 = v1->mUnk_38;
            if (v40 < v1->mUnk_34) {
                v41 = &data_020b056c[v40];
                do {
                    v42 = v40 + 4;
                    v43 = v40 + 0x18;
                    v44 = data_0210b1cc.mUnk_00[v42];
                    v45 = v42;
                    v46 = data_0210b1cc.mUnk_00[v43]->mScaleX;
                    v44->mX = v44->mX - 1;
                    v47 = data_0210b1cc.mUnk_00[v43];
                    v48 = v46 << 8;
                    v49 = v48 >> 0x10;
                    v47->mX = v47->mX - 1;
                    v50 = data_0210b1cc.mUnk_00[v43];
                    if (v50->mX - (v48 >> 0x10) - 2 == 0x28) {
                        SetPictureCell(v50, 0xa);
                        if (v41->mUnk_00 == 3) {
                            func_0206d76c(0);
                            v1->mUnk_24 |= 0x800;
                        }
                        if (v41->mUnk_00 == 4) {
                            v51 = CreatePicture(1, &data_0210b340, 0, 8, 0);
                            data_0210b1cc.mUnk_00[0x3d] = v51;
                            PlacePicture(v51, 0x80, (s16) (data_0210b1cc.mUnk_00[0]->mY - data_020b022c[v1->mUnk_3e]),
                                         1);
                        }
                    }
                    if (data_0210b1a4[v40] == 0) {
                        v52 = data_0210b1cc.mUnk_00[v43]->mX;
                        if (v52 - v49 - 2 <= 0x28 && v49 + v52 >= 0x28) {
                            v53 = v41->mUnk_00;
                            switch (v53) {
                                case 4:
                                    if ((v1->mUnk_28 & 0x100) != 0) {
                                        SetPictureAnim(data_0210b1cc.mUnk_00[0], v1->mUnk_3e << 1);
                                        v54 = v1->mUnk_3e;
                                        if (v54 < 4) {
                                            v1->mUnk_3e = v54 + 1;
                                        }
                                        FreePictureAndClearPointer(&data_0210b1cc.mUnk_00[0x3d]);
                                        data_020b0234.mUnk_02 = data_0210b1cc.mUnk_00[0]->mY -
                                                                data_020b022c[v1->mUnk_3e] - (v1->mUnk_3e + 1) * 0x14;
                                        data_020b0234.mUnk_06 = data_0210b1cc.mUnk_00[0]->mY -
                                                                data_020b022c[v1->mUnk_3e] + (v1->mUnk_3e + 1) * 0x14;
                                        v2 = 1;
                                    }
                                    break;
                                case 3:
                                    if ((v1->mUnk_28 & 1) != 0) {
                                        SetPictureCell(data_0210b1cc.mUnk_00[0x40], 3);
                                        v58 = CreatePicture(1, &data_0210b3a8, -1, 1, 0);
                                        data_0210b1cc.mUnk_00[0x41] = v58;
                                        PlacePicture(v58, 0x94, 0, 1);
                                        ShowCaption((u8 *) b84[GetLanguage()]);
                                        v2 = 1;
                                        v1->mUnk_24 |= 0x200;
                                    }
                                    break;
                                case 2:
                                    if (v1->mUnk_30 == 0) {
                                        v2 = 1;
                                    }
                                    v1->mUnk_32 = 0;
                                    break;
                                case 1:
                                    if (v1->mUnk_30 == 1) {
                                        v2 = 1;
                                    }
                                    v1->mUnk_32 = 1;
                                    break;
                                case 0:
                                    if (v1->mUnk_30 == 2) {
                                        v2 = 1;
                                    }
                                    v1->mUnk_32 = 2;
                                    break;
                            }
                            if (v2 == 1) {
                                data_0210b1a4[v40] = 1;
                                SetPictureAnim(data_0210b1cc.mUnk_00[2], 1);
                                PlaySoundEffect(8);
                            }
                            if ((u16) v41->mUnk_00 <= 2) {
                                v5 = 1;
                            }
                        }
                    }
                    v59 = data_0210b1cc.mUnk_00[v43];
                    if (v49 + v59->mX == 0x28) {
                        SetPictureCell(v59, 9);
                        v60 = v1->mUnk_24;
                        if ((v60 & 0x800) != 0) {
                            v1->mUnk_24 = v60 & 0xf7ff;
                        }
                    }
                    if (data_0210b1a4[v40] == 0 && v49 + data_0210b1cc.mUnk_00[v43]->mX < 0x28) {
                        v7 = 1;
                        data_0210b1a4[v40] = 2;
                        v1->mUnk_24 |= 2;
                        SetPictureAnim(data_0210b1cc.mUnk_00[2], 2);
                        PlaySoundEffect(0xa);
                        if ((u16) (s16) (v41->mUnk_00 - 3) <= 1) {
                            RecordStepResultWrapper(2);
                            v1->mUnk_00 = func_0203058c;
                            return;
                        }
                    }
                    if (v49 + data_0210b1cc.mUnk_00[v43]->mX <= -0x50) {
                        FreePictureAndClearPointer((struct Unk0210bc6c **) &data_0210b1cc.mUnk_00[v45]);
                        FreePictureAndClearPointer((struct Unk0210bc6c **) &data_0210b1cc.mUnk_00[v43]);
                        v1->mUnk_38 = v1->mUnk_38 + 1;
                        if (v1->mUnk_38 >= v1->mUnk_36) {
                            RecordStepResultWrapper((v1->mUnk_24 & 2) != 0 ? 1 : 0);
                            v1->mUnk_24 |= 1;
                            v1->mUnk_00 = func_0203058c;
                            return;
                        }
                    }
                    v41++;
                    v40++;
                } while (v40 < v1->mUnk_34);
            }
        }
        if (v24 <= 0) {
            return;
        }
        if (v5 == 0 && v1->mUnk_32 != v1->mUnk_30) {
            v1->mUnk_24 |= 2;
            if (data_0210b1cc.mUnk_00[0x42]->mX == -0x32 && v7 == 0) {
                StopSound(0xa);
                PlaySoundEffect(0xa);
            }
            data_0210b1cc.mUnk_00[0x42]->mX = 0xb4;
        } else {
            data_0210b1cc.mUnk_00[0x42]->mX = -0x32;
        }
        v1->mUnk_28 = 0;
    }
}
