#include "main/code_02026d38.h"
#include "code_020015b0.h"
#include "main/code_020194b8.h"
#include "main/code_0201a04c.h"
#include "main/code_02025e9c.h"
#include "main/code_0202692c.h"
#include "main/code_0202a2a0.h"
#include "main/code_0202ae20.h"
#include "main/code_0202bb04.h"
#include "main/code_0202dfd8.h"
#include "main/code_0202ec14.h"
#include "registers.h"

struct PictureFiles gOpeningAnimFiles[2];
struct PictureFiles gOpeningTopU01Files[2];

void AdvanceOpeningPictures(void) {
    s32 i;
    s32 pictureIndex;
    s32 weight;
    s32 frames;
    s32 newWeight;
    struct Picture *topPicture;
    s32 openingState;
    struct OpeningPicturesWork *work;

    work = GetCurrentTask();
    switch (work->mState) {
        case 0:
            work->mPictures[0] = CreatePicture(PICTURE_KIND_3D_CELL, &gOpeningFiles, -1, 1, 0);
            PlacePicture(work->mPictures[0], 0x80, 0x60, 0x3a);
            SetPictureAnimSpeed(work->mPictures[0], 0);
            work->mPictures[1] = CreatePicture(PICTURE_KIND_3D_CELL, &gOpeningFiles, -1, 2, 0);
            PlacePicture(work->mPictures[1], 0x80, 0x60, 0x3c);
            SetPictureAnimSpeed(work->mPictures[1], 0);
            work->mPictures[2] = CreatePicture(PICTURE_KIND_3D_CELL, &gOpeningFiles, -1, 3, 0);
            PlacePicture(work->mPictures[2], 0x80, 0x60, 0x3c);
            SetPictureAnimSpeed(work->mPictures[2], 0);
            SetPictureAlpha(work->mPictures[2], 0);
            work->mPictures[3] = CreatePicture(PICTURE_KIND_3D_CELL, &gOpeningFiles, -1, 4, 0);
            PlacePicture(work->mPictures[3], 0x80, 0x60, 0x3c);
            SetPictureAnimSpeed(work->mPictures[3], 0);
            SetPictureAlpha(work->mPictures[3], 0);
            work->mPictures[4] = CreatePicture(PICTURE_KIND_3D_CELL, &gOpeningFiles, -1, 5, 0);
            PlacePicture(work->mPictures[4], 0x80, (s16) (0x60 - gOpeningScrollY), 0x3c);
            SetPictureAnimSpeed(work->mPictures[4], 0);
            work->mPictures[5] = CreatePicture(PICTURE_KIND_3D_CELL, &gOpeningFiles, -1, 6, 0);
            PlacePicture(work->mPictures[5], 0x80, 0x60, 0x3c);
            SetPictureAnimSpeed(work->mPictures[5], 0);
            work->mPictures[6] = CreatePicture(PICTURE_KIND_3D_CELL, &gOpeningFiles, -1, 7, 0);
            PlacePicture(work->mPictures[6], 0x80, 0x60, 0x3c);
            SetPictureAnimSpeed(work->mPictures[6], 0);
            for (i = 0; i < 4; i++) {
                pictureIndex = i + 7;
                work->mPictures[pictureIndex] = CreatePicture(PICTURE_KIND_3D_CELL, gOpeningAnimFiles, -1, i, 0);
                if (i < 2) {
                    PlacePicture(work->mPictures[pictureIndex], (s16) (i * 0x18 + 0x1a), 0x64, 0xa);
                } else {
                    PlacePicture(work->mPictures[pictureIndex], (s16) ((i - 2) * 0x18 + 0xce), 0x64, 0xa);
                }
                RandomizePictureAnimTime(work->mPictures[pictureIndex]);
            }
            work->mPictures[15] = CreatePicture(PICTURE_KIND_SUB, gOpeningTopU01Files, -1, 0, PICTURE_SUB_OBJ_MODE);
            PlacePicture(work->mPictures[15], 0x80, 0x6c, 3);
            SetPictureAnimSpeed(work->mPictures[15], 0);
            SetPictureAlpha(work->mPictures[15], 0);
            work->mPictures[16] = CreatePicture(PICTURE_KIND_SUB, gOpeningTopU01Files, -1, 1, PICTURE_SUB_OBJ_MODE);
            PlacePicture(work->mPictures[16], 0x80, 0x60, 2);
            SetPictureAnimSpeed(work->mPictures[16], 0);
            SetPictureAlpha(work->mPictures[16], 0xa);
            work->mState = work->mState + 1;
            break;
        case 1:
            if (gOpeningState != 2) {
                return;
            }
            SetPictureAnimSpeed(work->mPictures[0], 0x1000);
            SetPictureAnimSpeed(work->mPictures[1], 0x1000);
            work->mState = work->mState + 1;
            break;
        case 2:
            if (IsPictureAnimFinished(work->mPictures[1]) != 1) {
                return;
            }
            PlaySoundEffect(0x38);
            SetPictureAlpha(work->mPictures[2], 0x1f);
            SetPictureAnimSpeed(work->mPictures[2], 0x1000);
            work->mState = work->mState + 1;
            break;
        case 3:
            if (IsPictureAnimFinished(work->mPictures[2]) != 1) {
                return;
            }
            SetPictureAlpha(work->mPictures[2], 0);
            gOpeningState = 3;
            SetPictureAlpha(work->mPictures[3], 0x1f);
            SetPictureAnimSpeed(work->mPictures[3], 0x1000);
            work->mState = work->mState + 1;
            break;
        case 4:
            PlacePicture(work->mPictures[1], 0x80, (s16) (0x85 - gOpeningScrollY), 0x3c);
            PlacePicture(work->mPictures[3], 0x80, (s16) (0x85 - gOpeningScrollY), 0x3c);
            PlacePicture(work->mPictures[4], 0x80, (s16) (0x61 - gOpeningScrollY), 0x3c);
            for (i = 0; i < 4; i++) {
                work->mPictures[i + 7]->mY = 0x89 - gOpeningScrollY;
            }
            if (gOpeningState != 5) {
                return;
            }
            PlacePicture(work->mPictures[1], 0x80, (s16) (0x84 - gOpeningScrollY), 0x3c);
            PlacePicture(work->mPictures[3], 0x80, (s16) (0x84 - gOpeningScrollY), 0x3c);
            PlacePicture(work->mPictures[4], 0x80, (s16) (0x60 - gOpeningScrollY), 0x3c);
            for (i = 0; i < 4; i++) {
                work->mPictures[i + 7]->mY = 0x88 - gOpeningScrollY;
            }
            gOpeningState = 6;
            SetPictureAnimSpeed(work->mPictures[4], 0x1000);
            SetPictureAnimSpeed(work->mPictures[5], 0x1000);
            SetPictureAnimSpeed(work->mPictures[6], 0x1000);
            PlaySoundEffect(0x2e);
            SetPictureAnimSpeed(work->mPictures[16], 0x1000);
            work->mState = work->mState + 1;
            break;
        case 5:
            if (GetPictureAnimFrame(work->mPictures[16]) != 4) {
                return;
            }
            weight = work->mBlendWeight;
            G2x_SetBlendAlpha_(&reg_G2S_DB_BLDCNT, 0x10, 8, weight, 0xf - weight);
            SetPictureAnimSpeed(work->mPictures[15], 0x1000);
            SetPictureAlpha(work->mPictures[15], 0x1f);
            work->mState = work->mState + 1;
            break;
        case 6:
            work->mStateFrames = work->mStateFrames + 1;
            frames = work->mStateFrames;
            if (frames % 6 != 0) {
                return;
            }
            work->mBlendWeight = work->mBlendWeight + 1;
            work->mBlendWeight = work->mBlendWeight + 1;
            newWeight = work->mBlendWeight;
            if (newWeight < 0x10) {
                G2x_SetBlendAlpha_(&reg_G2S_DB_BLDCNT, 0x10, 0xc, newWeight, 0xf - newWeight);
                return;
            }
            work->mPictures[15]->mFlags = 0;
            FreePictureAnim(work->mPictures[15]);
            topPicture = work->mPictures[15];
            SetPictureAnim(topPicture, topPicture->mImageIndex);
            gOpeningState = 7;
            work->mState = work->mState + 1;
            break;
        case 7:
            for (i = 0; i < 4; i++) {
                if (IsPicturePressed(work->mPictures[i + 7], 0) != 0) {
                    PlaySoundEffect(0x73);
                }
            }
            openingState = gOpeningState;
            if (openingState != 9 && openingState != 1) {
                return;
            }
            StopSound(0x2e);
            for (i = 0; i < 0x14; i++) {
                FreePictureAndClearPointer(&work->mPictures[i]);
            }
            work->mState = 0x63;
            break;
        case 0x63:
            work->mRemoveRequested = TRUE;
            break;
    }
}
