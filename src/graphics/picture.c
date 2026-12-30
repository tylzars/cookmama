#include "fixed_arctangent.h"
#include "graphics/picture.h"
#include "cell_data_unpack.h"
#include "terminate_by_endless_halt.h"
#include "textured_quad_drawing.h"
#include "cell_animation_sequence_and_frame.h"
#include "cell_renderer_drawing_and_matrix_stack.h"
#include "cooking/cooking_state_and_save_data.h"
#include "cooking/recipes_and_cooking_progress.h"
#include "menu/error_screen.h"
#include "menu/step_select.h"
#include "menu/clamp_press_helpers_and_info_menu.h"
#include "graphics/shapes_display_and_picture_setup.h"
#include "system/memory_and_string_wrappers.h"
#include "sprite_animation_control.h"

NNSG2dCellAnimation **gFreeCellAnimTop = gFreeCellAnims;
struct ImageQuad **gFreeImageQuadTop = gFreeImageQuads;
struct Picture gPictures[512];

s32 gObjPictureCount;
void *gLastPicture;
struct Picture *gPicturesStart;
void *gPicturesEnd;
NNSG2dCellAnimation *gFreeCellAnims[256];
struct ImageQuad *gFreeImageQuads[512];
NNSG2dCellAnimation gCellAnimPool[256];
struct ImageQuad gImageQuadPool[512];

void SetPictureAnimsPaused(s32 kind, s32 paused) {
    s32 index;
    struct Picture *picture;

    picture = gPictures;
    index = 0;
    do {
        if (kind == picture->mKind && picture->mCellAnim != NULL) {
            if (paused != 0) {
                picture->mFlags |= PICTURE_ANIM_PAUSED;
            } else {
                picture->mFlags &= ~PICTURE_ANIM_PAUSED;
            }
        }
        index++;
        picture++;
    } while (index < 0x200);
}

void SetPicturesHiddenByFlags(s32 mask, s32 hidden) {
    s32 index;
    struct Picture *picture;

    picture = gPictures;
    index = 0;
    do {
        if (picture->mKind != 0) {
            if ((mask & picture->mFlags) != 0) {
                if (hidden != 0) {
                    picture->mFlags |= PICTURE_HIDDEN;
                } else {
                    picture->mFlags &= ~PICTURE_HIDDEN;
                }
            }
        }
        index++;
        picture++;
    } while (index < 0x200);
}

void DrawMainPictures(void) {
    s32 index;
    struct Picture *picture;

    picture = gPictures;
    index = 0;
    do {
        if (picture->mKind == PICTURE_KIND_MAIN) {
            DrawPicture(PICTURE_KIND_MAIN, &gRendererMain, picture);
        }
        index++;
        picture++;
    } while (index < 0x200);
}

void DrawSubPictures(void) {
    s32 index;
    struct Picture *picture;

    picture = gPictures;
    index = 0;
    do {
        if (picture->mKind == PICTURE_KIND_SUB) {
            DrawPicture(PICTURE_KIND_SUB, &gRendererSub, picture);
        }
        index++;
        picture++;
    } while (index < 0x200);
}

void Draw3dCellPictures(void) {
    s32 index;
    struct Picture *picture;

    picture = gPictures;
    index = 0;
    do {
        if (picture->mKind == PICTURE_KIND_3D_CELL) {
            DrawPicture(PICTURE_KIND_3D_CELL, &gRenderer3d, picture);
        }
        index++;
        picture++;
    } while (index < 0x200);
}

void DrawImagePictures(void) {
    s32 index;
    struct Picture *picture;

    picture = gPictures;
    index = 0;
    do {
        if (picture->mKind == PICTURE_KIND_3D_IMAGE && picture->mQuad) {
            DrawImagePicture(picture);
        }
        index++;
        picture++;
    } while (index < 0x200);
}

void DrawPicture(s32 kind, struct CellRenderer *surface, struct Picture *picture) {
    s32 *flipWords;
    struct Picture *flagPicture;
    struct Picture *deletePicture;
    struct PictureFiles *files;
    s32 flags;
    s32 polygonId;
    struct Picture *picture3d;
    struct Picture *mainPicture;
    struct Picture *subPicture;
    struct Picture *animPicture;
    NNSG2dCellAnimation *cellAnim;
    struct Picture *pausePicture;
    s32 animFlags;
    struct Picture *cellPicture;
    struct FlipFlags flip;

    flipWords = (s32 *) &flip;
    flipWords[0] = 0;
    flipWords[1] = 0;
    if (IsPictureDrawable(picture) != 0) {
        flagPicture = picture;
        if ((flagPicture->mFlags & PICTURE_FREE_AT_END) != 0 && IsPictureAnimFinished(flagPicture) == 1) {
            deletePicture = picture;
            deletePicture->mFlags = deletePicture->mFlags | PICTURE_FREE;
        } else {
            files = picture->mFiles;
            SetRendererProxiesWrapper((struct RendererProxyView *) surface, &files->mCharsVram, &files->mPaletteVram);
            PushMtxStack();
            switch (kind) {
                case PICTURE_KIND_3D_CELL:
                    flags = picture->mFlags;
                    if ((flags & 0x30) != 0) {
                        if ((flags & PICTURE_FLIP_X) != 0) {
                            flip.mX = 1;
                        } else if ((flags & PICTURE_FLIP_Y) != 0) {
                            flip.mY = 1;
                        }
                    }
                    SetRendererFlipWrapper((struct RendererFlipView *) surface, flip.mX, flip.mY);
                    polygonId = picture->mPriority;
                    *(volatile u32 *) 0x4000480 = picture->mColor;
                    *(volatile u32 *) 0x40004a4 = (picture->mAlpha << 0x10) | ((polygonId << 0x18) | 0x80);
                    picture3d = picture;
                    TranslateMtxStack(picture3d->mX << 0xc, picture3d->mY << 0xc, 0x3f - picture3d->mPriority << 0xc);
                    ApplyPictureTransform(picture);
                    break;
                case PICTURE_KIND_MAIN:
                    mainPicture = picture;
                    TranslateMtxStack(mainPicture->mX << 0xc, mainPicture->mY << 0xc, 0);
                    ApplyPictureTransform(picture);
                    break;
                case PICTURE_KIND_SUB:
                    subPicture = picture;
                    TranslateMtxStack(subPicture->mX << 0xc, subPicture->mY + 0xc0 << 0xc, 0);
                    ApplyPictureTransform(picture);
                    break;
            }
            animPicture = picture;
            cellAnim = animPicture->mCellAnim;
            if (cellAnim != NULL) {
                if ((animPicture->mFlags & PICTURE_HIDDEN) == 0) {
                    DrawCellAnimWithDepth(cellAnim);
                }
                pausePicture = picture;
                animFlags = pausePicture->mFlags;
                if ((animFlags & PICTURE_ANIM_PAUSED) != 0) {
                    if (kind == PICTURE_KIND_SUB && GetCooking()->mStepStatus != STEP_STATUS_IDLE) {
                        SetPictureObjMode(picture, 1);
                    }
                } else {
                    if (kind == PICTURE_KIND_SUB && (animFlags & PICTURE_SUB_OBJ_MODE) != 0) {
                        SetPictureObjMode(pausePicture, 1);
                    }
                    NNS_G2dTickCellAnimation(picture->mCellAnim, 0x1000);
                }
                ApplyPicturePriority(picture);
            } else {
                ApplyPicturePriority(animPicture);
                cellPicture = picture;
                if ((cellPicture->mFlags & PICTURE_HIDDEN) == 0) {
                    DrawCellWithDepth(NNS_G2dGetCellDataByIdx(cellPicture->mFiles->mCells, cellPicture->mImageIndex));
                }
            }
            PopMtxStack();
        }
    }
    if ((picture->mFlags & PICTURE_FREE) == 0) {
        return;
    }
    FreePictureAndClearPointer((&picture));
}

void ApplyPictureTransform(struct Picture *picture) {

    if ((picture->mFlags & PICTURE_ROTATED) != 0) {
        RotateMtxStack(FX_SinIdx(picture->mAngle), FX_CosIdx(picture->mAngle));
    }
    if ((picture->mFlags & PICTURE_SCALED) == 0) {
        return;
    }
    ScaleMtxStack(picture->mScaleX, picture->mScaleY, 0x1000);
}

BOOL IsPictureDrawable(struct Picture *picture) {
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

void DrawImagePicture(struct Picture *picture) {
    s32 drawMask;
    struct ImageQuad *quad;

    drawMask = (QUAD_DRAW_ALPHA | QUAD_DRAW_TEXTURE | QUAD_DRAW_COLOR | QUAD_DRAW_SOURCE_RECT);
    if ((picture->mFlags & PICTURE_ROTATED) != 0) {
        drawMask |= QUAD_DRAW_ROTATE_XY;
    }
    SetQuadDrawMask(drawMask);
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
    DrawImageQuad(quad);
    *(volatile s32 *) 0x4000448 = 1;
}

void InitImagePicture(struct Picture *picture) {
    picture->mQuad = AllocImageQuad();
    MemsetWrapper(picture->mQuad, 0, 0x3c);
    picture->mQuad->mColor = 0x7fff;
    picture->mQuad->mFlipX = 0;
    picture->mQuad->mFlipY = 0;
    picture->mQuad->mImage = &picture->mFiles->mCharsVram.mTexInfo;
    picture->mQuad->mImageAddress = picture->mFiles->mCharsVram.mAddresses[0];
    picture->mQuad->mPaletteAddress = picture->mFiles->mPaletteVram.mAddresses[0];
    picture->mQuad->mPaletteNumber = 0;
    picture->mQuad->mAlpha = 0x1f;
}

void SetImagePictureRect(struct Picture *picture, s32 left, s32 top, s32 width, u16 height) {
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

    if (gFreeImageQuadTop == &gFreeImageQuads[511]) {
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

NNSG2dCellAnimation *AllocCellAnim(void) {
    NNSG2dCellAnimation **top;
    NNSG2dCellAnimation *cellAnim;

    if (gFreeCellAnimTop == &gFreeCellAnims[255]) {
        OS_Terminate();
    }
    top = gFreeCellAnimTop;
    cellAnim = *top;
    gFreeCellAnimTop = top + 1;
    return cellAnim;
}

void FreeCellAnimAndClearPointer(NNSG2dCellAnimation **cellAnim) {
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
    struct Picture *picture;

    for (index = 0; index < 0x200; index++) {
        picture = &gPicturesStart[index];
        if (picture->mKind != 0 && (picture->mFlags & mask) != 0) {
            FreePictureAndClearPointer(&picture);
        }
    }
}

void FreePicturesWithoutFlags(s32 mask) {
    s32 index;
    struct Picture *picture;

    for (index = 0; index < 0x200; index++) {
        picture = &gPicturesStart[index];
        if (picture->mKind != 0 && (picture->mFlags & mask) == 0) {
            FreePictureAndClearPointer(&picture);
        }
    }
}

struct Picture *FreePictureAndClearPointer(struct Picture **pictureSlot) {
    struct Picture *picture;
    struct Picture *animOwner;
    struct Picture *quadOwner;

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
    MemsetWrapper(*pictureSlot, 0, 0x2c);
    *pictureSlot = NULL;
    return NULL;
}

void FreePicturesOfKind(s32 kind) {
    s32 index;
    struct Picture *picture;

    for (index = 0; index < 0x200; index++) {
        picture = &gPicturesStart[index];
        if (picture->mKind == kind) {
            FreePictureAndClearPointer(&picture);
        }
    }
}

void FreeAllPictures(void) {
    s32 index;
    struct Picture *picture;

    for (index = 0; index < 0x200; index++) {
        picture = &gPicturesStart[index];
        FreePictureAndClearPointer(&picture);
    }
    gObjPictureCount = 0;
}

void *CreatePicture(s32 kind, void *files, s32 cell, s32 anim, u16 flags) {
    struct Picture *picture;

    picture = (struct Picture *) gLastPicture + 1;
    while (picture != gLastPicture) {
        if (gPicturesStart != picture) {
            if (picture >= gPicturesEnd) {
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
    InitPicture(kind, picture, files, cell, anim, flags);
    return picture;
}

void PlacePicture(struct Picture *picture, s16 x, s16 y, s16 priority) {
    picture->mX = x;
    picture->mY = y;
    picture->mPriority = priority;
}

struct Picture *SetPictureColor(struct Picture *picture, s32 red, s32 green, s32 blue) {
    picture->mColor = red | (green << 5) | (blue << 0xa);
    return picture;
}

void ShiftPictures(s32 mask, s32 addX, s32 addY) {
    s32 index;
    struct Picture *picture;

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

void GetPictureRect(struct Picture *picture, struct Rect *rect) {
    s32 width;
    s32 height;
    s16 *bounds;

    if (picture->mKind == PICTURE_KIND_3D_IMAGE) {
        rect->mLeft = picture->mX;
        ClampS16(&rect->mLeft, 0, 0x100);
        rect->mTop = picture->mY;
        ClampS16(&rect->mTop, 0, 0xc0);
        rect->mRight = picture->mX + picture->mWidth;
        ClampS16(&rect->mRight, 0, 0x100);
        rect->mBottom = picture->mY + picture->mHeight;
        ClampS16(&rect->mBottom, 0, 0xc0);
        return;
    }
    width = picture->mWidth;
    height = picture->mHeight;
    if ((picture->mFlags & PICTURE_CELL_BOUNDS) != 0) {
        bounds = &NNS_G2dGetCellDataByIdx(picture->mFiles->mCells, picture->mImageIndex)->mMaxX;
        rect->mLeft = picture->mX + bounds[2];
        rect->mTop = picture->mY + bounds[3];
        rect->mRight = rect->mLeft + picture->mWidth;
        rect->mBottom = rect->mTop + picture->mHeight;
    } else {
        rect->mLeft = picture->mX - width / 2;
        rect->mTop = picture->mY - height / 2;
        rect->mRight = picture->mX + width / 2;
        rect->mBottom = picture->mY + height / 2;
    }
    ClampS16(&rect->mLeft, 0, 0x100);
    ClampS16(&rect->mTop, 0, 0xc0);
    ClampS16(&rect->mRight, 0, 0x100);
    ClampS16(&rect->mBottom, 0, 0xc0);
}
