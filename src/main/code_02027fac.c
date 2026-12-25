#include "main/code_02027fac.h"
#include "main/code_020187d8.h"
#include "main/code_020194b8.h"
#include "main/code_0201a04c.h"
#include "main/code_0201f1a4.h"
#include "main/code_020232a0.h"
#include "main/code_02027b44.h"
#include "main/code_0202a2a0.h"
#include "main/code_0202ae20.h"
#include "main/code_0202bb04.h"
#include "main/code_0202ec14.h"
#include "main/code_02053080.h"

// non-matching: size: 12 bytes smaller (0x860 vs 0x86c); 205 words differ (first +0x18)
void func_02027fac(void) {
    struct Unk020d3328 *v1;
    struct Unk020232a0X *v2;
    s32 v3;
    s32 v4;
    struct Unk0210bc6c *v5;
    s32 v6;
    s32 v7;
    s32 v8;
    s32 v9;
    s32 v10;
    s32 v11;
    s32 v12;
    s32 v13;
    struct Unk0210bc6c *v14;
    struct Unk0210bc6c *v15;
    struct Unk0210bc6c *v16;
    struct Unk0210bc6c *v17;
    struct Unk0210bc6c *v18;
    s32 v19;
    s32 v20;
    s32 v21;
    struct Unk0210bc6c *v22;
    struct Unk0210bc6c *v23;
    struct Unk0210bc6c *v24;
    struct Unk0210bc6c *v25;
    struct Unk0210bc6c *v26;
    s32 v27;
    struct Unk0210bc6c *v28;
    struct Unk0210bc6c *v29;
    s32 v30;
    s32 v31;
    s32 v32;
    s32 v33;
    s32 v34;
    s32 v35;

    v1 = func_020197fc();
    v2 = func_0202f368();
    v3 = v2->mUnk_20;
    if (v3 <= 3) {
        switch (v3) {
            case 0:
                v4 = v2->mUnk_24;
                switch (v4) {
                    case 2:
                        v2->mUnk_44 = func_0202b024(1, &data_020d4fb8, -1, 5, 1);
                        func_0202b014(v2->mUnk_44, 0xd0, 0xb4, 0x1f);
                        v2->mUnk_28 = 0xa;
                        break;
                    case 1:
                        v2->mUnk_44 = func_0202b024(1, &data_020d4fb8, -1, 8, 1);
                        func_0202b014(v2->mUnk_44, 0x80, 0xb4, 0x1f);
                        v2->mUnk_28 = 0;
                        break;
                    case 3:
                        v2->mUnk_44 = func_0202b024(1, &data_020d4fb8, -1, 4, 1);
                        func_0202b014(v2->mUnk_44, 0x30, 0xb4, 0x1f);
                        v2->mUnk_28 = 5;
                        break;
                    case 0:
                        v2->mUnk_44 = func_0202b024(1, &data_020d4fb8, -1, 7, 1);
                        func_0202b014(v2->mUnk_44, 0x30, 0xb4, 0x1f);
                        v2->mUnk_28 = 5;
                        break;
                }
                func_0202beb4(v2->mUnk_44);
                v2->mUnk_44->mUnk_0e = 0;
                v5 = v2->mUnk_44;
                v5->mUnk_0c = v5->mUnk_0e;
                v2->mUnk_20 = -1;
                break;
            case -1:
                v6 = 0;
                v7 = data_020d4efc;
                switch (v7) {
                    case 0:
                        v8 = data_020d4ef8;
                        switch (v8) {
                            case 0:
                            case 1:
                                if (v2->mUnk_24 == 3) {
                                    v6 = 1;
                                }
                                break;
                            case 2:
                            case 3:
                                v9 = v2->mUnk_24;
                                if (v9 == 2) {
                                    v6 = 1;
                                }
                                if (v9 == 0) {
                                    v6 = 1;
                                }
                                break;
                        }
                        break;
                    case 2:
                        v10 = v2->mUnk_24;
                        if (v10 != 0 && v10 != 2) {
                            if (v10 == 1 && v1->mUnk_16 != 3) {
                                v6 = 1;
                            }
                        } else {
                            v6 = 1;
                        }
                        break;
                }
                if (v6 != 0) {
                    v2->mUnk_1c = 0;
                    v2->mUnk_20 = 1;
                }
                break;
            case 1:
                v2->mUnk_1c = v2->mUnk_1c + 1;
                v11 = v2->mUnk_28;
                v12 = v2->mUnk_1c;
                if (v12 < v11) {
                    return;
                }
                v13 = v12 - v11;
                if (v13 <= 9) {
                    v14 = v2->mUnk_44;
                    v14->mUnk_0c = v14->mUnk_0c + 0x200;
                    v15 = v2->mUnk_44;
                    v15->mUnk_0e = v15->mUnk_0c;
                    return;
                }
                if (v13 <= 0xb) {
                    v16 = v2->mUnk_44;
                    v16->mUnk_0c = v16->mUnk_0c - 0x100;
                    v17 = v2->mUnk_44;
                    v17->mUnk_0e = v17->mUnk_0c;
                    return;
                }
                v2->mUnk_44->mUnk_0e = 0x1000;
                v18 = v2->mUnk_44;
                v18->mUnk_0c = v18->mUnk_0e;
                v2->mUnk_1c = 0;
                v2->mUnk_20 = 3;
                break;
            case 2:
                v2->mUnk_1c = v2->mUnk_1c + 1;
                v19 = v2->mUnk_28;
                v20 = v2->mUnk_1c;
                if (v20 < v19) {
                    return;
                }
                v21 = v20 - v19;
                if (v21 <= 2) {
                    v22 = v2->mUnk_44;
                    v22->mUnk_0c = v22->mUnk_0c + 0x100;
                    v23 = v2->mUnk_44;
                    v23->mUnk_0e = v23->mUnk_0c;
                    return;
                }
                if (v21 <= 9) {
                    v24 = v2->mUnk_44;
                    v24->mUnk_0c = v24->mUnk_0c - 0x200;
                    v25 = v2->mUnk_44;
                    v25->mUnk_0e = v25->mUnk_0c;
                    return;
                }
                v2->mUnk_44->mUnk_0e = 0;
                v26 = v2->mUnk_44;
                v26->mUnk_0c = v26->mUnk_0e;
                v2->mUnk_1c = 0;
                v27 = v2->mUnk_24;
                if (v27 == 0) {
                    func_0202bfe4(v2->mUnk_44, 7);
                } else if (v27 == 2) {
                    v29 = v2->mUnk_44;
                    if (v29->mUnk_28 == 0) {
                        func_0202bfe4(v29, 9);
                    }
                } else if (v27 == 3) {
                    v28 = v2->mUnk_44;
                    if (v28->mUnk_28 == 0) {
                        func_0202bfe4(v28, 4);
                    }
                }
                v2->mUnk_20 = -1;
                if (v2->mUnk_40 != 0) {
                    v2->mUnk_20 = 0x63;
                }
                break;
            case 3:
                v30 = v2->mUnk_24;
                switch (v30) {
                    case 0:
                    case 1:
                    case 2:
                        break;
                    case 3:
                        if (data_020d4efc != 0) {
                            v2->mUnk_20 = 2;
                            return;
                        }
                        if (func_0202ac30(v2->mUnk_44, 0) == 0) {
                            return;
                        }
                        func_0202bda4(v2->mUnk_44);
                        func_0202c03c(v2->mUnk_44, 6);
                        if (func_020197fc()->mUnk_16 == 3 && (v31 = data_020d4f10) != 0) {
                            data_020d4f10 = 0;
                            data_020d4f04 = 0;
                            data_020d4f0c = 1;
                            func_0202ec14(3);
                            v2->mUnk_20 = 2;
                            return;
                        }
                        v32 = data_020d4ef8;
                        data_020d4f10 = 0;
                        data_020d4f04 = 0;
                        data_020d4f0c = 0;
                        data_020d4eec = 0;
                        data_020d4ef0 = 0;
                        data_020d4f08 = 0;
                        data_020d4efc = 0;
                        switch (v32) {
                            default:
                                return;
                            case 0:
                                v2->mUnk_40 = (s32(*)()) func_0201f3dc;
                                func_0202ec14(3);
                                data_020d4f0c = 1;
                                v2->mUnk_20 = 2;
                                return;
                            case 1:
                                data_020d4ef8 = 0;
                                func_0202ec14(3);
                                data_020d4f0c = 1;
                                v2->mUnk_20 = 2;
                                return;
                        }
                        break;
                    default:
                        return;
                }
                if (data_020d4ef8 == 0) {
                    if (data_020d4efc != 2) {
                        v2->mUnk_20 = 2;
                        return;
                    }
                } else if (data_020d4f0c != 0) {
                    v2->mUnk_20 = 2;
                    return;
                }
                if (func_0202ac30(v2->mUnk_44, 0) == 0) {
                    return;
                }
                func_0202bda4(v2->mUnk_44);
                v33 = v2->mUnk_24;
                if (v33 == 2) {
                    func_0202c03c(v2->mUnk_44, 7);
                } else {
                    func_0202c03c(v2->mUnk_44, v33 + 9);
                }
                v34 = v2->mUnk_24;
                if (v34 == 0) {
                    data_020d4efc = 0;
                    func_0202ec14(3);
                    if (data_020d4ef8 == 0) {
                        return;
                    }
                    data_020d4ef8 = 0;
                    data_020d4f0c = 1;
                    return;
                }
                if (v34 == 2) {
                    data_020d4efc = 0;
                    func_0202ec14(3);
                    v35 = data_020d4ef8;
                    if (v35 == 2) {
                        v2->mUnk_40 = (s32(*)()) func_0201f3dc;
                        func_02018f1c();
                    } else if (v35 == 3) {
                        v2->mUnk_40 = (s32(*)()) func_02019c34;
                    }
                    data_020d4f0c = 1;
                    data_020d4ef8 = 0;
                    v2->mUnk_20 = 2;
                    return;
                }
                if (v1->mUnk_16 != 3) {
                    func_020537c4(v1, 0, 0x180);
                    v1->mUnk_16 = 1;
                    v1->mUnk_00 = data_020d4f04;
                    v1->mUnk_16 = 1;
                    if (v2->mUnk_24 == 1) {
                        v1->mUnk_16 = 2;
                    }
                    v2->mUnk_40 = (s32(*)()) func_02019c34;
                    data_020d4f0c = 1;
                    v2->mUnk_20 = 2;
                } else if (data_020d4f10 != 0) {
                    if (data_020d4ef8 != 0) {
                        func_020537c4(v1, 0, 0x180);
                        v1->mUnk_16 = 3;
                        v1->mUnk_00 = data_020d4f04;
                        v1->mUnk_04 = data_020d4f10;
                        v2->mUnk_40 = (s32(*)()) func_02019c34;
                        data_020d4f0c = 1;
                        v2->mUnk_20 = 2;
                    } else {
                        data_020d4ef8 = 1;
                        data_020d4f0c = 1;
                        v2->mUnk_20 = 2;
                    }
                } else {
                    data_020d4f10 = data_020d4f04;
                    data_020d4f0c = 1;
                }
                func_0202ec14(2);
                break;
        }
    } else {
        if (v3 != 0x63) {
            return;
        }
        if (v2->mUnk_40 == 0) {
            return;
        }
        data_020d4efc = 6;
        v2->mUnk_1c = v2->mUnk_1c + 1;
        if (v2->mUnk_1c > 0xa) {
            data_020d4ee8 = v2->mUnk_40;
            v2->mUnk_40 = 0;
        }
    }
}
