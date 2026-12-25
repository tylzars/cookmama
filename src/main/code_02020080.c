#include "main/code_02020080.h"
#include "main/code_020194b8.h"
#include "main/code_0201a04c.h"
#include "main/code_0201d884.h"
#include "main/code_02020884.h"
#include "main/code_02020c84.h"
#include "main/code_0202a2a0.h"
#include "main/code_0202ae20.h"
#include "main/code_0202bb04.h"
#include "main/code_0202dfd8.h"
#include "main/code_0202ec14.h"
#include "main/code_02037b8c.h"
#include "main/code_0206e6a4.h"

s32 data_020d4144;
s32 data_020d4148;
s32 data_020d414c;
s32 data_020d4150;
struct PictureFiles data_020d4158[1];

u8 data_020d4228[104];

static inline s32 func_02020080_inline(s32 a0) {
    s16 v1;
    s16 v2;

    v1 = data_0207c53c->mUnk_00[(a0 >> 4) * 2] * 1000 / 0x1000;
    v2 = data_0207c53c->mUnk_00[(a0 >> 4) * 2 + 1] * 1000 / 0x1000;
    return v1 * 100 / v2 * 1000 / 2 / 10;
}

void func_02020080(void) {
    struct Unk0211399c *v1;
    s32 v3;
    s32 v4;
    s32 v5;
    s32 v6;
    s32 v7;
    s32 v8;
    s32 v9;
    struct Unk02020080 *v2;

    v1 = func_0206e770();
    func_020197fc();
    v2 = GetCurrentTask();
    switch (v2->mUnk_20) {
        case 0:
            v2->mUnk_44[0] = CreatePicture(1, &data_020d4158, 3, -1, 0x82);
            PlacePicture(v2->mUnk_44[0], 0x88, 0x38, 0x14);
            v2->mUnk_44[1] = CreatePicture(1, data_020d4228, -1, 0, 0);
            PlacePicture(v2->mUnk_44[1], 0x80, 0x60, 0x1e);
            v2->mUnk_44[2] = CreatePicture(1, data_020d4228, -1, v2->mUnk_44[1]->mImageIndex + 6, 0);
            PlacePicture(v2->mUnk_44[2], 0x80, 0x60, 0x16);
            for (v3 = 0; v3 < 7; v3++) {
                v2->mUnk_44[v3 + 3] = CreatePicture(1, data_020d4228, -1, v3 + 12, 0);
                PlacePicture(v2->mUnk_44[v3 + 3], 0x80, 0x60, 0x16);
                v2->mUnk_44[v3 + 3]->mAlpha = 0;
            }
            v2->mUnk_20++;
            break;
        case 1:
            if (func_0201e140() == 0) {
                v2->mUnk_20 = 3;
            }
            break;
        case 3:
            if (IsPicturePressed(v2->mUnk_44[0], 0) != 0) {
                v2->mUnk_2c = v1->mUnk_00;
                v2->mUnk_30 = v1->mUnk_02;
                v2->mUnk_3c = 0;
                v2->mUnk_20++;
            } else if (func_02038374() == 2) {
                v2->mUnk_20 = 99;
            }
            break;
        case 4:
            if (v1->mUnk_04 == 1 && v1->mUnk_02 < 0x93) {
                v4 = (v1->mUnk_02 - v2->mUnk_30) * 0xb6;
                if (v4 < -0x42d4) {
                    v4 = -0x42d4;
                }
                if (v4 > 0 && v4 <= 0x4000) {
                    v2->mUnk_44[0]->mAngle = 0;
                } else {
                    v2->mUnk_44[0]->mAngle = v4;
                }
                v5 = v2->mUnk_44[0]->mAngle;
                v6 = 0xffff - v5;
                v7 = 0;
                if (v6 < 0x3fff) {
                    if (v5 != 0 && v6 > 0x666) {
                        if (v6 > 0x1fff) {
                            v7 = 10000 - func_02020080_inline(0x3fff - v6);
                        } else {
                            v7 = func_02020080_inline(v6);
                            if (data_020d4144 > 0x26d0) {
                                v7 = 0xf9;
                            } else if (data_020d4144 > 0x2690) {
                                v7 = 0x1c1;
                            }
                        }
                    }
                } else if (v5 != 0) {
                    v7 = 10000;
                }
                v7 = 10000 - v7;
                v8 = 0;
                if (data_020d4144 > v7) {
                    v7 = data_020d4144 - v7;
                    if (v7 < 250) {
                        v8 = 1;
                    } else if (v7 < 500) {
                        v8 = 2;
                    } else if (v7 < 1000) {
                        v8 = 3;
                    } else if (v7 < 2000) {
                        v8 = 4;
                    } else {
                        v8 = 5;
                    }
                }
                if (v2->mUnk_44[1]->mImageIndex != v8) {
                    if (v2->mUnk_40 > 6 || v8 == 0) {
                        v2->mUnk_40 = 0;
                        if ((u32) (v8 - 1) > 1 ||
                            (v2->mUnk_44[1]->mImageIndex != 2 && v2->mUnk_44[1]->mImageIndex != 3)) {
                            v2->mUnk_3c = 0;
                        }
                        if (v8 != 0) {
                            if (v8 >= 4) {
                                if (v2->mUnk_44[1]->mImageIndex < 4) {
                                    StopSound(0x3a);
                                    PlaySoundEffect(0x39);
                                }
                            } else if (v2->mUnk_44[1]->mImageIndex == 0) {
                                PlaySoundEffect(0x3a);
                            } else if (v2->mUnk_44[1]->mImageIndex >= 4) {
                                StopSound(0x39);
                                PlaySoundEffect(0x3a);
                            }
                        } else {
                            StopSound(0x3a);
                            StopSound(0x39);
                        }
                        SetPictureAnim(v2->mUnk_44[1], v8);
                        SetPictureAnim(v2->mUnk_44[2], v2->mUnk_44[1]->mImageIndex + 6);
                    } else {
                        v8 = v2->mUnk_44[1]->mImageIndex;
                    }
                }
                if (v8 != 0) {
                    v2->mUnk_3c++;
                }
                v2->mUnk_40++;
                v9 = v8 * v8;
                data_020d4144 -= v9 * 2;
                if (data_020d4144 <= 0) {
                    SetPictureAnim(v2->mUnk_44[1], 0);
                    SetPictureAnim(v2->mUnk_44[2], v2->mUnk_44[1]->mImageIndex + 6);
                }
                switch (v8) {
                    case 0:
                        break;
                    case 1:
                        data_020d4148 += v9 * 2;
                        break;
                    case 2:
                        data_020d4148 += v9 * 2;
                        break;
                    case 3:
                        data_020d4148 += v9 * 2;
                        break;
                    case 4:
                        data_020d4148 += v9;
                        break;
                }
                if (0xffff - v2->mUnk_44[0]->mAngle > 0x1555) {
                    switch (v2->mUnk_44[1]->mImageIndex) {
                        case 0:
                        case 1:
                            break;
                        case 2:
                        case 3:
                            if (v2->mUnk_3c > 36 && v2->mUnk_38 < 5) {
                                v2->mUnk_3c = 0;
                                v2->mUnk_38++;
                                data_020d4150++;
                                SetPictureAnim(v2->mUnk_44[v2->mUnk_34 + 3], v2->mUnk_34 + 12);
                                v2->mUnk_44[v2->mUnk_34 + 3]->mAlpha = 0x1f;
                                v2->mUnk_34++;
                                PlaySoundEffect(0x24);
                            }
                            break;
                        case 4:
                            if (v2->mUnk_3c > 20 && v2->mUnk_38 < 5) {
                                v2->mUnk_3c = 0;
                                v2->mUnk_38++;
                                SetPictureAnim(v2->mUnk_44[8], 0x11);
                                v2->mUnk_44[8]->mAlpha = 0x1f;
                                PlaySoundEffect(0x25);
                            }
                            break;
                        case 5:
                            if (v2->mUnk_3c > 20 && v2->mUnk_38 < 5) {
                                v2->mUnk_3c = 0;
                                v2->mUnk_38++;
                                SetPictureAnim(v2->mUnk_44[9], 0x12);
                                v2->mUnk_44[9]->mAlpha = 0x1f;
                                PlaySoundEffect(0x25);
                            }
                            break;
                    }
                }
            } else {
                StopSound(0x3a);
                StopSound(0x39);
                v2->mUnk_20 = 3;
                v2->mUnk_44[0]->mAngle = 0;
                SetPictureAnim(v2->mUnk_44[1], 0);
                SetPictureAnim(v2->mUnk_44[2], v2->mUnk_44[1]->mImageIndex + 6);
            }
            if (data_020d4144 == 0 || func_02038374() == 2) {
                v2->mUnk_20 = 99;
            }
            break;
        case 99:
            data_020d414c = 0;
            v2->mUnk_10 = 1;
            break;
    }
}
