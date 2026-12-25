#include "main/code_0204f2b8.h"
#include "main/code_02000b44.h"
#include "main/code_020194b8.h"
#include "main/code_0201a04c.h"
#include "main/code_0201d884.h"
#include "main/code_0202ae20.h"
#include "main/code_0202dfd8.h"
#include "main/code_0202ec14.h"
#include "main/code_02037b8c.h"
#include "main/code_0204d404.h"
#include "main/code_0204de70.h"
#include "main/code_0204ec4c.h"

struct PictureFiles data_021104b0;

void func_0204f468(void) {
    s32 v2;
    struct PictureFiles *v1;

    v1 = &data_021103e0;
    v2 = 0;
    do {
        ReleasePictureFiles(v1);
        v2++;
        v1++;
    } while (v2 < 5);
}

void func_0204f3d4(void) {
    struct Unk0204f3d4Z *v1;
    s32 v2;

    v1 = GetCurrentTask();
    v1->mUnk_32 = 2;
    v2 = v1->mUnk_30 == 0 ? 0x48 : 0x28;
    v1->mUnk_42 = v2;
    func_0204f2b8();
    func_0204ec4c();
    v1->mUnk_34 = 0x3e8;
    AddTask(InitClock, 0x15);
    SetClockState(0);
    SetClockFrameCount(v1->mUnk_34);
    v1->mUnk_28 = -1;
    v1->mUnk_2c = 0;
    v1->mUnk_2e = 0;
    v1->mUnk_36 = 0;
    v1->mUnk_3c = 0;
    v1->mUnk_3e = 0;
    v1->mUnk_40 = 0;
    v1->mUnk_48 = 0;
    v1->mUnk_44 = 0;
    v1->mUnk_00 = func_0204f3a4;
}

void func_0204f3a4(void) {
    void (**v1)();

    v1 = GetCurrentTask();
    if (IsIntroPlaying() != 0) {
        return;
    }
    SetClockState(1);
    *v1 = func_0204de70;
}

void func_0204f2b8(void) {
    struct Unk0210bc6c *v1;
    struct Unk0210bc6c *v2;
    void *v3;
    struct Unk0210bc6c *v4;

    PrintStepTitle(&data_02110580);
    v1 = CreatePicture(4, &data_021104b0, 0, -1, 0);
    data_0211031c.mUnk_44 = v1;
    PlacePicture(v1, 0x80, 0x60, 2);
    v2 = CreatePicture(4, &data_021104b0, 1, -1, 0);
    data_0211031c.mUnk_70 = v2;
    PlacePicture(v2, 0x80, 0x78, 1);
    v3 = CreatePicture(4, &data_021104b0, -1, 0, 0);
    data_0211031c.mUnk_74 = v3;
    PlacePicture(v3, 0x10, 0xb4, 0);
    v4 = CreatePicture(4, &data_021104b0, 0x1c, -1, 0);
    data_0211031c.mUnk_90 = v4;
    PlacePicture(v4, 0x80, 0x60, 1);
}
