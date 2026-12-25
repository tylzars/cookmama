#include "main/code_0201be28.h"
#include "main/code_020187d8.h"
#include "main/code_020194b8.h"
#include "main/code_0201a04c.h"
#include "main/code_0202ae20.h"
#include "main/code_0202bb04.h"

u8 data_020d35fc[104];
u8 data_020d3664[104];

void func_0201be28(struct Unk0201be28Y *a0) {
    func_020197fc();
    a0->mUnk_2c = CreatePicture(1, &data_020d34c4, -1, 0, 0);
    PlacePicture(a0->mUnk_2c, 0x80, 0x60, 0x1e);
    SetPictureAnimSpeed(a0->mUnk_2c, 0);
    a0->mUnk_30 = CreatePicture(1, &data_020d34c4, -1, 1, 0);
    PlacePicture(a0->mUnk_30, 0x80, 0x60, 0x1e);
    SetPictureAnimSpeed(a0->mUnk_30, 0);
    a0->mUnk_34 = CreatePicture(1, &data_020d34c4, 1, -1, 0);
    PlacePicture(a0->mUnk_34, 0x80, 0x60, 0x3c);
    a0->mUnk_38 = CreatePicture(1, &data_020d34c4, 0, -1, 1);
    PlacePicture(a0->mUnk_38, 0x80, 0x64, 0x3c);
    a0->mUnk_38->mScaleX = 0x1080;
    a0->mUnk_38->mScaleY = 0x1200;
    a0->mUnk_3c = CreatePicture(1, &data_020d34c4, 4, -1, 0);
    PlacePicture(a0->mUnk_3c, 0x80, 0x60, 0x1d);
    a0->mUnk_3c = CreatePicture(4, data_020d35fc, -1, 5, 0);
    PlacePicture(a0->mUnk_3c, 0x80, 0x60, 2);
    SetPictureAnimSpeed(a0->mUnk_3c, 0x3000);
    a0->mUnk_40 = CreatePicture(4, data_020d3664, -1, 3, 0x800);
    PlacePicture(a0->mUnk_40, 0x80, 0x60, 0);
    a0->mUnk_44 = CreatePicture(4, data_020d35fc, -1, 1, 0);
    PlacePicture(a0->mUnk_44, 0x80, 0x60, 2);
    SetPictureAnimSpeed(a0->mUnk_44, 0x3000);
    a0->mUnk_48 = CreatePicture(4, data_020d35fc, -1, 2, 0);
    PlacePicture(a0->mUnk_48, 0x80, 0x60, 1);
    SetPictureAnimSpeed(a0->mUnk_48, 0);
    a0->mUnk_48->mAlpha = 0;
}
