#include "main/code_0203cd94.h"
#include "main/code_02018efc.h"
#include "main/code_0201a04c.h"
#include "main/code_0202ae20.h"
#include "main/code_0202ec14.h"
#include "main/code_0203c170.h"
#include "main/code_0206ce88.h"
#include "main/code_0206da04.h"
#include "main/code_0206d580.h"

void PlaceOnStickJudge(void) {
    struct PlaceOnStickWork *work;
    s32 j;
    s32 i;
    s32 matched;

    work = GetCurrentTask();
    for (i = 0; i < work->mStickCount; i++) {
        matched = 1;
        for (j = 0; j < 4; j++) {
            gPlaceOnStickPictures.mPictures[i * 4 + j] =
                CreatePicture(PICTURE_KIND_3D_CELL, &gPlaceOnStickSp10Files, work->mWantedKinds[i][j] * 2, -1, 0);
            PlacePicture(gPlaceOnStickPictures.mPictures[i * 4 + j], gPlaceOnStickPictures.mPictures[i + 0x3c]->mX,
                         0x78 - j * 0x14, 1);
            gPlaceOnStickPictures.mPictures[i * 4 + j]->mAlpha = 0;
            if (work->mPlacedKinds[i][j] != work->mWantedKinds[i][j]) {
                matched = 0;
            }
        }
        if (matched == 1) {
            work->mCorrectCount++;
            gPlaceOnStickPictures.mPictures[i + 0x3f] = CreatePicture(PICTURE_KIND_3D_CELL, &gPlaceOnStickSp00Files, 2, -1, 0);
            IncrementPieceCounter();
        } else {
            gPlaceOnStickPictures.mPictures[i + 0x3f] = CreatePicture(PICTURE_KIND_3D_CELL, &gPlaceOnStickSp00Files, 3, -1, 0);
            work->mFlags |= PLACE_ON_STICK_FAILED;
        }
        PlacePicture(gPlaceOnStickPictures.mPictures[i + 0x3f], gPlaceOnStickPictures.mPictures[i + 0x3c]->mX, 0x19, 1);
    }
    work->mRoundCount++;
    work->mUpdateCallback = PlaceOnStickShowAnswer;
    work->mStateFrames = 0;
}
