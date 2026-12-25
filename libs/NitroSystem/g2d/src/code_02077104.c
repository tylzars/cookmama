#include "code_02077104.h"
#include "geometry_rotation_and_camera_matrices.h"
#include "main/code_0202ae20.h"
#include "registers.h"
#include "fixed_arctangent.h"

u16 data_02115574;

static inline void SendTranslation(s32 a0, s32 a1, s32 a2) {
    reg_G3_MTX_TRANS = a0;
    reg_G3_MTX_TRANS = a1;
    reg_G3_MTX_TRANS = a2;
}

static inline void SendScale(s32 a0, s32 a1, s32 a2) {
    reg_G3_MTX_SCALE = a0;
    reg_G3_MTX_SCALE = a1;
    reg_G3_MTX_SCALE = a2;
}

static inline void SendTextureParam(enum Unk020771b8D_08 a0, s32 a1, s32 a2, s32 a3, s32 a4, u32 a5) {
    reg_G3_TEXIMAGE_PARAM = (a5 >> 3) | (a0 << 0x1a) | (a1 << 0x1e) | (a2 << 0x14) | (a3 << 0x17) | (a4 << 0x1d);
}

static inline void SendPaletteBase(u32 a0, enum Unk020771b8D_08 a1) {
    reg_G3_TEXPLTT_BASE = a0 >> (4 - (a1 == UNK020771B8D_08_2));
}

static inline void SendTexCoord(u16 a0, u16 a1) {
    reg_G3_TEXCOORD = a0 | (a1 << 0x10);
}

static inline void SendVertex(u32 a0) {
    reg_G3_VTX_10 = a0;
}

static inline void DrawQuad(s16 a0, s16 a1, s16 a2, s16 a3) {
    reg_G3_BEGIN_VTXS = 1;
    SendTexCoord(a0, a3);
    SendVertex(0x83e0);
    SendTexCoord(a2, a3);
    SendVertex(0x8020);
    SendTexCoord(a2, a1);
    SendVertex(0xf8020);
    SendTexCoord(a0, a1);
    SendVertex(0xf83e0);
    reg_G3_END_VTXS = 0;
}

void func_020771b8(struct Unk020771b8 *a0, struct Unk020771b8B *a1, struct Unk020771b8C *a2) {
    s32 v1 = 0;
    s32 v2 = a0->mUnk_04 << 0xc;
    s32 v3 = 0;
    s32 v4 = a0->mUnk_06 << 0xc;

    if (func_02077118(8) != 0) {
        v1 = a2->mUnk_1c;
        v2 = a2->mUnk_24;
        v3 = a2->mUnk_20;
        v4 = a2->mUnk_28;
    }
    if (func_02077118(0x10) != 0) {
        if (a2->mUnk_2c != 0) {
            s32 v5 = v1;
            v1 = v2;
            v2 = v5;
        }
        if (a2->mUnk_30 != 0) {
            s32 v6 = v3;
            v3 = v4;
            v4 = v6;
        }
    }
    SendTranslation(a0->mUnk_00 + (a0->mUnk_04 >> 1) << 0xc, a0->mUnk_02 + (a0->mUnk_06 >> 1) << 0xc,
                    a0->mUnk_0a << 0xc);
    if (func_02077118(0x20) != 0) {
        SendTranslation(a2->mUnk_34 << 0xc, a2->mUnk_36 << 0xc, 0);
    }
    if (func_02077118(0x40) != 0) {
        MultRotationX(FX_SinIdx(a2->mUnk_38), FX_CosIdx(a2->mUnk_38));
        MultRotationY(FX_SinIdx(a2->mUnk_3a), FX_CosIdx(a2->mUnk_3a));
    }
    G3_RotZ(FX_SinIdx(a0->mUnk_08), FX_CosIdx(a0->mUnk_08));
    if (func_02077118(0x20) != 0) {
        SendTranslation(-a2->mUnk_34 << 0xc, -a2->mUnk_36 << 0xc, 0);
    }
    SendScale(a0->mUnk_04 << 0xc, a0->mUnk_06 << 0xc, 0x1000);
    if (func_02077118(2) != 0) {
        struct Unk020771b8D *v7 = a1->mUnk_0c;

        if (v7 != 0) {
            SendTextureParam(v7->mUnk_08, 1, v7->mUnk_00, v7->mUnk_04, v7->mUnk_10, a1->mUnk_10);
            if ((u32) (v7->mUnk_08 - 2) <= 2) {
                SendPaletteBase(a1->mUnk_14 + (a1->mUnk_18 << 5), v7->mUnk_08);
            }
        }
    }
    if (func_02077118(1) != 0) {
        if (a0->mUnk_0b == 0) {
            return;
        }
        reg_G3_POLYGON_ATTR = (data_02115574 << 0x18) | 0xc0 | (a0->mUnk_0b << 0x10);
    }
    if (func_02077118(4) != 0) {
        reg_G3_COLOR = a1->mUnk_1a;
    }
    DrawQuad(v1 >> 8, v3 >> 8, v2 >> 8, v4 >> 8);
}

s32 data_02115578;

void func_0207713c(void) {
    reg_G3_VIEWPORT = 0xbfff0000;
    G3i_OrthoW_(0, 0xc0000, 0, 0x100000, -0x400000, 0x400000, 0x400000, 1, 0);
    reg_G3_MTX_STORE = 0;
    reg_G3_MTX_MODE = 1;
}

void func_0207712c(s32 a0) {
    data_02115578 = a0;
}

s32 func_02077118(s32 a0) {
    return data_02115578 & a0;
}

void func_02077104(void *a0) {
    func_020771b8(a0, a0, a0);
}
