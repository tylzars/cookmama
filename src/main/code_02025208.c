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

// non-matching: size, frame: 100 bytes smaller (0x3fc vs 0x460); 118 words differ (first +0x0)
void func_02025a3c(void) {
    struct Unk02025820Z *v1;
    s32 v2;
    struct Unk020d3328 *v3;
    s32 v4;

    func_0206e764();
    v1 = func_0202f368();
    v2 = v1->mUnk_20;
    v3 = func_020197fc();
    if (v2 <= 0x4d) {
        if (v2 < 0x4d) {
            if (v2 <= 2) {
                if (v2 < 0) {
                    return;
                }
                switch (v2) {
                    case 0:
                        v3->mUnk_1a = 0;
                        data_020d4590 = 1;
                        func_02025820(v1);
                        func_02024e64(data_020d458c);
                        func_0202f564((s32(*)()) func_02023e84, 0x10);
                        func_0202f564((s32(*)()) func_020232a0, 0x10)->mUnk_24 = 3;
                        func_0202f564((s32(*)()) func_020232a0, 0x10)->mUnk_24 = 2;
                        func_0202f564((s32(*)()) func_020232a0, 0x10)->mUnk_24 = 1;
                        func_0202f564((s32(*)()) func_020232a0, 0x10)->mUnk_24 = 0;
                        v1->mUnk_20 = v1->mUnk_20 + 1;
                        break;
                    case 1:
                        if (func_0202cab4() != 0) {
                            return;
                        }
                        func_0202bea8(v1->mUnk_44, 0x1000);
                        func_0202bea8(v1->mUnk_4c, 0x1000);
                        if (func_02018f0c() != 0) {
                            data_020d4580 = 1;
                            v1->mUnk_20 = 0x58;
                            return;
                        }
                        func_0202bea8(v1->mUnk_28, 0x2000);
                        func_0202bea8(v1->mUnk_2c, 0x2000);
                        func_0202ec14(5);
                        v1->mUnk_20 = v1->mUnk_20 + 1;
                        break;
                    case 2:
                        if (func_0202bdf4(v1->mUnk_28) != 1) {
                            return;
                        }
                        func_0202ec14(0x15);
                        data_020d4590 = 0;
                        func_0202577c();
                        v1->mUnk_20 = 0xa;
                        break;
                }
            } else {
                if (v2 != 0xa) {
                    return;
                }
                if (data_020d4594 != 1) {
                    return;
                }
                data_020d4590 = 3;
                func_0202be24(3, v1->mUnk_28);
                func_0202be24(3, v1->mUnk_2c);
                func_0202bea8(v1->mUnk_28, 0x2000);
                func_0202bea8(v1->mUnk_2c, 0x2000);
                v1->mUnk_1c = 0;
                v1->mUnk_20 = 0x4d;
                func_0202ec14(0x16);
            }
        } else {
            if (func_0202bdcc(v1->mUnk_28) == 6 && v1->mUnk_1c == 0) {
                func_0202ec14(6);
                v1->mUnk_1c = 1;
            }
            if (data_020d4590 == 6) {
                return;
            }
            if (func_0202bdf4(v1->mUnk_28) != 1) {
                return;
            }
            v1->mUnk_1c = v1->mUnk_1c + 1;
            if (v1->mUnk_1c > 8) {
                func_0202ec14(5);
                func_0202be24(1, v1->mUnk_28);
                func_0202be24(1, v1->mUnk_2c);
                v4 = data_020d4598;
                data_020d4594 = 0;
                data_020d4590 = 5;
                if (v4 == 0) {
                    if (v3->mUnk_16 == 3) {
                        if (data_020d457c != 0) {
                            func_0202304c(2);
                        } else {
                            func_0202304c(1);
                        }
                    }
                    func_02024e64(data_020d458c);
                } else {
                    func_0202f564((s32(*)()) func_02025208, 0x10);
                    func_0202f564((s32(*)()) func_02024f6c, 0x10);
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
        }
    } else {
        if (v2 <= 0x58) {
            if (v2 != 0x58) {
                return;
            }
            data_020d4590 = 0;
            func_0202f564((s32(*)()) func_02022cdc, 0x10);
            v1->mUnk_20 = v1->mUnk_20 + 1;
            return;
        }
        if (v2 != 0x59) {
            return;
        }
        if (data_020d4590 != 3) {
            return;
        }
        func_02018efc(0);
        v1->mUnk_1c = 0;
        v1->mUnk_20 = 1;
        data_020d4580 = 0;
    }
}

// non-matching: order: 3 words differ (first +0xf4)
void func_02025820(struct Unk02025820Z *a0) {
    a0->mUnk_24 = func_0202b024(1, &data_020d471c, 4, -1, 0);
    func_0202b014(a0->mUnk_24, 0x80, 0x60, 0x1d);
    a0->mUnk_28 = func_0202b024(1, &data_020d471c, -1, 0, 0);
    func_0202b014(a0->mUnk_28, 0x80, 0x60, 0x1e);
    func_0202bea8(a0->mUnk_28, 0);
    a0->mUnk_2c = func_0202b024(1, &data_020d471c, -1, 1, 0);
    func_0202b014(a0->mUnk_2c, 0x80, 0x60, 0x1e);
    func_0202bea8(a0->mUnk_2c, 0);
    a0->mUnk_30 = func_0202b024(1, &data_020d471c, 0xd, -1, 0);
    func_0202b014(a0->mUnk_30, 0x80, 0x60, 0x28);
    a0->mUnk_34 = func_0202b024(1, &data_020d471c, 0xe, -1, 0);
    func_0202b014(a0->mUnk_34, 0x80, 0x60, 0x3c);
    if (func_020197fc()->mUnk_16 == 3) {
        a0->mUnk_44 = func_0202b024(4, data_020d4b2c, -1, 2, 0);
    } else {
        a0->mUnk_44 = func_0202b024(4, data_020d4b2c, -1, 1, 0);
    }
    func_0202b014(a0->mUnk_44, 0x80, 0x60, 2);
    a0->mUnk_48 = func_0202b024(4, data_020d4b94, -1, 3, 0x800);
    func_0202b014(a0->mUnk_48, 0x80, 0x60, 0);
    a0->mUnk_4c = func_0202b024(4, data_020d4b2c, -1, 0, 0);
    func_0202b014(a0->mUnk_4c, 0x80, 0x60, 3);
    func_0202bea8(a0->mUnk_44, 0);
    func_0202bea8(a0->mUnk_4c, 0);
}

void func_020257d8(struct Unk020257d8Z *a0) {
    s32 v1;
    s32 v2;

    func_020197fc();
    v1 = 3;
    v2 = data_020d4598 != 0 ? 0 : 0x1f;
    do {
        func_0202bc4c(a0->mUnk_24[v1], v2);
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
        func_0202f564((s32(*)()) func_0202544c, 0x20)->mUnk_24 = v1;
    }
}

// non-matching: size: 4 bytes smaller (0x32c vs 0x330); 26 words differ (first +0x1c)
void func_0202544c(void) {
    struct Unk0201e150X *v1;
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

    v1 = func_0202f368();
    v2 = v1->mUnk_20;
    if (v2 <= 3) {
        switch (v2) {
            case 0:
                v1->mUnk_28 = func_0202b024(1, &data_020d471c, -1, v1->mUnk_24 + 0xa, 1);
                if (v1->mUnk_24 == 0) {
                    func_0202b014(v1->mUnk_28, 0xe, 0x7e, 9);
                } else {
                    func_0202b014(v1->mUnk_28, 0xf2, 0x7e, 9);
                }
                v1->mUnk_28->mUnk_0e = 0;
                v3 = v1->mUnk_28;
                v3->mUnk_0c = v3->mUnk_0e;
                v1->mUnk_20 = v1->mUnk_20 + 1;
                break;
            case 1:
                v1->mUnk_1c = v1->mUnk_1c + 1;
                v4 = v1->mUnk_1c;
                if (v4 <= 9) {
                    v5 = v1->mUnk_28;
                    v5->mUnk_0c = v5->mUnk_0c + 0x200;
                    v6 = v1->mUnk_28;
                    v6->mUnk_0e = v6->mUnk_0c;
                    return;
                }
                if (v4 <= 0xb) {
                    v7 = v1->mUnk_28;
                    v7->mUnk_0c = v7->mUnk_0c - 0x100;
                    v8 = v1->mUnk_28;
                    v8->mUnk_0e = v8->mUnk_0c;
                    return;
                }
                v1->mUnk_28->mUnk_0e = 0x1000;
                v9 = v1->mUnk_28;
                v9->mUnk_0c = v9->mUnk_0e;
                v1->mUnk_1c = 0;
                v1->mUnk_20 = 3;
                break;
            case 2:
                v1->mUnk_1c = v1->mUnk_1c + 1;
                v10 = v1->mUnk_1c;
                if (v10 <= 2) {
                    v11 = v1->mUnk_28;
                    v11->mUnk_0c = v11->mUnk_0c + 0x100;
                    v12 = v1->mUnk_28;
                    v12->mUnk_0e = v12->mUnk_0c;
                    return;
                }
                if (v10 <= 9) {
                    v13 = v1->mUnk_28;
                    v13->mUnk_0c = v13->mUnk_0c - 0x200;
                    v14 = v1->mUnk_28;
                    v14->mUnk_0e = v14->mUnk_0c;
                    return;
                }
                v1->mUnk_28->mUnk_0e = 0;
                v15 = v1->mUnk_28;
                v15->mUnk_0c = v15->mUnk_0e;
                if (data_020d4594 == 0) {
                    data_020d4594 = 1;
                }
                v1->mUnk_1c = 0;
                v1->mUnk_20 = 0x63;
                data_020d4588 = 0;
                break;
            case 3:
                v16 = v1->mUnk_28;
                if (func_0202ac30(v16, (v16->mUnk_0c == 0) | data_020d4580) == 0 && data_020d4594 != 1 &&
                    data_020d4598 == 0) {
                    return;
                }
                if (func_0202ac30(v1->mUnk_28, data_020d4580) != 0) {
                    if (v1->mUnk_24 == 0) {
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
                    func_0202ec14(7);
                    data_020d4588 = 1;
                }
                v1->mUnk_20 = 2;
                break;
        }
    } else {
        if (v2 != 0x63) {
            return;
        }
        func_0202b1a0((struct Unk0206dd7c **) (&v1->mUnk_28));
        v1->mUnk_10 = 1;
    }
}

// non-matching: size: 4 bytes smaller (0x240 vs 0x244); 15 words differ (first +0x1c)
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

    v1 = func_0202f368();
    v2 = v1->mUnk_20;
    if (v2 <= 3) {
        switch (v2) {
            case 0:
                v1->mUnk_28 = func_0202b024(1, &data_020d471c, 0x10, -1, 1);
                func_0202bc4c(v1->mUnk_28, 0x1a);
                func_0202b014(v1->mUnk_28, 0x80, 0x28, 0xa);
                v1->mUnk_28->mUnk_0e = 0;
                v3 = v1->mUnk_28;
                v3->mUnk_0c = v3->mUnk_0e;
                v1->mUnk_20 = v1->mUnk_20 + 1;
                break;
            case 1:
                v1->mUnk_1c = v1->mUnk_1c + 1;
                v4 = v1->mUnk_1c;
                if (v4 <= 9) {
                    v5 = v1->mUnk_28;
                    v5->mUnk_0c = v5->mUnk_0c + 0x200;
                    v6 = v1->mUnk_28;
                    v6->mUnk_0e = v6->mUnk_0c;
                    if (v1->mUnk_1c != 6) {
                        return;
                    }
                    func_02023e1c();
                    return;
                }
                if (v4 <= 0xb) {
                    v7 = v1->mUnk_28;
                    v7->mUnk_0c = v7->mUnk_0c - 0x100;
                    v8 = v1->mUnk_28;
                    v8->mUnk_0e = v8->mUnk_0c;
                    return;
                }
                v1->mUnk_28->mUnk_0e = 0x1000;
                v9 = v1->mUnk_28;
                v9->mUnk_0c = v9->mUnk_0e;
                v1->mUnk_1c = 0;
                v1->mUnk_20 = 3;
                break;
            case 2:
                v1->mUnk_1c = v1->mUnk_1c + 1;
                v10 = v1->mUnk_1c;
                if (v10 <= 2) {
                    v11 = v1->mUnk_28;
                    v11->mUnk_0c = v11->mUnk_0c + 0x100;
                    v12 = v1->mUnk_28;
                    v12->mUnk_0e = v12->mUnk_0c;
                    return;
                }
                if (v10 <= 9) {
                    v13 = v1->mUnk_28;
                    v13->mUnk_0c = v13->mUnk_0c - 0x200;
                    v14 = v1->mUnk_28;
                    v14->mUnk_0e = v14->mUnk_0c;
                    if (v1->mUnk_1c != 4) {
                        return;
                    }
                    func_0202dd68(3);
                    return;
                }
                v1->mUnk_28->mUnk_0e = 0;
                v15 = v1->mUnk_28;
                v15->mUnk_0c = v15->mUnk_0e;
                v1->mUnk_1c = 0;
                v1->mUnk_20 = 0x63;
                break;
            case 3:
                if (data_020d4594 == 1) {
                    v1->mUnk_20 = 2;
                }
                break;
        }
    } else {
        if (v2 != 0x63) {
            return;
        }
        func_0202b1a0((struct Unk0206dd7c **) (&v1->mUnk_28));
        v1->mUnk_10 = 1;
    }
}
