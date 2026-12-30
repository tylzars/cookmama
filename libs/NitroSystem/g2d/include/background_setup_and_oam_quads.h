#pragma once

#include "types.h"

// Fields of an OAM entry read as one word, mAttr01.
#define OAM_ATTR_Y_MASK 0xff
#define OAM_ATTR_AFFINE_ON 0x100
#define OAM_ATTR_AFFINE_DOUBLE 0x300
#define OAM_ATTR_AFFINE_MASK 0x300
#define OAM_ATTR_MOSAIC 0x1000
#define OAM_ATTR_X_MASK 0x1ff0000
#define OAM_ATTR_AFFINE_INDEX_MASK 0x3e000000
#define OAM_ATTR_FLIP_MASK 0x30000000
#define OAM_ATTR_SHAPE_SIZE_MASK 0xc000c000

// The character mapping bits of ImageProxy.mMapping.
#define OBJ_CHAR_BOUNDARY_MASK 0x700000

struct PackedOam;
struct TexImageInfo;
struct TexRect;
struct ScreenData;
struct CharsData;
struct CharPosition;
struct PaletteDataView;
struct PaletteSlotTable;
struct OamSizeRow;
struct OamTexSizeRow;

struct PackedOam {
    /* 0 */ s32 mAttr01;
    /* 4 */ s32 mAttr2;
};

enum QuadTexFormat {
    QUAD_TEX_NONE,
    QUAD_TEX_A3I5,
    QUAD_TEX_PLTT4,
    QUAD_TEX_PLTT16,
    QUAD_TEX_PLTT256,
};

struct TexImageInfo {
    /* 00 */ s32 mSizeS;
    /* 04 */ s32 mSizeT;
    /* 08 */ enum QuadTexFormat mTexFormat;
    /* 0c */ s32 mExtendedPltt;
    /* 10 */ s32 mColor0Transparent;
    /* 14 */ s32 mMapping;
};

struct TexRect {
    /* 00 */ s32 mLeft;
    /* 04 */ s32 mTop;
    /* 08 */ s32 mRight;
    /* 0c */ s32 mBottom;
    /* 10 */ s32 mWidth;
    /* 14 */ s32 mHeight;
};

// Values of ScreenData.mFormat.
#define SCREEN_FORMAT_TEXT 0
#define SCREEN_FORMAT_AFFINE 1
#define SCREEN_FORMAT_AFFINE_EXT 2

struct ScreenData {
    /* 0 */ u16 mWidth;
    /* 2 */ u16 mHeight;
    /* 4 */ u16 mColorMode;
    /* 6 */ u16 mFormat;
    /* 8 */ s32 mSize;
    /* c */ u16 mData[1];
};

struct OamSizeRow {
    /* 0 */ u16 mSizes[4];
};

struct OamTexSizeRow {
    /* 0 */ s32 mSizes[4];
};

extern const s32 gTexFormatByColorMode[];
extern const s32 gPowersOfTwo[];
extern const struct OamTexSizeRow gOamTexSizeS[];
extern const struct OamTexSizeRow gOamTexSizeT[];
extern s32 gQuadDepthStep;
extern s32 gQuadDepthEnabled;
extern void (*gOamTexCoordCallback)();
extern s32 gQuadDepth;

void DrawOamQuad(s32 x, s32 y, s32 z, void *oam, struct TexImageInfo *image, s32 charAddr, s32 plttAddr);
s32 GetQuadDepthStep(void);
s32 SetQuadDepthStep(s32 step);
void ResetQuadDepth(void);
void SetQuadDepthEnabled(s32 enabled);
void SetOamTexture(struct PackedOam *oam, struct TexImageInfo *image, u32 charAddr, s32 plttAddr, struct TexRect *rect);
void CopyScreenRect(u16 *dest, struct ScreenData *screen, s32 srcX, s32 srcY, s32 destX, s32 destY, s32 destWidth,
                    s32 width, s32 height);
void SetupBg(s32 bgIndex, struct ScreenData *screen, struct CharsData *chars, struct PaletteDataView *pltt,
             struct CharPosition *position, struct PaletteSlotTable *slots, s32 screenBase, s32 charBase);
void UploadBgData(s32 bgIndex, void *screen, struct CharsData *chars, struct PaletteDataView *pltt,
                  struct CharPosition *position, struct PaletteSlotTable *slots);
void CopyScreenRect16(s32 dest, struct ScreenData *screen, s32 srcX, s32 srcY, s32 destX, s32 destY, s32 destWidth,
                      s32 width, s32 height);
void CopyScreenRect8(s32 dest, struct ScreenData *screen, s32 srcX, s32 srcY, s32 destX, s32 destY, s32 destWidth,
                     s32 width, s32 height);
