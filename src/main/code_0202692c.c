#include "main/code_0202692c.h"
#include "main/code_0201a04c.h"
#include "main/code_02025e9c.h"
#include "main/code_0202ae20.h"
#include "main/code_0202bb04.h"
#include "main/code_0202ec14.h"

s32 gOpeningScrollY;
s32 gCompletionFlags;

struct PictureFiles gCompletionFiles;

void AdvanceCompletionPictures(void) {
    struct CompletionPicturesWork *work;
    s32 state;
    s32 flags;
    s32 i;
    struct Picture *picture;
    s32 scroll;
    s32 j;
    struct Picture *otherPicture;
    s32 otherScroll;
    s32 openingState;
    struct Picture **slot;
    s32 count;

    work = GetCurrentTask();
    state = work->mState;
    switch (state) {
        case 0:
            flags = gCompletionFlags;
            if (flags == 1 || flags == 3) {
                work->mPictures[0] = CreatePicture(PICTURE_KIND_MAIN, &gCompletionFiles, -1, 0, PICTURE_KEEP_LOOK);
                PlacePicture(work->mPictures[0], 0x80, 0x60, 2);
                work->mUnk_30 = CreatePicture(PICTURE_KIND_MAIN, &gCompletionFiles, -1, 1, 0);
                PlacePicture(work->mUnk_30, 0x80, 0x60, 1);
                work->mUnk_34 = CreatePicture(PICTURE_KIND_MAIN, &gCompletionFiles, -1, 2, 0);
                PlacePicture(work->mUnk_34, 0x80, 0x60, 1);
                work->mUnk_38 = CreatePicture(PICTURE_KIND_MAIN, &gCompletionFiles, 2, -1, PICTURE_SUB_OBJ_MODE);
                PlacePicture(work->mUnk_38, 0x80, 0x60, 3);
                SetPictureAlpha(work->mUnk_38, 5);
                SetPictureObjMode(work->mUnk_38, 1);
            }
            if ((u32) (gCompletionFlags - 2) <= 1) {
                work->mUnk_3c = CreatePicture(PICTURE_KIND_MAIN, &gCompletionFiles, -1, 3, PICTURE_KEEP_LOOK);
                PlacePicture(work->mUnk_3c, 0x80, 0x60, 2);
                work->mUnk_40 = CreatePicture(PICTURE_KIND_MAIN, &gCompletionFiles, -1, 4, 0);
                PlacePicture(work->mUnk_40, 0x80, 0x60, 1);
                work->mUnk_44 = CreatePicture(PICTURE_KIND_MAIN, &gCompletionFiles, -1, 5, 0);
                PlacePicture(work->mUnk_44, 0x80, 0x60, 1);
                work->mUnk_48 = CreatePicture(PICTURE_KIND_MAIN, &gCompletionFiles, -1, 6, 0);
                PlacePicture(work->mUnk_48, 0x80, 0x60, 1);
                work->mUnk_4c = CreatePicture(PICTURE_KIND_MAIN, &gCompletionFiles, 3, -1, PICTURE_SUB_OBJ_MODE);
                PlacePicture(work->mUnk_4c, 0x80, 0x60, 3);
                SetPictureAlpha(work->mUnk_4c, 5);
                SetPictureObjMode(work->mUnk_4c, 1);
            }
            work->mState = work->mState + 1;
            break;
        case 1:
            work->mState = state + 1;
            break;
        case 2:
            work->mState = state + 1;
            break;
        case 3:
            work->mState = state + 1;
            break;
        case 4:
            for (i = 0; i < 9; i++) {
                picture = work->mPictures[i];
                if (picture) {
                    scroll = gOpeningScrollY;
                    PlacePicture(picture, 0x80, (s16) (0x61 - scroll / 2), picture->mPriority);
                }
            }
            if (gOpeningState != 5) {
                return;
            }
            for (j = 0; j < 9; j++) {
                otherPicture = work->mPictures[j];
                if (otherPicture) {
                    otherScroll = gOpeningScrollY;
                    PlacePicture(otherPicture, 0x80, (s16) (0x60 - otherScroll / 2), otherPicture->mPriority);
                }
            }
            work->mState = work->mState + 1;
            break;
        case 5:
            work->mState = state + 1;
            break;
        case 6:
            work->mState = state + 1;
            break;
        case 7:
            openingState = gOpeningState;
            if (openingState != 9 && openingState != 1) {
                return;
            }
            slot = work->mPictures;
            count = 0;
            do {
                FreePictureAndClearPointer(slot);
                count++;
                slot++;
            } while (count < 0x14);
            work->mState = 0x63;
            break;
        case 0x63:
            work->mRemoveRequested = TRUE;
            break;
    }
}
