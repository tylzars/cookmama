#include "main/code_02025208.h"
#include "main/code_02000b44.h"
#include "main/code_020187d8.h"
#include "main/code_020194b8.h"
#include "main/code_0201a04c.h"
#include "main/code_0201c078.h"
#include "main/code_0201d884.h"
#include "main/code_020222d8.h"
#include "main/code_02022cdc.h"
#include "main/code_020232a0.h"
#include "main/code_02023ab0.h"
#include "main/code_02023e84.h"
#include "main/code_02024c68.h"
#include "main/code_02025e9c.h"
#include "main/code_0202a2a0.h"
#include "main/code_0202ae20.h"
#include "main/code_0202bb04.h"
#include "main/code_0202c648.h"
#include "main/code_0202d308.h"
#include "main/code_0202ec14.h"
#include "main/code_0206e6a4.h"

s32 data_020d458c;

u8 data_020d4b94[104];

void func_02025a3c(void) {
    struct Unk02025820Z *v1;
    struct Unk020d3328 *v2;
    s32 v3;

    func_0206e764();
    v1 = GetCurrentTask();
    v2 = func_020197fc();
    switch (v1->mUnk_20) {
        case 0:
            v2->mUnk_1a = 0;
            data_020d4590 = 1;
            func_02025820(v1);
            func_02024e64(data_020d458c);
            AddTask(func_02023e84, 0x10);
            AddTask(func_020232a0, 0x10)->mUnk_24 = 3;
            AddTask(func_020232a0, 0x10)->mUnk_24 = 2;
            AddTask(func_020232a0, 0x10)->mUnk_24 = 1;
            AddTask(func_020232a0, 0x10)->mUnk_24 = 0;
            v1->mUnk_20 = v1->mUnk_20 + 1;
            break;
        case 1:
            if (IsFadingIn() != 0) {
                return;
            }
            SetPictureAnimSpeed(v1->mUnk_44, 0x1000);
            SetPictureAnimSpeed(v1->mUnk_4c, 0x1000);
            if (func_02018f0c() != 0) {
                data_020d4580 = 1;
                v1->mUnk_20 = 0x58;
                return;
            }
            SetPictureAnimSpeed(v1->mUnk_28, 0x2000);
            SetPictureAnimSpeed(v1->mUnk_2c, 0x2000);
            PlaySoundEffect(5);
            v1->mUnk_20 = v1->mUnk_20 + 1;
            break;
        case 2:
            if (IsPictureAnimFinished(v1->mUnk_28) != 1) {
                return;
            }
            PlaySoundEffect(0x15);
            data_020d4590 = 0;
            func_0202577c();
            v1->mUnk_20 = 0xa;
            break;
        case 0xa:
            if (data_020d4594 != 1) {
                return;
            }
            data_020d4590 = 3;
            RestartPictureAnim(3, v1->mUnk_28);
            RestartPictureAnim(3, v1->mUnk_2c);
            SetPictureAnimSpeed(v1->mUnk_28, 0x2000);
            SetPictureAnimSpeed(v1->mUnk_2c, 0x2000);
            v1->mUnk_1c = 0;
            v1->mUnk_20 = 0x4d;
            PlaySoundEffect(0x16);
            break;
        case 0x4d:
            if (GetPictureAnimFrame(v1->mUnk_28) == 6 && v1->mUnk_1c == 0) {
                PlaySoundEffect(6);
                v1->mUnk_1c = 1;
            }
            if (data_020d4590 == 6) {
                return;
            }
            if (IsPictureAnimFinished(v1->mUnk_28) != 1) {
                return;
            }
            v1->mUnk_1c = v1->mUnk_1c + 1;
            if (v1->mUnk_1c > 8) {
                PlaySoundEffect(5);
                RestartPictureAnim(1, v1->mUnk_28);
                RestartPictureAnim(1, v1->mUnk_2c);
                v3 = data_020d4598;
                data_020d4594 = 0;
                data_020d4590 = 5;
                if (v3 == 0) {
                    if (v2->mUnk_16 == 3) {
                        if (data_020d457c != 0) {
                            func_0202304c(2);
                        } else {
                            func_0202304c(1);
                        }
                    }
                    func_02024e64(data_020d458c);
                } else {
                    AddTask(func_02025208, 0x10);
                    AddTask(func_02024f6c, 0x10);
                }
                func_020257d8((struct Unk020257d8Z *) v1);
                v1->mUnk_20 = 2;
            } else {
                data_020d4590 = 4;
            }
            if (v1->mUnk_1c != 3) {
                return;
            }
            if (data_020d4598 == 0) {
                func_02026068(1);
                return;
            }
            func_02026068(2);
            break;
        case 0x58:
            data_020d4590 = 0;
            AddTask(func_02022cdc, 0x10);
            v1->mUnk_20 = v1->mUnk_20 + 1;
            break;
        case 0x59:
            if (data_020d4590 != 3) {
                return;
            }
            func_02018efc(0);
            v1->mUnk_1c = 0;
            v1->mUnk_20 = 1;
            data_020d4580 = 0;
            break;
    }
}

void func_02025820(struct Unk02025820Z *a0) {
    a0->mUnk_24 = CreatePicture(1, data_020d471c, 4, -1, 0);
    PlacePicture(a0->mUnk_24, 0x80, 0x60, 0x1d);
    a0->mUnk_28 = CreatePicture(1, data_020d471c, -1, 0, 0);
    PlacePicture(a0->mUnk_28, 0x80, 0x60, 0x1e);
    SetPictureAnimSpeed(a0->mUnk_28, 0);
    a0->mUnk_2c = CreatePicture(1, data_020d471c, -1, 1, 0);
    PlacePicture(a0->mUnk_2c, 0x80, 0x60, 0x1e);
    SetPictureAnimSpeed(a0->mUnk_2c, 0);
    a0->mUnk_30 = CreatePicture(1, data_020d471c, 0xd, -1, 0);
    PlacePicture(a0->mUnk_30, 0x80, 0x60, 0x28);
    a0->mUnk_34 = CreatePicture(1, data_020d471c, 0xe, -1, 0);
    PlacePicture(a0->mUnk_34, 0x80, 0x60, 0x3c);
    if (func_020197fc()->mUnk_16 == 3) {
        a0->mUnk_44 = CreatePicture(4, data_020d4b2c, -1, 2, 0);
    } else {
        a0->mUnk_44 = CreatePicture(4, data_020d4b2c, -1, 1, 0);
    }
    PlacePicture(a0->mUnk_44, 0x80, 0x60, 2);
    a0->mUnk_48 = CreatePicture(4, data_020d4b94, -1, 3, 0x800);
    PlacePicture(a0->mUnk_48, 0x80, 0x60, 0);
    a0->mUnk_4c = CreatePicture(4, data_020d4b2c, -1, 0, 0);
    PlacePicture(a0->mUnk_4c, 0x80, 0x60, 3);
    SetPictureAnimSpeed(a0->mUnk_44, 0);
    SetPictureAnimSpeed(a0->mUnk_4c, 0);
}

void func_020257d8(struct Unk020257d8Z *a0) {
    s32 v1;
    s32 v2;

    func_020197fc();
    v1 = 3;
    v2 = data_020d4598 != 0 ? 0 : 0x1f;
    do {
        SetPictureAlpha(a0->mUnk_24[v1], v2);
        v1++;
    } while (v1 < 5);
}

void func_0202577c(void) {
    s32 v1;

    if (data_020d4598 != 0) {
        return;
    }
    if (data_020d459c == 1) {
        return;
    }
    for (v1 = 0; v1 < 2; v1++) {
        AddTask(func_0202544c, 0x20)->mUnk_24 = v1;
    }
}

void func_0202544c(void) {
    struct IntroWork *v1;
    s32 v2;
    struct Unk0210bc6c *v3;
    s32 v4;
    struct Unk0210bc6c *v5;
    struct Unk0210bc6c *v6;
    struct Unk0210bc6c *v7;
    struct Unk0210bc6c *v8;
    struct Unk0210bc6c *v9;
    s32 v10;
    struct Unk0210bc6c *v11;
    struct Unk0210bc6c *v12;
    struct Unk0210bc6c *v13;
    struct Unk0210bc6c *v14;
    struct Unk0210bc6c *v15;
    struct Unk0210bc6c *v16;
    s32 v17;
    s32 v18;

    v1 = GetCurrentTask();
    v2 = v1->mState;
    switch (v2) {
        case 0:
            v1->mPicture = CreatePicture(1, data_020d471c, -1, v1->mImageIndex + 0xa, 1);
            if (v1->mImageIndex == 0) {
                PlacePicture(v1->mPicture, 0xe, 0x7e, 9);
            } else {
                PlacePicture(v1->mPicture, 0xf2, 0x7e, 9);
            }
            v1->mPicture->mScaleY = 0;
            v3 = v1->mPicture;
            v3->mScaleX = v3->mScaleY;
            v1->mState = v1->mState + 1;
            break;
        case 1:
            v1->mStateFrames = v1->mStateFrames + 1;
            v4 = v1->mStateFrames;
            if (v4 <= 9) {
                v5 = v1->mPicture;
                v5->mScaleX = v5->mScaleX + 0x200;
                v6 = v1->mPicture;
                v6->mScaleY = v6->mScaleX;
                return;
            }
            if (v4 <= 0xb) {
                v7 = v1->mPicture;
                v7->mScaleX = v7->mScaleX - 0x100;
                v8 = v1->mPicture;
                v8->mScaleY = v8->mScaleX;
                return;
            }
            v1->mPicture->mScaleY = 0x1000;
            v9 = v1->mPicture;
            v9->mScaleX = v9->mScaleY;
            v1->mStateFrames = 0;
            v1->mState = 3;
            break;
        case 2:
            v1->mStateFrames = v1->mStateFrames + 1;
            v10 = v1->mStateFrames;
            if (v10 <= 2) {
                v11 = v1->mPicture;
                v11->mScaleX = v11->mScaleX + 0x100;
                v12 = v1->mPicture;
                v12->mScaleY = v12->mScaleX;
                return;
            }
            if (v10 <= 9) {
                v13 = v1->mPicture;
                v13->mScaleX = v13->mScaleX - 0x200;
                v14 = v1->mPicture;
                v14->mScaleY = v14->mScaleX;
                return;
            }
            v1->mPicture->mScaleY = 0;
            v15 = v1->mPicture;
            v15->mScaleX = v15->mScaleY;
            if (data_020d4594 == 0) {
                data_020d4594 = 1;
            }
            v1->mStateFrames = 0;
            v1->mState = 0x63;
            data_020d4588 = 0;
            break;
        case 3:
            v16 = v1->mPicture;
            if (IsPicturePressed(v16, (v16->mScaleX == 0) | data_020d4580) == 0 && data_020d4594 != 1 &&
                data_020d4598 == 0) {
                return;
            }
            if (IsPicturePressed(v1->mPicture, data_020d4580) != 0) {
                if (v1->mImageIndex == 0) {
                    v17 = data_020d458c - 1;
                    data_020d458c = v17;
                    if (v17 < 0) {
                        data_020d458c = data_020d459c - 1;
                    }
                } else {
                    v18 = data_020d458c + 1;
                    data_020d458c = v18;
                    if (v18 > data_020d459c - 1) {
                        data_020d458c = 0;
                    }
                }
                PlaySoundEffect(7);
                data_020d4588 = 1;
            }
            v1->mState = 2;
            break;
        case 0x63:
            FreePictureAndClearPointer((&v1->mPicture));
            v1->mRemoveRequested = 1;
            break;
    }
}

void func_02025208(void) {
    struct Unk02025208Y *v1;
    s32 v2;
    struct Unk0210bc6c *v3;
    s32 v4;
    struct Unk0210bc6c *v5;
    struct Unk0210bc6c *v6;
    struct Unk0210bc6c *v7;
    struct Unk0210bc6c *v8;
    struct Unk0210bc6c *v9;
    s32 v10;
    struct Unk0210bc6c *v11;
    struct Unk0210bc6c *v12;
    struct Unk0210bc6c *v13;
    struct Unk0210bc6c *v14;
    struct Unk0210bc6c *v15;

    v1 = GetCurrentTask();
    v2 = v1->mUnk_20;
    switch (v2) {
        case 0:
            v1->mUnk_28 = CreatePicture(1, data_020d471c, 0x10, -1, 1);
            SetPictureAlpha(v1->mUnk_28, 0x1a);
            PlacePicture(v1->mUnk_28, 0x80, 0x28, 0xa);
            v1->mUnk_28->mScaleY = 0;
            v3 = v1->mUnk_28;
            v3->mScaleX = v3->mScaleY;
            v1->mUnk_20 = v1->mUnk_20 + 1;
            break;
        case 1:
            v1->mUnk_1c = v1->mUnk_1c + 1;
            v4 = v1->mUnk_1c;
            if (v4 <= 9) {
                v5 = v1->mUnk_28;
                v5->mScaleX = v5->mScaleX + 0x200;
                v6 = v1->mUnk_28;
                v6->mScaleY = v6->mScaleX;
                if (v1->mUnk_1c != 6) {
                    return;
                }
                func_02023e1c();
                return;
            }
            if (v4 <= 0xb) {
                v7 = v1->mUnk_28;
                v7->mScaleX = v7->mScaleX - 0x100;
                v8 = v1->mUnk_28;
                v8->mScaleY = v8->mScaleX;
                return;
            }
            v1->mUnk_28->mScaleY = 0x1000;
            v9 = v1->mUnk_28;
            v9->mScaleX = v9->mScaleY;
            v1->mUnk_1c = 0;
            v1->mUnk_20 = 3;
            break;
        case 2:
            v1->mUnk_1c = v1->mUnk_1c + 1;
            v10 = v1->mUnk_1c;
            if (v10 <= 2) {
                v11 = v1->mUnk_28;
                v11->mScaleX = v11->mScaleX + 0x100;
                v12 = v1->mUnk_28;
                v12->mScaleY = v12->mScaleX;
                return;
            }
            if (v10 <= 9) {
                v13 = v1->mUnk_28;
                v13->mScaleX = v13->mScaleX - 0x200;
                v14 = v1->mUnk_28;
                v14->mScaleY = v14->mScaleX;
                if (v1->mUnk_1c != 4) {
                    return;
                }
                DeleteTextsOfKind(3);
                return;
            }
            v1->mUnk_28->mScaleY = 0;
            v15 = v1->mUnk_28;
            v15->mScaleX = v15->mScaleY;
            v1->mUnk_1c = 0;
            v1->mUnk_20 = 0x63;
            break;
        case 3:
            if (data_020d4594 == 1) {
                v1->mUnk_20 = 2;
            }
            break;
        case 0x63:
            FreePictureAndClearPointer((&v1->mUnk_28));
            v1->mUnk_10 = 1;
            break;
    }
}
