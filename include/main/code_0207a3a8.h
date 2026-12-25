#pragma once

#include "types.h"

struct PackedOam;
struct TexImageInfo;
struct TexRect;
struct ScreenData;
struct Unk0207a9cc;
struct Unk0207ae64;
struct Unk0207ae64B;
struct Unk0207b398;
struct PaletteSlotTable;
struct OamSizeRow;
struct OamTexSizeRow;

struct PackedOam {
    /* 0 */ s32 mAttr01;
    /* 4 */ s32 mAttr2;
};

enum QuadTexFormat {
    UNK020771B8D_08_0,
    UNK020771B8D_08_1,
    UNK020771B8D_08_2,
    UNK020771B8D_08_3,
    UNK020771B8D_08_4,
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

struct ScreenData {
    /* 0 */ u16 mWidth;
    /* 2 */ u16 mHeight;
    /* 4 */ u16 mUnk_04;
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

extern const struct OamSizeRow gOamHeights[];
extern const struct OamSizeRow gOamWidths[];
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
void SetupBg(s32 bgIndex, struct Unk0207a9cc *screen, struct Unk0207ae64 *chars, struct Unk0207b398 *pltt,
             struct Unk0207ae64B *position, struct PaletteSlotTable *slots, s32 screenBase, s32 charBase);
void UploadBgData(s32 bgIndex, void *screen, struct Unk0207ae64 *chars, struct Unk0207b398 *pltt,
                  struct Unk0207ae64B *position, struct PaletteSlotTable *slots);
void CopyScreenRect16(s32 dest, struct ScreenData *screen, s32 srcX, s32 srcY, s32 destX, s32 destY, s32 destWidth,
                      s32 width, s32 height);
void CopyScreenRect8(s32 dest, s32 screen, s32 srcX, s32 srcY, s32 destX, s32 destY, s32 destWidth, s32 width,
                     s32 height);
