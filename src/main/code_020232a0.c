#include "main/code_020232a0.h"
#include "main/code_020187d8.h"
#include "main/code_020194b8.h"
#include "main/code_0201a04c.h"
#include "main/code_0201f1a4.h"
#include "main/code_020222d8.h"
#include "main/code_02022cdc.h"
#include "main/code_0202a2a0.h"
#include "main/code_0202ae20.h"
#include "main/code_0202bb04.h"
#include "main/code_0202ec14.h"
#include "main/code_02053080.h"

void (*data_020d4578)();
s32 data_020d457c;
s32 data_020d4580;

void func_020232a0(void) {
    struct Unk020d3328 *v1;
    struct Unk020232a0X *v2;
    s32 v4;
    struct Unk0210bc6c *v5;
    s32 v6;
    s32 v7;
    s32 v8;
    s32 v9;
    s32 v10;
    s32 v11;
    s32 v12;
    struct Unk0210bc6c *v13;
    struct Unk0210bc6c *v14;
    struct Unk0210bc6c *v15;
    struct Unk0210bc6c *v16;
    struct Unk0210bc6c *v17;
    s32 v18;
    s32 v19;
    s32 v20;
    struct Unk0210bc6c *v21;
    struct Unk0210bc6c *v22;
    struct Unk0210bc6c *v23;
    struct Unk0210bc6c *v24;
    struct Unk0210bc6c *v25;
    s32 v26;
    struct Unk0210bc6c *v27;
    struct Unk0210bc6c *v28;
    s32 v29;

    v1 = func_020197fc();
    v2 = GetCurrentTask();
    switch (v2->mUnk_20) {
        case 0:
            v4 = v2->mUnk_24;
            switch (v4) {
                case 2:
                    v2->mUnk_44 = CreatePicture(1, data_020d471c, -1, 9, 1);
                    PlacePicture(v2->mUnk_44, 0xd0, 0xb4, 0x1f);
                    v2->mUnk_28 = 0xa;
                    break;
                case 1:
                    v2->mUnk_44 = CreatePicture(1, data_020d471c, -1, 8, 1);
                    PlacePicture(v2->mUnk_44, 0x80, 0xb4, 0x1f);
                    v2->mUnk_28 = 0;
                    break;
                case 3:
                    v2->mUnk_44 = CreatePicture(1, data_020d471c, -1, 4, 1);
                    PlacePicture(v2->mUnk_44, 0x30, 0xb4, 0x1f);
                    v2->mUnk_28 = 5;
                    break;
                case 0:
                    v2->mUnk_44 = CreatePicture(1, data_020d471c, -1, 7, 1);
                    PlacePicture(v2->mUnk_44, 0x30, 0xb4, 0x1f);
                    v2->mUnk_28 = 5;
                    break;
            }
            RandomizePictureAnimTime(v2->mUnk_44);
            v2->mUnk_44->mScaleY = 0;
            v5 = v2->mUnk_44;
            v5->mScaleX = v5->mScaleY;
            v2->mUnk_20 = -1;
            break;
        case -1:
            v6 = 0;
            v7 = data_020d4590;
            switch (v7) {
                case 0:
                    if (data_020d4598 == 0) {
                        if (v2->mUnk_24 == 3) {
                            v6 = 1;
                        }
                    } else {
                        v8 = v2->mUnk_24;
                        if (v8 == 0 || v8 == 2) {
                            v6 = 1;
                        }
                    }
                    break;
                case 2:
                    v9 = v2->mUnk_24;
                    if (v9 == 0 || v9 == 2) {
                        v6 = 1;
                    } else if (v9 == 1 && v1->mUnk_16 != 3) {
                        v6 = 1;
                    }
                    break;
            }
            if (v6 == 0) {
                return;
            }
            if (v2->mUnk_24 == 0) {
                PlaySoundEffect(0x15);
            }
            v2->mUnk_1c = 0;
            v2->mUnk_20 = 1;
            break;
        case 1:
            v2->mUnk_1c = v2->mUnk_1c + 1;
            v10 = v2->mUnk_28;
            v11 = v2->mUnk_1c;
            if (v11 < v10) {
                return;
            }
            v12 = v11 - v10;
            if (v12 <= 9) {
                v13 = v2->mUnk_44;
                v13->mScaleX = v13->mScaleX + 0x200;
                v14 = v2->mUnk_44;
                v14->mScaleY = v14->mScaleX;
                return;
            }
            if (v12 <= 0xb) {
                v15 = v2->mUnk_44;
                v15->mScaleX = v15->mScaleX - 0x100;
                v16 = v2->mUnk_44;
                v16->mScaleY = v16->mScaleX;
                return;
            }
            v2->mUnk_44->mScaleY = 0x1000;
            v17 = v2->mUnk_44;
            v17->mScaleX = v17->mScaleY;
            v2->mUnk_1c = 0;
            v2->mUnk_20 = 3;
            break;
        case 2:
            v2->mUnk_1c = v2->mUnk_1c + 1;
            v18 = v2->mUnk_28;
            v19 = v2->mUnk_1c;
            if (v19 < v18) {
                return;
            }
            v20 = v19 - v18;
            if (v20 <= 2) {
                v21 = v2->mUnk_44;
                v21->mScaleX = v21->mScaleX + 0x100;
                v22 = v2->mUnk_44;
                v22->mScaleY = v22->mScaleX;
                return;
            }
            if (v20 <= 9) {
                if (v20 == 4 && v2->mUnk_24 == 0 && data_020d4590 == 0) {
                    PlaySoundEffect(0x16);
                }
                v23 = v2->mUnk_44;
                v23->mScaleX = v23->mScaleX - 0x200;
                v24 = v2->mUnk_44;
                v24->mScaleY = v24->mScaleX;
                return;
            }
            v2->mUnk_44->mScaleY = 0;
            v25 = v2->mUnk_44;
            v25->mScaleX = v25->mScaleY;
            v2->mUnk_1c = 0;
            v26 = v2->mUnk_24;
            if (v26 == 0) {
                SetPictureAnim(v2->mUnk_44, 7);
            } else if (v26 == 2) {
                v28 = v2->mUnk_44;
                if (v28->mCellAnim == 0) {
                    SetPictureAnim(v28, 9);
                }
            } else if (v26 == 3) {
                v27 = v2->mUnk_44;
                if (v27->mCellAnim == 0) {
                    SetPictureAnim(v27, 4);
                }
            }
            v2->mUnk_20 = -1;
            if (v2->mUnk_40 != 0) {
                v2->mUnk_20 = 0x63;
            }
            break;
        case 3:
            v29 = v2->mUnk_24;
            switch (v29) {
                case 0:
                case 1:
                case 2:
                    if (data_020d4598 == 0) {
                        if (data_020d4590 != 2) {
                            v2->mUnk_20 = 2;
                            return;
                        }
                    } else if (data_020d4594 != 0) {
                        v2->mUnk_20 = 2;
                        return;
                    }
                    v2->mUnk_44->mHeight = 0x10;
                    if (IsPicturePressed(v2->mUnk_44, data_020d4588 | data_020d4580) == 0) {
                        return;
                    }
                    FreePictureAnim(v2->mUnk_44);
                    SetPictureCell(v2->mUnk_44, v2->mUnk_24 + 9);
                    if (v2->mUnk_24 == 0) {
                        data_020d4590 = 0;
                        PlaySoundEffect(3);
                        if (data_020d4598 == 0) {
                            return;
                        }
                        data_020d45a4 = 0;
                        data_020d4594 = 1;
                        data_020d4598 = 0;
                        return;
                    }
                    if (v1->mUnk_16 != 3) {
                        func_020537c4(v1, 0, 0x180);
                        v1->mUnk_16 = 1;
                        v1->mUnk_00 = data_020d45a4;
                        v1->mUnk_16 = 1;
                        if (v2->mUnk_24 == 1) {
                            v1->mUnk_16 = 2;
                        }
                        v2->mUnk_40 = func_02019c34;
                        data_020d4594 = 1;
                        v2->mUnk_20 = 2;
                    } else if (data_020d457c != 0) {
                        if (data_020d4598 != 0) {
                            func_020537c4(v1, 0, 0x180);
                            v1->mUnk_16 = 3;
                            v1->mUnk_00 = data_020d45a4;
                            v1->mUnk_04 = data_020d457c;
                            v2->mUnk_40 = func_02019c34;
                            data_020d4594 = 1;
                            v2->mUnk_20 = 2;
                        } else {
                            data_020d4598 = 1;
                            data_020d4594 = 1;
                            v2->mUnk_20 = 2;
                        }
                    } else {
                        data_020d457c = data_020d45a4;
                        data_020d4594 = 1;
                    }
                    PlaySoundEffect(2);
                    break;
                case 3:
                    if (data_020d4590 != 0) {
                        v2->mUnk_20 = 2;
                        return;
                    }
                    v2->mUnk_44->mHeight = 0x10;
                    if (IsPicturePressed(v2->mUnk_44, data_020d4580) == 0) {
                        return;
                    }
                    FreePictureAnim(v2->mUnk_44);
                    SetPictureCell(v2->mUnk_44, 6);
                    if (func_020197fc()->mUnk_16 == 3 && data_020d457c != 0) {
                        if (data_020d457c == 0) {
                            return;
                        }
                        data_020d457c = 0;
                        data_020d45a4 = 0;
                        data_020d4594 = 1;
                        PlaySoundEffect(3);
                        v2->mUnk_20 = 2;
                        return;
                    }
                    data_020d457c = 0;
                    data_020d45a4 = 0;
                    data_020d4594 = 0;
                    data_020d459c = 0;
                    data_020d45a0 = 0;
                    data_020d458c = 0;
                    data_020d4590 = 0;
                    v2->mUnk_40 = func_0201f3dc;
                    PlaySoundEffect(3);
                    data_020d4594 = 1;
                    v2->mUnk_20 = 2;
                    return;
            }
            break;
        case 0x63:
            if (v2->mUnk_40 == 0) {
                return;
            }
            data_020d4590 = 6;
            v2->mUnk_1c = v2->mUnk_1c + 1;
            if (v2->mUnk_1c > 0xa) {
                data_020d4578 = v2->mUnk_40;
                v2->mUnk_40 = 0;
            }
            break;
    }
}
