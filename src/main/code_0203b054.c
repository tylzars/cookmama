#include "main/code_0203b054.h"
#include "fixed_arctangent.h"
#include "main/code_0201a04c.h"
#include "main/code_02020c84.h"
#include "main/code_0202a2a0.h"
#include "main/code_0202ae20.h"
#include "main/code_0202bb04.h"
#include "main/code_0202ec14.h"
#include "main/code_02036f34.h"
#include "main/code_02037b8c.h"
#include "main/code_0203ac18.h"
#include "main/code_0203b950.h"
#include "main/code_0206da6c.h"
#include "main/code_0206e6a4.h"

struct Unk0210d0f4 data_0210d0f4[4];

static inline u16 func_0203b054_inline(u16 a0, s16 a1) {
    s32 v1;

    v1 = a0 - a1;
    return v1 >= 0 ? (u16) v1 : (u16) (0xffff - a0);
}

static inline u16 func_0203b054_inline2(s32 a0) {
    return a0 <= 0xffff ? (u16) a0 : (u16) (a0 - 0xffff);
}

static inline void func_0203b054_inline3(s16 a0) {
    data_0210d0f4[a0].mUnk_00->mUnk_06 =
        data_0210d0f4[a0].mUnk_06 * ((s16 *) data_0207c53c)[(data_0210d0f4[a0].mUnk_04 >> 4) * 2 + 1] / 0x1000 + 0x82;
    data_0210d0f4[a0].mUnk_00->mUnk_08 =
        data_0210d0f4[a0].mUnk_06 * data_0207c53c[data_0210d0f4[a0].mUnk_04 >> 4].mUnk_00[0] / 0x1000 + 0x50;
}

void func_0203b054(void) {
    struct Unk0203bc00Z *v1;
    struct Unk0211399c *v2;
    s32 v3;
    s32 v4;
    s32 v5;
    s32 v6;
    s32 v7;
    s16 v8;
    s16 v9;
    s16 v10;

    v1 = GetCurrentTask();
    v2 = func_0206e770();
    v4 = 0;
    v5 = 0;
    if (func_02038374() == 2 || (v1->mUnk_2e >= 0x1f && v1->mUnk_30 == 0) || v1->mUnk_30 >= 0x28) {
        if (v1->mUnk_30 >= 0x28) {
            v6 = 2;
        } else if (v1->mUnk_2e >= 0x1f && v1->mUnk_30 == 0) {
            v6 = 0;
        } else if (v1->mUnk_2e >= 0x14) {
            v6 = 1;
        } else {
            v6 = 2;
        }
        v1->mUnk_34 |= 2;
        func_0203773c(v6);
        func_02038384(0);
        v1->mUnk_00 = func_0203af04;
        return;
    }
    if (func_0202ac30(data_0210d114[0x2a], 0) != 0) {
        v7 = FX_Atan2Idx(v2->mUnk_00 - 0x82, v2->mUnk_02 - 0x50);
        for (v8 = 0; v8 < 0x20; v8++) {
            if (v8 * 0xffff / 0x20 <= v7 && v7 <= (v8 + 1) * 0xffff / 0x20) {
                v1->mUnk_24 = v8;
                v1->mUnk_26 = 0x10;
                break;
            }
        }
        v1->mUnk_36 = v2->mUnk_00;
        v1->mUnk_38 = v2->mUnk_02;
        v1->mUnk_34 |= 1;
        func_0206dc78(2);
    }
    if ((v1->mUnk_34 & 1) != 0) {
        if (v2->mUnk_04 != 1) {
            func_0206dc78(1);
            v1->mUnk_34 &= 0xfffe;
            v1->mUnk_28 = -1;
            return;
        }
        v7 = FX_Atan2Idx(v2->mUnk_00 - 0x82, v2->mUnk_02 - 0x50);
        for (v8 = 0; v8 < 0x20; v8++) {
            if (v8 * 0xffff / 0x20 <= v7 && v7 <= (v8 + 1) * 0xffff / 0x20) {
                v3 = v8;
                break;
            }
        }
        if (v1->mUnk_28 == -1) {
            if ((v3 < 8 && v1->mUnk_24 > 0x18) || v1->mUnk_24 < v3) {
                v1->mUnk_28 = 0;
            } else if ((v3 > 0x18 && v1->mUnk_24 < 8) || v1->mUnk_24 > v3) {
                v1->mUnk_28 = 1;
            }
        } else if (v1->mUnk_28 == 0) {
            if ((v3 < 8 && v1->mUnk_24 > 0x18) || v1->mUnk_24 < v3) {
                v5 = 1;
                if (v1->mUnk_3a == 0) {
                    v1->mUnk_3a = 1;
                }
                if (v3 < 8 && v1->mUnk_24 > 0x18) {
                    v1->mUnk_40 = 1;
                }
                if (v1->mUnk_40 == 1 && v1->mUnk_26 < v3) {
                    v4 = 1;
                    v1->mUnk_3a++;
                    v1->mUnk_40 = 0;
                }
            } else if ((v3 > 0x18 && v1->mUnk_24 < 8) || v1->mUnk_24 > v3) {
                v1->mUnk_28 = -1;
                v1->mUnk_40 = 0;
            }
        } else if ((v3 > 0x18 && v1->mUnk_24 < 8) || v1->mUnk_24 > v3) {
            v5 = 1;
            if (v1->mUnk_3a == 0) {
                v1->mUnk_3a = -1;
            }
            if (v3 > 0x18 && v1->mUnk_24 < 8) {
                v1->mUnk_40 = 1;
            }
            if (v1->mUnk_40 == 1 && v1->mUnk_26 > v3) {
                v4 = 1;
                v1->mUnk_3a--;
                v1->mUnk_40 = 0;
            }
        } else if ((v3 < 8 && v1->mUnk_24 > 0x18) || v1->mUnk_24 < v3) {
            v1->mUnk_28 = -1;
            v1->mUnk_40 = 0;
        }
        v1->mUnk_24 = v3;
        if (v4 == 1) {
            if (v1->mUnk_2e < 0x1f) {
                v1->mUnk_2e++;
            }
            v4 = v1->mUnk_2e * 0x1f / 0x1f;
            PlaySoundEffect(0x3c);
            data_0210d114[0]->mUnk_1a = v4;
            if (v1->mUnk_2e < 0x1f && v1->mUnk_2e % 0xf == 0 && data_0210d114[0]->mUnk_1a < 0x19) {
                for (v9 = 0; v9 < 4; v9++) {
                    func_0202c03c(data_0210d0f4[v9].mUnk_00, v1->mUnk_2e / 0xf);
                    if (data_0210d114[0]->mUnk_1a >= 0x19) {
                        data_0210d0f4[v9].mUnk_00->mUnk_06 = -0x32;
                    }
                }
                if (data_0210d114[0]->mUnk_1a >= 0x19) {
                    v1->mUnk_34 |= 0x10;
                }
            }
        }
    }
    if (v1->mUnk_3a > 0) {
        v1->mUnk_2a = 0;
    } else {
        v1->mUnk_2a = 1;
    }
    if (ABS(v1->mUnk_3a) > 0) {
        v10 = (ABS(v1->mUnk_3a) + 1) * 0x64;
        if (v1->mUnk_2a == 0) {
            data_0210d114[0]->mUnk_10 = func_0203b054_inline(data_0210d114[0]->mUnk_10, v10);
            data_0210d114[1]->mUnk_10 = func_0203b054_inline(data_0210d114[1]->mUnk_10, v10);
            if ((v1->mUnk_34 & 0x10) == 0) {
                v10 = (ABS(v1->mUnk_3a) + 1) * 0xc8;
                for (v9 = 0; v9 < 4; v9++) {
                    data_0210d0f4[v9].mUnk_04 = func_0203b054_inline(data_0210d0f4[v9].mUnk_04, v10);
                    func_0203b054_inline3(v9);
                }
            }
        } else {
            data_0210d114[0]->mUnk_10 = func_0203b054_inline2(data_0210d114[0]->mUnk_10 + v10);
            data_0210d114[1]->mUnk_10 = func_0203b054_inline2(data_0210d114[1]->mUnk_10 + v10);
            if ((v1->mUnk_34 & 0x10) == 0) {
                v10 = (ABS(v1->mUnk_3a) + 1) * 0xc8;
                for (v9 = 0; v9 < 4; v9++) {
                    data_0210d0f4[v9].mUnk_04 = func_0203b054_inline2(v10 + data_0210d0f4[v9].mUnk_04);
                    func_0203b054_inline3(v9);
                }
            }
        }
    }
    v1->mUnk_2c++;
    v6 = 0xa - (ABS(v1->mUnk_3a) - 0xf);
    if (v6 < 1) {
        v6 = 1;
    }
    if (ABS(v1->mUnk_3a) >= 0xf && v1->mUnk_2c % v6 == 0 && v1->mUnk_30 < 0x28) {
        func_0203af38(v1->mUnk_30 + 2);
        v1->mUnk_30++;
    }
    if (ABS(v1->mUnk_3a) < 0xf && v1->mUnk_2c % 0xa == 0 && v1->mUnk_30 > 0) {
        v1->mUnk_30--;
        data_0210d114[v1->mUnk_30 + 2]->mUnk_06 = -0x32;
    }
    if (v1->mUnk_2c % 0x19 == 0 && v5 == 0 && v1->mUnk_3a != 0) {
        v1->mUnk_3a += v1->mUnk_3a > 0 ? -1 : 1;
    }
}
