#include "main/code_0202ae20.h"
#include "cell_data_unpack.h"
#include "code_02006440.h"
#include "code_02077104.h"
#include "code_02078964.h"
#include "code_02078b2c.h"
#include "code_02078f20.h"
#include "main/code_020187d8.h"
#include "main/code_020194b8.h"
#include "main/code_0201a04c.h"
#include "main/code_0202a2a0.h"
#include "main/code_0202bb04.h"
#include "main/code_02053080.h"
#include "sprite_animation_control.h"

struct ImageQuad **gFreeImageQuadTop = gFreeImageQuads;
struct Unk0207754c **gFreeCellAnimTop = gFreeCellAnims;
struct Unk0210bc6c gPictures[512];

s32 gObjPictureCount;
void *gPicturesEnd;
struct Unk0210bc6c *gPicturesStart;
void *gLastPicture;
struct Unk0207754c *gFreeCellAnims[255];
struct Unk0207754c *gFreeCellAnimsEnd[1];
struct ImageQuad *gFreeImageQuads[511];
struct ImageQuad *gFreeImageQuadsEnd[1];
struct Unk0207754c gCellAnimPool[256];
struct ImageQuad gImageQuadPool[512];

void SetPictureAnimsPaused(s32 kind, s32 paused) {
    s32 index;
    struct Unk0210bc6c *picture;

    picture = gPictures;
    index = 0;
    do {
        if (kind == picture->mKind && picture->mCellAnim != NULL) {
            if (paused != 0) {
                picture->mFlags |= 0x100;
            } else {
                picture->mFlags &= ~0x100;
            }
        }
        index++;
        picture++;
    } while (index < 0x200);
}

void SetPicturesHiddenByFlags(s32 mask, s32 hidden) {
    s32 index;
    struct Unk0210bc6c *picture;

    picture = gPictures;
    index = 0;
    do {
        if (picture->mKind != 0) {
            if ((mask & picture->mFlags) != 0) {
                if (hidden != 0) {
                    picture->mFlags |= 0x200;
                } else {
                    picture->mFlags &= ~0x200;
                }
            }
        }
        index++;
        picture++;
    } while (index < 0x200);
}

void DrawMainPictures(void) {
    s32 index;
    struct Unk0210bc6c *picture;

    picture = gPictures;
    index = 0;
    do {
        if (picture->mKind == 3) {
            DrawPicture(3, gRendererMain, picture);
        }
        index++;
        picture++;
    } while (index < 0x200);
}

void DrawSubPictures(void) {
    s32 index;
    struct Unk0210bc6c *picture;

    picture = gPictures;
    index = 0;
    do {
        if (picture->mKind == 4) {
            DrawPicture(4, gRendererSub, picture);
        }
        index++;
        picture++;
    } while (index < 0x200);
}

void Draw3dCellPictures(void) {
    s32 index;
    struct Unk0210bc6c *picture;

    picture = gPictures;
    index = 0;
    do {
        if (picture->mKind == 1) {
            DrawPicture(1, gRenderer3d, picture);
        }
        index++;
        picture++;
    } while (index < 0x200);
}

void DrawImagePictures(void) {
    s32 index;
    struct Unk0210bc6c *picture;

    picture = gPictures;
    index = 0;
    do {
        if (picture->mKind == 2 && picture->mQuad) {
            DrawImagePicture(picture);
        }
        index++;
        picture++;
    } while (index < 0x200);
}

void DrawPicture(s32 kind, u8 *surface, struct Unk0210bc6c *picture) {
    s32 *flipWords;
    struct Unk0210bc6c *flagPicture;
    struct Unk0210bc6c *deletePicture;
    struct PictureFiles *files;
    s32 flags;
    s32 polygonId;
    struct Unk0210bc6c *picture3d;
    struct Unk0210bc6c *mainPicture;
    struct Unk0210bc6c *subPicture;
    struct Unk0210bc6c *animPicture;
    struct Unk0207754c *cellAnim;
    struct Unk0210bc6c *pausePicture;
    s32 animFlags;
    struct Unk0210bc6c *cellPicture;
    struct FlipFlags flip;

    flipWords = (s32 *) &flip;
    flipWords[0] = 0;
    flipWords[1] = 0;
    if (IsPictureDrawable(picture) != 0) {
        flagPicture = picture;
        if ((flagPicture->mFlags & 0x40) != 0 && IsPictureAnimFinished(flagPicture) == 1) {
            deletePicture = picture;
            deletePicture->mFlags = deletePicture->mFlags | 4;
        } else {
            files = picture->mFiles;
            func_02078b2c((struct Unk0207ba00 *) surface, &files->mCharsVram, &files->mPaletteVram);
            func_02078f20();
            switch (kind) {
                case 1:
                    flags = picture->mFlags;
                    if ((flags & 0x30) != 0) {
                        if ((flags & 0x10) != 0) {
                            flip.mX = 1;
                        } else if ((flags & 0x20) != 0) {
                            flip.mY = 1;
                        }
                    }
                    func_02078b40((struct Unk0207b900 *) surface, flip.mX, flip.mY);
                    polygonId = picture->mPriority;
                    *(volatile u32 *) 0x4000480 = picture->mColor;
                    *(volatile u32 *) 0x40004a4 = (picture->mAlpha << 0x10) | ((polygonId << 0x18) | 0x80);
                    picture3d = picture;
                    func_02078dc8(picture3d->mX << 0xc, picture3d->mY << 0xc, 0x3f - picture3d->mPriority << 0xc);
                    ApplyPictureTransform(picture);
                    break;
                case 3:
                    mainPicture = picture;
                    func_02078dc8(mainPicture->mX << 0xc, mainPicture->mY << 0xc, 0);
                    ApplyPictureTransform(picture);
                    break;
                case 4:
                    subPicture = picture;
                    func_02078dc8(subPicture->mX << 0xc, subPicture->mY + 0xc0 << 0xc, 0);
                    ApplyPictureTransform(picture);
                    break;
            }
            animPicture = picture;
            cellAnim = animPicture->mCellAnim;
            if (cellAnim != NULL) {
                if ((animPicture->mFlags & 0x200) == 0) {
                    func_02079170(cellAnim);
                }
                pausePicture = picture;
                animFlags = pausePicture->mFlags;
                if ((animFlags & 0x100) != 0) {
                    if (kind == 4 && GetCooking()->mStepStatus != 0) {
                        SetPictureObjMode(picture, 1);
                    }
                } else {
                    if (kind == 4 && (animFlags & 8) != 0) {
                        SetPictureObjMode(pausePicture, 1);
                    }
                    NNS_G2dTickCellAnimation((NNSG2dCellAnimation *) picture->mCellAnim, 0x1000);
                }
                ApplyPicturePriority(picture);
            } else {
                ApplyPicturePriority(animPicture);
                cellPicture = picture;
                if ((cellPicture->mFlags & 0x200) == 0) {
                    func_020791ec(NNS_G2dGetCellDataByIdx(cellPicture->mFiles->mCells, cellPicture->mImageIndex));
                }
            }
            func_02078ed0();
        }
    }
    if ((picture->mFlags & 4) == 0) {
        return;
    }
    FreePictureAndClearPointer((&picture));
}

void ApplyPictureTransform(struct Unk0210bc6c *picture) {
    const struct Unk0207c53c *sinCos;
    s32 tableIndex;

    if ((picture->mFlags & 2) != 0) {
        sinCos = data_0207c53c;
        tableIndex = picture->mAngle >> 4 << 1;
        func_02078b4c(sinCos->mUnk_00[tableIndex], sinCos->mUnk_00[tableIndex + 1]);
    }
    if ((picture->mFlags & 1) == 0) {
        return;
    }
    func_02078c70(picture->mScaleX, picture->mScaleY, 0x1000);
}

BOOL IsPictureDrawable(struct Unk0210bc6c *picture) {
    if (!picture->mFiles) {
        return FALSE;
    }
    if (picture->mAlpha == 0) {
        return FALSE;
    }
    if (picture->mScaleX == 0 || picture->mScaleY == 0) {
        return FALSE;
    }
    return TRUE;
}

void DrawImagePicture(struct Unk0210bc6c *picture) {
    s32 drawMask;
    struct ImageQuad *quad;

    drawMask = 0xf;
    if ((picture->mFlags & 2) != 0) {
        drawMask |= 0x40;
    }
    func_0207712c(drawMask);
    picture->mQuad->mColor = picture->mColor;
    picture->mQuad->mX = picture->mX;
    picture->mQuad->mY = picture->mY;
    picture->mQuad->mWidth = picture->mWidth;
    picture->mQuad->mHeight = picture->mHeight;
    picture->mQuad->mAngle = 0;
    picture->mQuad->mDepth = 0x3f - picture->mPriority;
    picture->mQuad->mAlpha = picture->mAlpha;
    quad = picture->mQuad;
    *(volatile s32 *) 0x4000444 = 0;
    func_02077104(quad);
    *(volatile s32 *) 0x4000448 = 1;
}

void InitImagePicture(struct Unk0210bc6c *picture) {
    picture->mQuad = AllocImageQuad();
    func_020537c4(picture->mQuad, 0, 0x3c);
    picture->mQuad->mColor = 0x7fff;
    picture->mQuad->mFlipX = 0;
    picture->mQuad->mFlipY = 0;
    picture->mQuad->mImage = &picture->mFiles->mCharsVram.mUnk_0c;
    picture->mQuad->mImageAddress = picture->mFiles->mCharsVram.mUnk_00[0];
    picture->mQuad->mPaletteAddress = picture->mFiles->mPaletteVram.mUnk_08[0];
    picture->mQuad->mPaletteNumber = 0;
    picture->mQuad->mAlpha = 0x1f;
}

void SetImagePictureRect(struct Unk0210bc6c *picture, s32 left, s32 top, s32 width, u16 height) {
    picture->mWidth = width;
    picture->mHeight = height;
    picture->mQuad->mSourceLeft = left << 0xc;
    picture->mQuad->mSourceTop = top << 0xc;
    picture->mQuad->mSourceRight = left + width << 0xc;
    picture->mQuad->mSourceBottom = top + height << 0xc;
}

void InitImageQuadPool(void) {
    u32 index;

    for (index = 0; index < 0x200; index++) {
        gFreeImageQuads[index] = &gImageQuadPool[index];
    }
}

struct ImageQuad *AllocImageQuad(void) {
    struct ImageQuad **top;
    struct ImageQuad *quad;

    if (gFreeImageQuadTop == gFreeImageQuadsEnd) {
        OS_Terminate();
    }
    top = gFreeImageQuadTop;
    quad = *top;
    gFreeImageQuadTop = top + 1;
    return quad;
}

void FreeImageQuadAndClearPointer(struct ImageQuad **quad) {
    *--gFreeImageQuadTop = *quad;
    *quad = NULL;
}

void InitCellAnimPool(void) {
    u32 index;

    for (index = 0; index < 0x100; index++) {
        gFreeCellAnims[index] = &gCellAnimPool[index];
    }
}

struct Unk0207754c *AllocCellAnim(void) {
    struct Unk0207754c **top;
    struct Unk0207754c *cellAnim;

    if (gFreeCellAnimTop == gFreeCellAnimsEnd) {
        OS_Terminate();
    }
    top = gFreeCellAnimTop;
    cellAnim = *top;
    gFreeCellAnimTop = top + 1;
    return cellAnim;
}

void FreeCellAnimAndClearPointer(struct Unk0207754c **cellAnim) {
    *--gFreeCellAnimTop = *cellAnim;
    *cellAnim = NULL;
}

void InitPictures(void) {
    gLastPicture = gPictures;
    gPicturesStart = gPictures;
    gPicturesEnd = gImageQuadPool;
    gObjPictureCount = 0;
    InitCellAnimPool();
    InitImageQuadPool();
}

void FreePicturesWithFlags(s32 mask) {
    s32 index;
    struct Unk0210bc6c *picture;

    for (index = 0; index < 0x200; index++) {
        picture = &gPicturesStart[index];
        if (picture->mKind != 0 && (picture->mFlags & mask) != 0) {
            FreePictureAndClearPointer(&picture);
        }
    }
}

void FreePicturesWithoutFlags(s32 mask) {
    s32 index;
    struct Unk0210bc6c *picture;

    for (index = 0; index < 0x200; index++) {
        picture = &gPicturesStart[index];
        if (picture->mKind != 0 && (picture->mFlags & mask) == 0) {
            FreePictureAndClearPointer(&picture);
        }
    }
}

struct Unk0210bc6c *FreePictureAndClearPointer(struct Unk0210bc6c **pictureSlot) {
    struct Unk0210bc6c *picture;
    struct Unk0210bc6c *animOwner;
    struct Unk0210bc6c *quadOwner;

    picture = *pictureSlot;
    if (!picture) {
        return picture;
    }
    if ((u32) (picture->mKind - 3) <= 1) {
        gObjPictureCount = gObjPictureCount - 1;
    }
    animOwner = *pictureSlot;
    if (animOwner->mCellAnim != NULL) {
        FreeCellAnimAndClearPointer(&animOwner->mCellAnim);
    }
    quadOwner = *pictureSlot;
    if (quadOwner->mQuad != NULL) {
        FreeImageQuadAndClearPointer(&quadOwner->mQuad);
    }
    func_020537c4(*pictureSlot, 0, 0x2c);
    *pictureSlot = NULL;
    return NULL;
}

void FreePicturesOfKind(s32 kind) {
    s32 index;
    struct Unk0210bc6c *picture;

    for (index = 0; index < 0x200; index++) {
        picture = &gPicturesStart[index];
        if (picture->mKind == kind) {
            FreePictureAndClearPointer(&picture);
        }
    }
}

void FreeAllPictures(void) {
    s32 index;
    struct Unk0210bc6c *picture;

    for (index = 0; index < 0x200; index++) {
        picture = &gPicturesStart[index];
        FreePictureAndClearPointer(&picture);
    }
    gObjPictureCount = 0;
}

void *CreatePicture(s32 kind, void *files, s32 cell, s32 anim, u16 flags) {
    struct Unk0210bc6c *picture;

    picture = (struct Unk0210bc6c *) gLastPicture + 1;
    while (picture != gLastPicture) {
        if (gPicturesStart != picture) {
            if (picture >= (struct Unk0210bc6c *) gPicturesEnd) {
                picture = gPicturesStart - 1;
            } else if (picture->mKind == 0) {
                break;
            }
        }
        picture++;
    }
    if (picture == gLastPicture) {
        return NULL;
    }
    gLastPicture = picture;
    if ((u32) (kind - 3) <= 1) {
        gObjPictureCount = gObjPictureCount + 1;
    }
    InitPicture(kind, (struct Unk0210bc6c *) picture, files, cell, anim, flags);
    return picture;
}

void PlacePicture(struct Unk0210bc6c *picture, s16 x, s16 y, s16 priority) {
    picture->mX = x;
    picture->mY = y;
    picture->mPriority = priority;
}

struct Unk0210bc6c *SetPictureColor(struct Unk0210bc6c *picture, s32 red, s32 green, s32 blue) {
    picture->mColor = red | (green << 5) | (blue << 0xa);
    return picture;
}

void ShiftPictures(s32 mask, s32 addX, s32 addY) {
    s32 index;
    struct Unk0210bc6c *picture;

    for (index = 0; index < 0x200; index++) {
        picture = &gPicturesStart[index];
        if (picture->mKind != 0) {
            if ((picture->mFlags & mask) == 0) {
                picture->mX = picture->mX + addX;
            }
            picture->mY = picture->mY + addY;
        }
    }
}

void GetPictureRect(struct Unk0202ae20 *picture, struct Rect *rect) {
    s32 width;
    s32 height;
    s16 *bounds;

    if (picture->mUnk_00 == 2) {
        rect->mLeft = picture->mUnk_06;
        ClampS16(&rect->mLeft, 0, 0x100);
        rect->mTop = picture->mUnk_08;
        ClampS16(&rect->mTop, 0, 0xc0);
        rect->mRight = picture->mUnk_06 + picture->mUnk_14;
        ClampS16(&rect->mRight, 0, 0x100);
        rect->mBottom = picture->mUnk_08 + picture->mUnk_16;
        ClampS16(&rect->mBottom, 0, 0xc0);
        return;
    }
    width = picture->mUnk_14;
    height = picture->mUnk_16;
    if ((picture->mUnk_04 & 0x80) != 0) {
        bounds = &NNS_G2dGetCellDataByIdx(picture->mUnk_20->mUnk_20, picture->mUnk_18)->mMaxX;
        rect->mLeft = picture->mUnk_06 + bounds[2];
        rect->mTop = picture->mUnk_08 + bounds[3];
        rect->mRight = rect->mLeft + picture->mUnk_14;
        rect->mBottom = rect->mTop + picture->mUnk_16;
    } else {
        rect->mLeft = picture->mUnk_06 - width / 2;
        rect->mTop = picture->mUnk_08 - height / 2;
        rect->mRight = picture->mUnk_06 + width / 2;
        rect->mBottom = picture->mUnk_08 + height / 2;
    }
    ClampS16(&rect->mLeft, 0, 0x100);
    ClampS16(&rect->mTop, 0, 0xc0);
    ClampS16(&rect->mRight, 0, 0x100);
    ClampS16(&rect->mBottom, 0, 0xc0);
}
