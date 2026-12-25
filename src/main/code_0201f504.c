#include "main/code_0201f504.h"
#include "main/code_020187d8.h"
#include "main/code_020194b8.h"
#include "main/code_0201a04c.h"
#include "main/code_0201d884.h"
#include "main/code_0201fbd4.h"
#include "main/code_02020c84.h"
#include "main/code_0202a2a0.h"
#include "main/code_0202ae20.h"
#include "main/code_0202bb04.h"
#include "main/code_0202dfd8.h"
#include "main/code_0202ec14.h"
#include "main/code_02037b8c.h"
#include "main/code_0206e6a4.h"

s32 data_020d3f04;

u8 data_020d400c[104];

static inline s32 func_0201f504_inline(u16 a0) {
    s32 v1;
    s32 v2;
    s16 v3;
    s16 v4;

    v1 = 0xffff - a0;
    v2 = 0;
    if (v1 < 0x3fff) {
        if (a0 != 0 && v1 > 0x666) {
            if (v1 > 0x1fff) {
                v1 = 0x3fff - v1;
                v3 = data_0207c53c->mUnk_00[(v1 >> 4) * 2] * 1000 / 0x1000;
                v4 = data_0207c53c->mUnk_00[(v1 >> 4) * 2 + 1] * 1000 / 0x1000;
                v2 = 10000 - v3 * 100 / v4 * 1000 / 2 / 10;
            } else {
                v3 = data_0207c53c->mUnk_00[(v1 >> 4) * 2] * 1000 / 0x1000;
                v4 = data_0207c53c->mUnk_00[(v1 >> 4) * 2 + 1] * 1000 / 0x1000;
                v2 = v3 * 100 / v4 * 1000 / 2 / 10;
                if (data_020d3f0c > 0x26d0) {
                    v2 = 0xf9;
                } else if (data_020d3f0c > 0x2690) {
                    v2 = 0x1c1;
                }
            }
        }
    } else if (a0 != 0) {
        v2 = 10000;
    }
    return v2;
}

void func_0201f504(void) {
    long v6;
    s32 v5;
    struct Unk020d3328 *v2;
    struct Unk0201f504Z *v3;
    s32 v4;
    struct Unk0211399c *v1;

    v1 = func_0206e770();
    v2 = func_020197fc();
    v3 = GetCurrentTask();
    switch (v3->mUnk_20) {
        case 0:
            v3->mUnk_38[0] = CreatePicture(1, &data_020d3f3c, 3, -1, 0x82);
            PlacePicture(v3->mUnk_38[0], 0x88, 0x38, 0x14);
            v3->mUnk_38[1] = CreatePicture(1, data_020d400c, -1, 0, 0);
            PlacePicture(v3->mUnk_38[1], 0x80, 0x60, 0x1e);
            v3->mUnk_38[2] = CreatePicture(1, data_020d400c, -1, v3->mUnk_38[1]->mImageIndex + 6, 0);
            PlacePicture(v3->mUnk_38[2], 0x80, 0x60, 0x16);
            v3->mUnk_20++;
            break;
        case 1:
            if (func_0201e140() == 0) {
                v3->mUnk_20 = 3;
            }
            break;
        case 3:
            if (IsPicturePressed(v3->mUnk_38[0], 0) != 0) {
                v3->mUnk_2c = v1->mUnk_00;
                v3->mUnk_30 = v1->mUnk_02;
                v3->mUnk_34 = 0;
                v3->mUnk_20++;
                return;
            }
            if (func_02038374() == 2) {
                v3->mUnk_20 = 0x63;
            }
            break;
        case 4:
            if (v1->mUnk_04 == 1 && v1->mUnk_02 < 0x93) {
                v4 = (v1->mUnk_02 - v3->mUnk_30) * 0xb6;
                if (v4 < -0x42d4) {
                    v4 = -0x42d4;
                }
                if (v4 > 0 && v4 <= 0x4000) {
                    v3->mUnk_38[0]->mAngle = 0;
                } else {
                    v3->mUnk_38[0]->mAngle = v4;
                }
                v4 = 10000 - func_0201f504_inline(v3->mUnk_38[0]->mAngle);
                v5 = 0;
                if (data_020d3f0c > v4) {
                    v4 = data_020d3f0c - v4;
                    if (v4 < 250) {
                        v5 = 1;
                    } else if (v4 < 500) {
                        v5 = 2;
                    } else if (v4 < 1000) {
                        v5 = 3;
                    } else if (v4 < 2000) {
                        v5 = 4;
                    } else {
                        v5 = 5;
                    }
                }
                if (v3->mUnk_38[1]->mImageIndex != v5 || data_020d3f0c <= 0) {
                    if (v3->mUnk_34 > 6 || v5 == 0) {
                        if (v5 != 0) {
                            if (v5 >= 4) {
                                if (v3->mUnk_38[1]->mImageIndex < 4) {
                                    StopSound(0x3a);
                                    PlaySoundEffect(0x39);
                                }
                            } else if (v3->mUnk_38[1]->mImageIndex == 0) {
                                PlaySoundEffect(0x3a);
                            } else if (v3->mUnk_38[1]->mImageIndex >= 4) {
                                StopSound(0x39);
                                PlaySoundEffect(0x3a);
                            }
                        } else {
                            StopSound(0x3a);
                            StopSound(0x39);
                        }
                        v3->mUnk_34 = 0;
                        SetPictureAnim(v3->mUnk_38[1], v5);
                        SetPictureAnim(v3->mUnk_38[2], v3->mUnk_38[1]->mImageIndex + 6);
                    } else {
                        v5 = v3->mUnk_38[1]->mImageIndex;
                    }
                }
                v3->mUnk_34++;
                data_020d3f0c -= v5 * v5 * 2;
                if (data_020d3f0c <= 0) {
                    SetPictureAnim(v3->mUnk_38[1], 0);
                    SetPictureAnim(v3->mUnk_38[2], v3->mUnk_38[1]->mImageIndex + 6);
                }
                switch (v5) {
                    case 0:
                        break;
                    case 1:
                        data_020d3f10 += v5 * v5 * 2;
                        break;
                    case 2:
                        data_020d3f10 += v5 * v5 * 2;
                        break;
                    case 3:
                        data_020d3f10 += v5 * v5 * 2;
                        break;
                    case 4:
                        data_020d3f10 += v5 * v5;
                        break;
                }
                if (0xffff - v3->mUnk_38[0]->mAngle > 0x1555) {
                    v6 = (10000 - data_020d3f0c) / 1500;
                    if (v6 != 0 && v6 < 6 && data_020d3f14[v6] == 0) {
                        if (v2->mUnk_14 == 0) {
                            v3->mUnk_38[(s32) (v6 + 3)] = CreatePicture(1, data_020d400c, -1, v6 + 0xb, 0);
                        } else {
                            v3->mUnk_38[(s32) (v6 + 3)] = CreatePicture(1, data_020d400c, -1, v6 + 0x10, 0);
                        }
                        PlacePicture(v3->mUnk_38[(s32) (v6 + 3)], 0x80, 0x60, 0x19);
                        data_020d3f14[v6] = 1;
                        PlaySoundEffect(0x3b);
                    }
                }
            } else {
                StopSound(0x3a);
                StopSound(0x39);
                v3->mUnk_20 = 3;
                v3->mUnk_38[0]->mAngle = 0;
                SetPictureAnim(v3->mUnk_38[1], 0);
                SetPictureAnim(v3->mUnk_38[2], v3->mUnk_38[1]->mImageIndex + 6);
            }
            if (data_020d3f0c <= 0 || func_02038374() == 2) {
                v3->mUnk_20 = 0x63;
            }
            break;
        case 0x63:
            data_020d3f04 = 0;
            v3->mUnk_10 = 1;
            break;
    }
}
