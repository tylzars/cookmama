#include "main/code_0201c078.h"
#include "main/code_02000b44.h"
#include "main/code_020187d8.h"
#include "main/code_020194b8.h"
#include "main/code_0201a04c.h"
#include "main/code_0201aac4.h"
#include "main/code_0201b118.h"
#include "main/code_0201b204.h"
#include "main/code_0201be28.h"
#include "main/code_0202bb04.h"
#include "main/code_0202c648.h"
#include "main/code_0202d308.h"
#include "main/code_0202ec14.h"
#include "main/code_0206e6a4.h"

void AdvanceStepSelect(void) {
    struct StepSelectWork *work;
    struct Unk020d3328 *cooking;
    s32 pick;
    struct Unk0201aac4 *recipeChange;
    s32 clearIndex;
    s32 added;
    s32 stepPos;
    s32 stepId;
    struct Unk020a7358 *recipe;
    struct Unk0210bc6c *picture;

    GetPressedTouch();
    work = GetCurrentTask();
    cooking = func_020197fc();
    switch (work->mState) {
        case 0:
            cooking->mUnk_1a = 0;
            CreateStepSelectPictures(work);
            func_0201b96c(0);
            data_020d34ac = 1;
            AddTask(func_0201a7bc, 0x10);
            AddTask(func_0201a50c, 0x10);
            work->mState++;
            break;
        case 1:
            if (IsFadingIn() != 0) {
                return;
            }
            if (GetPictureAnimFrame(work->mUnk_44) < 9) {
                return;
            }
            SetPictureAnimSpeed(work->mUnk_48, 0x3000);
            work->mUnk_48->mAlpha = 0x1f;
            func_0201b174();
            work->mState++;
            break;
        case 2:
            if (cooking->mUnk_24->mUnk_18[cooking->mUnk_20] < 0x129) {
                SetPictureAnimSpeed(work->mUnk_2c, 0x2000);
                SetPictureAnimSpeed(work->mUnk_30, 0x2000);
                PlaySoundEffect(5);
            }
            work->mState++;
            break;
        case 3:
            if (cooking->mUnk_16 == 1) {
                if (cooking->mUnk_24->mUnk_18[cooking->mUnk_20] <= 0x129) {
                    work->mState = 4;
                    return;
                }
                AddTask(func_0201aac4, 0x10);
                work->mState = 5;
                return;
            }
            work->mState = 4;
            break;
        case 4:
            if (GetPictureAnimFrame(work->mUnk_2c) < 3) {
                return;
            }
            func_0201b118();
            if (cooking->mUnk_16 == 2) {
                func_0201bdf0();
            }
            data_020d34b0 = 0;
            work->mState = 0xa;
            break;
        case 5:
            pick = data_020d34a8;
            if (pick == -1) {
                return;
            }
            recipeChange = cooking->mUnk_2c;
            if (pick != recipeChange->mUnk_00 - 1) {
                cooking->mUnk_00 = recipeChange->mUnk_08[pick].mUnk_00;
                cooking->mUnk_24 = func_02019758(cooking->mUnk_00);
                cooking->mUnk_20 = cooking->mUnk_2c->mUnk_08[data_020d34a8].mUnk_01;
                for (clearIndex = cooking->mUnk_38; clearIndex < 0x28; clearIndex++) {
                    cooking->mUnk_3c[clearIndex].mUnk_00 = 0;
                }
                added = 0;
                cooking->mUnk_3a = cooking->mUnk_38;
                for (stepPos = cooking->mUnk_20; (stepId = (recipe = cooking->mUnk_24)->mUnk_18[stepPos]) != 0;
                     stepPos++) {
                    if (stepId < 0x128) {
                        cooking->mUnk_3c[cooking->mUnk_38 + added].mUnk_00 = recipe->mUnk_18[stepPos];
                        added++;
                        cooking->mUnk_3a++;
                    }
                }
                func_02019bc8();
                data_020d34bc = 1;
                work->mState = 0x58;
                work->mStateFrames = 0;
                data_020d34ac = 2;
            } else {
                cooking->mUnk_20 = cooking->mUnk_20 + 1;
                work->mStateFrames = 0xa;
                work->mState = 0x42;
                data_020d34ac = 3;
            }
            data_020d34a8 = 0;
            break;
        case 0x42:
            work->mStateFrames--;
            if (work->mStateFrames >= 0) {
                return;
            }
            PlaySoundEffect(5);
            SetPictureAnimSpeed(work->mUnk_2c, 0x2000);
            SetPictureAnimSpeed(work->mUnk_30, 0x2000);
            work->mState = 4;
            break;
        case 0xa:
            if (work->mStateFrames == 0) {
                PlaySoundEffect(0x15);
            }
            work->mStateFrames++;
            if (data_020d34b0 != 1) {
                return;
            }
            RestartPictureAnim(3, work->mUnk_2c);
            RestartPictureAnim(3, work->mUnk_30);
            SetPictureAnimSpeed(work->mUnk_2c, 0x2000);
            SetPictureAnimSpeed(work->mUnk_30, 0x2000);
            PlaySoundEffect(0x16);
            data_020d34ac = 0;
            work->mStateFrames = 0;
            work->mState = 0x63;
            break;
        case 0x58:
            func_0201b96c(cooking->mUnk_38);
            data_020d34bc = 0;
            RestartPictureAnim(3, work->mUnk_3c);
            SetPictureAnimSpeed(work->mUnk_3c, 0x4000);
            DeleteTextsOfKind(4);
            work->mState--;
            break;
        case 0x57:
            if (IsPictureAnimFinished(work->mUnk_3c) != 1) {
                return;
            }
            picture = work->mUnk_3c;
            SetPictureAnim(picture, picture->mImageIndex);
            SetPictureAnimSpeed(work->mUnk_3c, 0x4000);
            work->mState--;
            break;
        case 0x56:
            if (IsPictureAnimFinished(work->mUnk_3c) != 1) {
                return;
            }
            func_0201b174();
            PlaySoundEffect(5);
            SetPictureAnimSpeed(work->mUnk_2c, 0x2000);
            SetPictureAnimSpeed(work->mUnk_30, 0x2000);
            work->mState = 3;
            break;
        case 0x63:
            if (GetPictureAnimFrame(work->mUnk_2c) == 6 && work->mStateFrames == 0) {
                PlaySoundEffect(6);
                work->mStateFrames = 1;
            }
            if (IsPictureAnimFinished(work->mUnk_2c) == 1) {
                data_020d34b0 = 2;
                if (work->mNextSceneFunc != NULL) {
                    work->mStateFrames++;
                    if (work->mStateFrames > 0x18) {
                        data_020d34b8 = work->mNextSceneFunc;
                        work->mNextSceneFunc = NULL;
                    }
                }
            }
            if (GetPictureAnimFrame(work->mUnk_2c) != 5) {
                return;
            }
            DeleteTextsOfKind(3);
            break;
    }
}
