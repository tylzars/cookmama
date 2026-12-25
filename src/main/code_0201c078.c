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

void func_0201c078(void) {
    struct Unk0201be28Y *v1;
    struct Unk020d3328 *v3;
    s32 v4;
    struct Unk0201aac4 *v5;
    s32 v6;
    s32 v8;
    s32 v9;
    s32 v11;
    struct Unk020a7358 *v10;
    struct Unk0210bc6c *v13;

    func_0206e764();
    v1 = GetCurrentTask();
    v3 = func_020197fc();
    switch (v1->mUnk_20) {
        case 0:
            v3->mUnk_1a = 0;
            func_0201be28(v1);
            func_0201b96c(0);
            data_020d34ac = 1;
            AddTask(func_0201a7bc, 0x10);
            AddTask(func_0201a50c, 0x10);
            v1->mUnk_20++;
            break;
        case 1:
            if (IsFadingIn() != 0) {
                return;
            }
            if (GetPictureAnimFrame(v1->mUnk_44) < 9) {
                return;
            }
            SetPictureAnimSpeed(v1->mUnk_48, 0x3000);
            v1->mUnk_48->mAlpha = 0x1f;
            func_0201b174();
            v1->mUnk_20++;
            break;
        case 2:
            if (v3->mUnk_24->mUnk_18[v3->mUnk_20] < 0x129) {
                SetPictureAnimSpeed(v1->mUnk_2c, 0x2000);
                SetPictureAnimSpeed(v1->mUnk_30, 0x2000);
                PlaySoundEffect(5);
            }
            v1->mUnk_20++;
            break;
        case 3:
            if (v3->mUnk_16 == 1) {
                if (v3->mUnk_24->mUnk_18[v3->mUnk_20] <= 0x129) {
                    v1->mUnk_20 = 4;
                    return;
                }
                AddTask(func_0201aac4, 0x10);
                v1->mUnk_20 = 5;
                return;
            }
            v1->mUnk_20 = 4;
            break;
        case 4:
            if (GetPictureAnimFrame(v1->mUnk_2c) < 3) {
                return;
            }
            func_0201b118();
            if (v3->mUnk_16 == 2) {
                func_0201bdf0();
            }
            data_020d34b0 = 0;
            v1->mUnk_20 = 0xa;
            break;
        case 5:
            v4 = data_020d34a8;
            if (v4 == -1) {
                return;
            }
            v5 = v3->mUnk_2c;
            if (v4 != v5->mUnk_00 - 1) {
                v3->mUnk_00 = v5->mUnk_08[v4].mUnk_00;
                v3->mUnk_24 = func_02019758(v3->mUnk_00);
                v3->mUnk_20 = v3->mUnk_2c->mUnk_08[data_020d34a8].mUnk_01;
                for (v6 = v3->mUnk_38; v6 < 0x28; v6++) {
                    v3->mUnk_3c[v6].mUnk_00 = 0;
                }
                v8 = 0;
                v3->mUnk_3a = v3->mUnk_38;
                for (v9 = v3->mUnk_20; (v11 = (v10 = v3->mUnk_24)->mUnk_18[v9]) != 0; v9++) {
                    if (v11 < 0x128) {
                        v3->mUnk_3c[v3->mUnk_38 + v8].mUnk_00 = v10->mUnk_18[v9];
                        v8++;
                        v3->mUnk_3a++;
                    }
                }
                func_02019bc8();
                data_020d34bc = 1;
                v1->mUnk_20 = 0x58;
                v1->mUnk_1c = 0;
                data_020d34ac = 2;
            } else {
                v3->mUnk_20 = v3->mUnk_20 + 1;
                v1->mUnk_1c = 0xa;
                v1->mUnk_20 = 0x42;
                data_020d34ac = 3;
            }
            data_020d34a8 = 0;
            break;
        case 0x42:
            v1->mUnk_1c--;
            if (v1->mUnk_1c >= 0) {
                return;
            }
            PlaySoundEffect(5);
            SetPictureAnimSpeed(v1->mUnk_2c, 0x2000);
            SetPictureAnimSpeed(v1->mUnk_30, 0x2000);
            v1->mUnk_20 = 4;
            break;
        case 0xa:
            if (v1->mUnk_1c == 0) {
                PlaySoundEffect(0x15);
            }
            v1->mUnk_1c++;
            if (data_020d34b0 != 1) {
                return;
            }
            RestartPictureAnim(3, v1->mUnk_2c);
            RestartPictureAnim(3, v1->mUnk_30);
            SetPictureAnimSpeed(v1->mUnk_2c, 0x2000);
            SetPictureAnimSpeed(v1->mUnk_30, 0x2000);
            PlaySoundEffect(0x16);
            data_020d34ac = 0;
            v1->mUnk_1c = 0;
            v1->mUnk_20 = 0x63;
            break;
        case 0x58:
            func_0201b96c(v3->mUnk_38);
            data_020d34bc = 0;
            RestartPictureAnim(3, v1->mUnk_3c);
            SetPictureAnimSpeed(v1->mUnk_3c, 0x4000);
            DeleteTextsOfKind(4);
            v1->mUnk_20--;
            break;
        case 0x57:
            if (IsPictureAnimFinished(v1->mUnk_3c) != 1) {
                return;
            }
            v13 = v1->mUnk_3c;
            SetPictureAnim(v13, v13->mImageIndex);
            SetPictureAnimSpeed(v1->mUnk_3c, 0x4000);
            v1->mUnk_20--;
            break;
        case 0x56:
            if (IsPictureAnimFinished(v1->mUnk_3c) != 1) {
                return;
            }
            func_0201b174();
            PlaySoundEffect(5);
            SetPictureAnimSpeed(v1->mUnk_2c, 0x2000);
            SetPictureAnimSpeed(v1->mUnk_30, 0x2000);
            v1->mUnk_20 = 3;
            break;
        case 0x63:
            if (GetPictureAnimFrame(v1->mUnk_2c) == 6 && v1->mUnk_1c == 0) {
                PlaySoundEffect(6);
                v1->mUnk_1c = 1;
            }
            if (IsPictureAnimFinished(v1->mUnk_2c) == 1) {
                data_020d34b0 = 2;
                if (v1->mUnk_24 != 0) {
                    v1->mUnk_1c++;
                    if (v1->mUnk_1c > 0x18) {
                        data_020d34b8 = v1->mUnk_24;
                        v1->mUnk_24 = 0;
                    }
                }
            }
            if (GetPictureAnimFrame(v1->mUnk_2c) != 5) {
                return;
            }
            DeleteTextsOfKind(3);
            break;
    }
}
