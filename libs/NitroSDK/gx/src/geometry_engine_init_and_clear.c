#include "geometry_engine_init_and_clear.h"

void G3X_InitTable(void);
void GXi_NopClearFifo128_(void *dest);
s32 G3X_GetMtxStackLevelPV(s32 *level);
s32 G3X_GetMtxStackLevelPJ(s32 *level);

// Resets the geometry engine and its registers to the start state: clears the FIFO and the matrix stacks, sets the
// clear color, depth, fog and BG0 registers, clears the tables and sets the default polygon attributes.
void G3X_Init(void) {
    G3X_ClearFifo();
    reg_G3_END_VTXS = 0;
    while (reg_G3X_GXSTAT & 0x8000000) {
    }
    reg_G3X_DISP3DCNT = 0;
    reg_G3X_GXSTAT = 0;
    reg_G2_BG0OFS = 0;
    reg_G3X_DISP3DCNT |= REG_G3X_DISP3DCNT_GO_MASK;
    reg_G3X_DISP3DCNT |= REG_G3X_DISP3DCNT_RO_MASK;
    reg_G3X_DISP3DCNT &= ~(REG_G3X_DISP3DCNT_GO_MASK | REG_G3X_DISP3DCNT_RO_MASK | REG_G3X_DISP3DCNT_THS_MASK);
    reg_G3X_DISP3DCNT = (reg_G3X_DISP3DCNT & ~(REG_G3X_DISP3DCNT_GO_MASK | REG_G3X_DISP3DCNT_RO_MASK)) | 0x10;
    reg_G3X_DISP3DCNT &= (u16) ~(REG_G3X_DISP3DCNT_GO_MASK | REG_G3X_DISP3DCNT_RO_MASK | REG_G3X_DISP3DCNT_ATE_MASK);
    reg_G3X_GXSTAT |= 0x8000;
    reg_G3X_GXSTAT = (reg_G3X_GXSTAT & ~0xc0000000) | 0x80000000;
    G3X_InitMtxStack();
    reg_G3X_CLEAR_COLOR = 0;
    reg_G3X_CLEAR_DEPTH = 0x7fff;
    reg_G3X_CLRIMAGE_OFFSET = 0;
    reg_G3X_FOG_COLOR = 0;
    reg_G3X_FOG_OFFSET = 0;
    reg_G2_BG0CNT &= ~REG_G2_BG0CNT_PRIORITY_MASK;
    G3X_InitTable();
    reg_G3_POLYGON_ATTR = 0x1f0080;
    reg_G3_TEXIMAGE_PARAM = 0;
    reg_G3_TEXPLTT_BASE = 0;
}

// Waits for the geometry engine, resets the matrix stacks and sets the default polygon attributes, texture
// parameters and palette base.
void G3X_Reset(void) {
    while (reg_G3X_GXSTAT & 0x8000000) {
    }
    reg_G3X_GXSTAT |= 0x8000;
    reg_G3X_DISP3DCNT |= REG_G3X_DISP3DCNT_GO_MASK;
    reg_G3X_DISP3DCNT |= REG_G3X_DISP3DCNT_RO_MASK;
    G3X_ResetMtxStack();
    reg_G3_POLYGON_ATTR = 0x1f0080;
    reg_G3_TEXIMAGE_PARAM = 0;
    reg_G3_TEXPLTT_BASE = 0;
}

// Writes 128 zero words to the geometry FIFO, then waits for the geometry engine.
void G3X_ClearFifo(void) {
    GXi_NopClearFifo128_(&reg_G3X_GXFIFO);
    while (reg_G3X_GXSTAT & 0x8000000) {
    }
}

// Pops the projection and position vector stacks to their bottom and loads the identity matrix into the texture,
// projection and position vector matrices.
void G3X_InitMtxStack(void) {
    s32 positionLevel;
    s32 projectionLevel;

    reg_G3X_GXSTAT |= 0x8000;
    while (G3X_GetMtxStackLevelPV(&positionLevel) != 0) {
    }
    while (G3X_GetMtxStackLevelPJ(&projectionLevel) != 0) {
    }
    reg_G3_MTX_MODE = 3;
    reg_G3_MTX_IDENTITY = 0;
    reg_G3_MTX_MODE = 0;
    if (projectionLevel != 0) {
        reg_G3_MTX_POP = projectionLevel;
    }
    reg_G3_MTX_IDENTITY = 0;
    reg_G3_MTX_MODE = 2;
    reg_G3_MTX_POP = positionLevel;
    reg_G3_MTX_IDENTITY = 0;
}

// As G3X_InitMtxStack, except that the projection matrix does not get the identity matrix.
void G3X_ResetMtxStack(void) {
    s32 positionLevel;
    s32 projectionLevel;

    reg_G3X_GXSTAT |= 0x8000;
    while (G3X_GetMtxStackLevelPV(&positionLevel) != 0) {
    }
    while (G3X_GetMtxStackLevelPJ(&projectionLevel) != 0) {
    }
    reg_G3_MTX_MODE = 3;
    reg_G3_MTX_IDENTITY = 0;
    reg_G3_MTX_MODE = 0;
    if (projectionLevel != 0) {
        reg_G3_MTX_POP = projectionLevel;
    }
    reg_G3_MTX_MODE = 2;
    reg_G3_MTX_POP = positionLevel;
    reg_G3_MTX_IDENTITY = 0;
}

void G3X_SetClearColor(u32 rgb, u32 alpha, u16 depth, u32 polygonID, BOOL fog) {
    u32 value;

    value = rgb | (alpha << 16) | (polygonID << 24);
    if (fog != 0) {
        value |= 0x8000;
    }
    reg_G3X_CLEAR_COLOR = value;
    reg_G3X_CLEAR_DEPTH = depth;
}
