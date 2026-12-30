#include "background_setup_and_oam_quads.h"
#include "halfword_copy_clear_and_dma_transfers.h"
#include "file_path_and_open_close_commands.h"
#include "system/sound_renderers_memory_and_picture_loading.h"
#include "cell_drawing_and_background_setup.h"
#include "oam_size_tables.h"

const s32 gTexFormatByColorMode[2] = {3, 4};
const s32 gPowersOfTwo[8] = {1, 2, 4, 8, 0x10, 0x20, 0x40, 0x80};
const struct OamTexSizeRow gOamTexSizeS[3] = {{{0, 1, 2, 3}}, {{1, 2, 2, 3}}, {{0, 0, 1, 2}}};
const struct OamTexSizeRow gOamTexSizeT[3] = {{{0, 1, 2, 3}}, {{0, 0, 1, 2}}, {{1, 2, 2, 3}}};
s32 gQuadDepthStep = -0x1000;
void (*gOamTexCoordCallback)();
s32 gQuadDepth;
s32 gQuadDepthEnabled;

void CopyScreenRect8(s32 dest, struct ScreenData *screen, s32 srcX, s32 srcY, s32 destX, s32 destY, s32 destWidth,
                     s32 width, s32 height) {
    s32 srcStride = (u32) screen->mWidth >> 3;
    s32 endY = srcY + height;
    s32 rowBytes = width * sizeof(u8);
    u8 *src = (u8 *) screen->mData + (srcX + srcY * srcStride);
    u8 *dst = (u8 *) dest + (destX + destY * destWidth);
    s32 row;

    for (row = srcY; row < endY; row++) {
        MI_CpuCopy8(src, dst, rowBytes);
        src += srcStride;
        dst += destWidth;
    }
}

void CopyScreenRect16(s32 dest, struct ScreenData *screen, s32 srcX, s32 srcY, s32 destX, s32 destY, s32 destWidth,
                      s32 width, s32 height) {
    s32 srcStride = (u32) screen->mWidth >> 3;
    s32 endY = srcY + height;
    u16 *src;
    u16 *dst;
    s32 row;
    s32 rowBytes;

    rowBytes = width * sizeof(u16);
    src = &screen->mData[srcX + srcY * srcStride];
    dst = (u16 *) dest + (destX + destY * destWidth);
    for (row = srcY; row < endY; row++) {
        MIi_CpuCopy16(src, dst, rowBytes);
        src += srcStride;
        dst += destWidth;
    }
}

void UploadBgData(s32 bgIndex, void *screen, struct CharsData *chars, struct PaletteDataView *pltt,
                  struct CharPosition *position, struct PaletteSlotTable *slots) {
    if (pltt != NULL && screen != NULL) {
        UploadBgPalette(bgIndex, pltt, screen, slots);
    }
    if (chars != NULL) {
        UploadBgChars(bgIndex, chars, position);
    }
    if (screen == NULL) {
        return;
    }
    UploadBgScreen(bgIndex, screen);
}

void SetupBg(s32 bgIndex, struct ScreenData *screen, struct CharsData *chars, struct PaletteDataView *pltt,
             struct CharPosition *position, struct PaletteSlotTable *slots, s32 screenBase, s32 charBase) {
    struct CharsData *charData;

    charData = chars;
    SetupBgControl(bgIndex, screen->mFormat, screen->mColorMode == 0 ? NULL : (void *) 1, screen->mWidth,
                   screen->mHeight, screenBase, charBase);
    UploadBgData(bgIndex, screen, charData, pltt, position, slots);
}

void CopyScreenRect(u16 *dest, struct ScreenData *screen, s32 srcX, s32 srcY, s32 destX, s32 destY, s32 destWidth,
                    s32 width, s32 height) {
    s32 format;

    format = screen->mFormat;
    switch (format) {
        case SCREEN_FORMAT_TEXT:
            CopyTextScreenRect(dest, screen, srcX, srcY, destX, destY, destWidth, width, height);
            break;
        case SCREEN_FORMAT_AFFINE:
            CopyScreenRect8((s32) dest, screen, srcX, srcY, destX, destY, destWidth, width, height);
            break;
        case SCREEN_FORMAT_AFFINE_EXT:
            CopyScreenRect16((s32) dest, screen, srcX, srcY, destX, destY, destWidth, width, height);
            break;
    }
}

void SetOamTexture(struct PackedOam *oam, struct TexImageInfo *image, u32 charAddr, s32 plttAddr,
                   struct TexRect *rect) {
    s32 shapeSize;
    s32 size;
    s32 shape;
    s32 mapping;
    s32 character;
    u16 shapeRow;
    u16 sizeColumn;
    s32 attr;
    s32 flipH;
    s32 flipV;
    s32 leftEdge;
    s32 topEdge;
    void (*callback)();
    u16 pltt;
    s32 format;

    shapeSize = oam->mAttr01 & OAM_ATTR_SHAPE_SIZE_MASK;
    size = (u32) (shapeSize & 0xc0000000) >> 0x1e;
    shape = (shapeSize & 0xc000) >> 0xe;
    character = (u16) ((u32) (oam->mAttr2 << 0x16) >> 0x16);
    rect->mWidth = ((struct OamSizeRow *) gOamWidths)[shape].mSizes[size];
    rect->mHeight = ((struct OamSizeRow *) gOamHeights)[shape].mSizes[size];
    mapping = image->mMapping;
    if (mapping == 0) {
        *(volatile s32 *) 0x40004a8 = (charAddr >> 3) | (image->mTexFormat << 0x1a) | 0x40000000 |
                                      (image->mSizeS << 0x14) | (image->mSizeT << 0x17) |
                                      (image->mColor0Transparent << 0x1d);
        if (image->mTexFormat == QUAD_TEX_PLTT256) {
            character = (u16) (character >> 1);
        }
        rect->mLeft = (character & (gPowersOfTwo[image->mSizeS] - 1)) << 0xf;
        rect->mTop = character >> image->mSizeS << 0xf;
    } else {
        shapeRow = shape;
        sizeColumn = size;
        *(volatile s32 *) 0x40004a8 =
            (image->mTexFormat << 0x1a) |
            (u32) (charAddr + (character << ((mapping & OBJ_CHAR_BOUNDARY_MASK) >> 0x14) + 5)) >> 3 | 0x40000000 |
            (gOamTexSizeS[shapeRow].mSizes[sizeColumn] << 0x14) | (gOamTexSizeT[shapeRow].mSizes[sizeColumn] << 0x17) |
            (image->mColor0Transparent << 0x1d);
        rect->mLeft = 0;
        rect->mTop = 0;
    }
    rect->mRight = rect->mLeft + (rect->mWidth << 0xc);
    rect->mBottom = rect->mTop + (rect->mHeight << 0xc);
    attr = oam->mAttr01;
    flipV = (u32) (attr << 2) >> 0x1f;
    flipH = (u32) (attr << 3) >> 0x1f;
    if (flipH != 0) {
        leftEdge = rect->mLeft;
        rect->mLeft = rect->mRight;
        rect->mRight = leftEdge;
    }
    if (flipV != 0) {
        topEdge = rect->mTop;
        rect->mTop = rect->mBottom;
        rect->mBottom = topEdge;
    }
    callback = gOamTexCoordCallback;
    if (callback != NULL) {
        callback(rect, &rect->mTop, &rect->mRight, &rect->mBottom, flipH, flipV);
    }
    format = gTexFormatByColorMode[(u32) (oam->mAttr01 << 0x12) >> 0x1f];
    pltt = (u32) (oam->mAttr2 << 0x10) >> 0x1c;
    *(volatile s32 *) 0x40004ac = (u32) (plttAddr + (image->mExtendedPltt != 0 ? pltt << 9
                                                     : format == 4             ? 0
                                                                               : pltt << 5)) >>
                                  4 - (format == 2);
}

void SetQuadDepthEnabled(s32 enabled) {
    gQuadDepthEnabled = enabled;
}

void ResetQuadDepth(void) {
    gQuadDepth = 0;
}

s32 SetQuadDepthStep(s32 step) {
    gQuadDepthStep = step;
    return step;
}

s32 GetQuadDepthStep(void) {
    return gQuadDepthStep;
}

static inline s32 GetQuadOamEffect(s32 *attr) {
    s32 attr01 = *attr;
    s32 effect = attr01 & OAM_ATTR_AFFINE_MASK;

    if (effect == OAM_ATTR_AFFINE_ON || effect == OAM_ATTR_AFFINE_DOUBLE) {
        return effect;
    }
    return effect | (attr01 & OAM_ATTR_FLIP_MASK);
}

static inline void SendQuadTexCoord(u32 coordT, u32 coordS) {
    coordS = (s32) coordS << 8;
    coordT = (s32) coordT << 8;
    *(volatile s32 *) 0x4000488 = (u16) ((s32) coordS >> 0x10) | (u16) ((s32) coordT >> 0x10) << 0x10;
}

void DrawOamQuad(s32 x, s32 y, s32 z, void *oam, struct TexImageInfo *image, s32 charAddr, s32 plttAddr) {
    struct TexRect rect;
    s32 effect;
    s32 height;

    SetOamTexture(oam, image, charAddr, plttAddr, &rect);
    effect = GetQuadOamEffect(oam);
    if (effect == OAM_ATTR_AFFINE_DOUBLE) {
        s32 attr = *(s32 *) oam & OAM_ATTR_SHAPE_SIZE_MASK;
        s32 size = (u32) (attr & 0xc0000000) >> 0x1e;
        s32 shape = (attr & 0xc000) >> 0xe;
        s32 halfWidth = gOamWidths[shape].mSizes[size] >> 1;
        s32 halfHeight = gOamHeights[shape].mSizes[size] >> 1;
        s32 depth = gQuadDepthEnabled != 0 ? gQuadDepth + (z << 0xc) : z << 0xc;

        *(volatile s32 *) 0x4000470 = (x + halfWidth) << 0xc;
        *(volatile s32 *) 0x4000470 = (y + halfHeight) << 0xc;
        *(volatile s32 *) 0x4000470 = depth;
    } else {
        s32 depth = gQuadDepthEnabled != 0 ? gQuadDepth + (z << 0xc) : z << 0xc;

        *(volatile s32 *) 0x4000470 = x << 0xc;
        *(volatile s32 *) 0x4000470 = y << 0xc;
        *(volatile s32 *) 0x4000470 = depth;
    }
    height = rect.mHeight;
    *(volatile s32 *) 0x400046c = rect.mWidth << 0xc;
    *(volatile s32 *) 0x400046c = height << 0xc;
    *(volatile s32 *) 0x400046c = 0x1000;
    *(volatile s32 *) 0x4000500 = 1;
    SendQuadTexCoord(rect.mBottom, rect.mLeft);
    *(volatile s32 *) 0x4000490 = 0x10000;
    SendQuadTexCoord(rect.mBottom, rect.mRight);
    *(volatile s32 *) 0x4000490 = 0x10040;
    SendQuadTexCoord(rect.mTop, rect.mRight);
    *(volatile s32 *) 0x4000490 = 0x40;
    SendQuadTexCoord(rect.mTop, rect.mLeft);
    *(volatile s32 *) 0x4000490 = 0;
    *(volatile s32 *) 0x4000504 = 0;
    if (gQuadDepthEnabled == FALSE) {
        return;
    }
    gQuadDepth += gQuadDepthStep;
}
