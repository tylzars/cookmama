#include "geometry_rotation_and_camera_matrices.h"

// Builds an orthographic projection matrix from the six edge values, scaled by scaleW. With draw nonzero it sets the
// projection matrix mode and loads the 16 words with the 4x4 load command; with mtx not null it stores them there.
void G3i_OrthoW_(s32 top, s32 bottom, s32 left, s32 right, s32 nearPlane, s32 farPlane, s32 scaleW, int draw,
                 MtxFx44 *mtx) {
    s64 invWidth;
    s64 invHeight;
    s64 invDepth;
    s32 xScale;
    s32 yScale;
    s32 zScale;
    vu32 *fifo;

    FX_InvAsync(right - left);
    if (draw != 0) {
        reg_G3_MTX_MODE = 0;
        fifo = &reg_G3_MTX_LOAD_4x4;
    }
    if (mtx != 0) {
        mtx->mRows[0].y = 0;
        mtx->mRows[0].z = 0;
        mtx->mRows[0].wComponent = 0;
        mtx->mRows[1].x = 0;
        mtx->mRows[1].z = 0;
        mtx->mRows[1].wComponent = 0;
        mtx->mRows[2].x = 0;
        mtx->mRows[2].y = 0;
        mtx->mRows[2].wComponent = 0;
        mtx->mRows[3].wComponent = scaleW;
    }
    invWidth = FX_GetDivResultFx64c();
    reg_CP_DIV_NUMER = 0x100000000000ULL;
    reg_CP_DIV_DENOM = (u32) (top - bottom);
    if (scaleW != 0x1000) {
        invWidth = invWidth * scaleW / 0x1000;
    }
    xScale = ((invWidth << 13) + 0x80000000) >> 32;
    if (draw != 0) {
        *fifo = xScale;
        *fifo = 0;
        *fifo = 0;
        *fifo = 0;
        *fifo = 0;
    }
    if (mtx != 0) {
        mtx->mRows[0].x = xScale;
    }
    invHeight = FX_GetDivResultFx64c();
    reg_CP_DIV_NUMER = 0x100000000000ULL;
    reg_CP_DIV_DENOM = (u32) (nearPlane - farPlane);
    if (scaleW != 0x1000) {
        invHeight = invHeight * scaleW / 0x1000;
    }
    yScale = ((invHeight << 13) + 0x80000000) >> 32;
    if (draw != 0) {
        *fifo = yScale;
        *fifo = 0;
        *fifo = 0;
        *fifo = 0;
        *fifo = 0;
    }
    if (mtx != 0) {
        mtx->mRows[1].y = yScale;
    }
    invDepth = FX_GetDivResultFx64c();
    if (scaleW != 0x1000) {
        invDepth = invDepth * scaleW / 0x1000;
    }
    zScale = ((invDepth << 13) + 0x80000000) >> 32;
    if (draw != 0) {
        *fifo = zScale;
        *fifo = 0;
    }
    if (mtx != 0) {
        mtx->mRows[2].z = zScale;
    }
    {
        s32 negSumLR = -(right + left);
        s32 negSumTB = -(top + bottom);
        s32 sumNF = farPlane + nearPlane;
        s32 xTranslate = (invWidth * negSumLR + 0x80000000) >> 32;
        s32 yTranslate = (invHeight * negSumTB + 0x80000000) >> 32;
        s32 zTranslate = (invDepth * sumNF + 0x80000000) >> 32;
        if (draw != 0) {
            *fifo = xTranslate;
            *fifo = yTranslate;
            *fifo = zTranslate;
            *fifo = scaleW;
        }
        if (mtx != 0) {
            mtx->mRows[3].x = xTranslate;
            mtx->mRows[3].y = yTranslate;
            mtx->mRows[3].z = zTranslate;
        }
    }
}

void MultRotationX(s32 sine, s32 cosine) {
    reg_G3_MTX_MULT_3x3 = 0x1000;
    reg_G3_MTX_MULT_3x3 = 0;
    reg_G3_MTX_MULT_3x3 = 0;
    reg_G3_MTX_MULT_3x3 = 0;
    reg_G3_MTX_MULT_3x3 = cosine;
    reg_G3_MTX_MULT_3x3 = sine;
    reg_G3_MTX_MULT_3x3 = 0;
    reg_G3_MTX_MULT_3x3 = -sine;
    reg_G3_MTX_MULT_3x3 = cosine;
}

void MultRotationY(s32 sine, s32 cosine) {
    reg_G3_MTX_MULT_3x3 = cosine;
    reg_G3_MTX_MULT_3x3 = 0;
    reg_G3_MTX_MULT_3x3 = -sine;
    reg_G3_MTX_MULT_3x3 = 0;
    reg_G3_MTX_MULT_3x3 = 0x1000;
    reg_G3_MTX_MULT_3x3 = 0;
    reg_G3_MTX_MULT_3x3 = sine;
    reg_G3_MTX_MULT_3x3 = 0;
    reg_G3_MTX_MULT_3x3 = cosine;
}

void G3_RotZ(fx32 sine, fx32 cosine) {
    reg_G3_MTX_MULT_3x3 = cosine;
    reg_G3_MTX_MULT_3x3 = sine;
    reg_G3_MTX_MULT_3x3 = 0;
    reg_G3_MTX_MULT_3x3 = -sine;
    reg_G3_MTX_MULT_3x3 = cosine;
    reg_G3_MTX_MULT_3x3 = 0;
    reg_G3_MTX_MULT_3x3 = 0;
    reg_G3_MTX_MULT_3x3 = 0;
    reg_G3_MTX_MULT_3x3 = 0x1000;
}
