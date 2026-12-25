#include "main/code_0204ec4c.h"
#include "main/code_020166d8.h"
#include "main/code_020187d8.h"
#include "main/code_020194b8.h"
#include "main/code_0201a04c.h"
#include "main/code_0202ae20.h"
#include "main/code_0202bb04.h"
#include "main/code_0202ec14.h"
#include "main/code_0204d404.h"
#include "main/code_0204de70.h"
#include "main/code_0206da6c.h"
#include "main/code_0206e6a4.h"

struct PictureFiles gWashRiceKsp01Files;

static inline u16 WashRiceCreateRandom(u16 bound) {
    struct RandomState *random;

    random = GetRandomState();
    random->mValue = random->mMultiplier * random->mValue + random->mIncrement;
    if (bound == 0) {
        return random->mValue >> 0x10;
    }
    return ((random->mValue >> 0x10) * bound) >> 0x10;
}

void WashRiceCreatePictures(void) {
    struct WashRicePlayWork *work;
    struct CookingState *cooking;
    s32 i;
    s16 offsetX;
    s16 offsetY;

    work = GetCurrentTask();
    cooking = GetCooking();
    for (i = 0; i < 3; i++) {
        gWashRicePictures.mLayerPictures[i] = CreatePicture(PICTURE_KIND_3D_CELL, &gWashRiceSp11Files, i, -1, 0xa);
        PlacePicture(gWashRicePictures.mLayerPictures[i], 0x80, 0x60, (s16) (i * 2 + 0x14));
        gWashRicePictures.mLayerPictures[i]->mAlpha = 0x1f;
        if (gWashRiceVariants[gWashRiceVariant].mHasSecondLayers == TRUE) {
            gWashRicePictures.mLayerPictures[i + 3] = CreatePicture(PICTURE_KIND_3D_CELL, &gWashRiceSp11Files, i + 3, -1, 0xa);
            PlacePicture(gWashRicePictures.mLayerPictures[i + 3], 0x80, 0x60, (s16) (i * 2 + 0x13));
            gWashRicePictures.mLayerPictures[i + 3]->mAlpha = 0x1f;
        }
    }
    if (work->mMode == 0) {
        for (i = 0; i <= 0xa; i++) {
            gWashRicePictures.mLayerPictures[i + 7] = CreatePicture(PICTURE_KIND_3D_CELL, &gWashRiceSp11Files, -1, 0, 0);
            gWashRicePictures.mLayerPictures[i + 7]->mPriority = 0x17;
            SetPictureAnim(gWashRicePictures.mLayerPictures[i + 7], WashRiceCreateRandom(2));
            if (i < work->mSpotCount) {
                do {
                    gWashRicePictures.mLayerPictures[i + 7]->mX = WashRiceCreateRandom(0x8c) + 0x3a;
                    gWashRicePictures.mLayerPictures[i + 7]->mY = WashRiceCreateRandom(0x8c) + 0x1a;
                    offsetX = gWashRicePictures.mLayerPictures[i + 7]->mX - 0x80;
                    offsetY = gWashRicePictures.mLayerPictures[i + 7]->mY - 0x60;
                } while (offsetX * offsetX + offsetY * offsetY > work->mRadiusMax * work->mRadiusMax);
            } else {
                gWashRicePictures.mLayerPictures[i + 7]->mX = -0x14;
            }
        }
    } else if (work->mMode == 1) {
        if (cooking->mUnk_14 == 0) {
            gWashRicePictures.mVariantPicture = CreatePicture(PICTURE_KIND_3D_CELL, &gWashRiceSp11Files, 4, -1, 0);
        } else if (cooking->mUnk_14 == 0xb) {
            gWashRicePictures.mVariantPicture = CreatePicture(PICTURE_KIND_3D_CELL, &gWashRiceKsp01Files, 2, -1, 0);
        } else {
            gWashRicePictures.mVariantPicture = CreatePicture(PICTURE_KIND_3D_CELL, &gWashRiceKsp01Files, 0, -1, 0);
        }
        PlacePicture(gWashRicePictures.mVariantPicture, 0x80, 0x60,
                     (s16) (gWashRicePictures.mLastLayerPicture->mPriority + 1));
    }
    for (i = 0; i < 0xa; i++) {
        gWashRiceSwirlPieces.mPieces[i].mPicture = CreatePicture(
            PICTURE_KIND_3D_CELL, &gWashRiceSp11Files, work->mMode != 0 ? (s16) 0xb : (s16) (WashRiceCreateRandom(2) + 0xb), -1, 0);
        gWashRiceSwirlPieces.mPieces[i].mRadius = WashRiceCreateRandom(work->mRadiusMax);
        gWashRiceSwirlPieces.mPieces[i].mAngle = WashRiceCreateRandom(0xffff);
        gWashRiceSwirlPieces.mPieces[i].mPicture->mX =
            work->mMode != 0
                ? (s16) -0x32
                : (s16) ((s16) gWashRiceSwirlPieces.mPieces[i].mRadius *
                             (s16) data_0207c53c->mUnk_00[(gWashRiceSwirlPieces.mPieces[i].mAngle >> 4) * 2 + 1] /
                             0x1000 +
                         0x80);
        gWashRiceSwirlPieces.mPieces[i].mPicture->mY =
            (s16) gWashRiceSwirlPieces.mPieces[i].mRadius *
                (s16) data_0207c53c->mUnk_00[(gWashRiceSwirlPieces.mPieces[i].mAngle >> 4) * 2] / 0x1000 +
            0x60;
        gWashRiceSwirlPieces.mPieces[i].mPicture->mPriority = i * 2 + 2;
    }
    if (gWashRiceVariant == 0xb) {
        for (i = 0; i < 6; i++) {
            gWashRicePictures.mLayerPictures[i + 0x1e] =
                CreatePicture(PICTURE_KIND_3D_CELL, &gWashRiceSp11Files, -1, WashRiceCreateRandom(3) + 3, 0);
            do {
                gWashRicePictures.mLayerPictures[i + 0x1e]->mX = WashRiceCreateRandom(0x8c) + 0x3a;
                gWashRicePictures.mLayerPictures[i + 0x1e]->mY = WashRiceCreateRandom(0x8c) + 0x1a;
                offsetX = gWashRicePictures.mLayerPictures[i + 0x1e]->mX - 0x80;
                offsetY = gWashRicePictures.mLayerPictures[i + 0x1e]->mY - 0x60;
            } while (offsetX * offsetX + offsetY * offsetY > 0x9c4);
            gWashRicePictures.mLayerPictures[i + 0x1e]->mPriority = 0xf;
        }
    }
    ShowYaji(0x80, 0x60, 5, -1);
}
