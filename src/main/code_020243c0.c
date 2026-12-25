#include "main/code_020243c0.h"
#include "main/code_02000b44.h"
#include "main/code_020187d8.h"
#include "main/code_020194b8.h"
#include "main/code_0201a04c.h"
#include "main/code_0201c078.h"
#include "main/code_020222d8.h"
#include "main/code_020232a0.h"
#include "main/code_02023e84.h"
#include "main/code_0202a2a0.h"
#include "main/code_0202ae20.h"
#include "main/code_0202bb04.h"
#include "main/code_0202ec14.h"
#include "main/code_0206e6a4.h"

// non-matching: size: 28 bytes larger (0x8c4 vs 0x8a8); 212 words differ (first +0x8)
void func_020243c0(void) {
    s32 v1;
    struct Unk020d3328 *v2;
    struct Unk020241f0 *v3;
    s32 v4;
    s32 v5;
    struct Unk0210bc6c *v6;
    struct Unk0210bc6c *v7;
    struct Unk0210bc6c *v8;
    struct Unk0210bc6c *v9;
    struct Unk0210bc6c *v10;
    struct Unk0210bc6c *v11;
    s32 v12;
    s32 v13;
    s32 v14;
    s32 v15;
    s32 v16;
    struct Unk0210bc6c *v17;
    struct Unk0210bc6c *v18;
    struct Unk0210bc6c *v19;
    struct Unk0210bc6c *v20;
    struct Unk0210bc6c *v21;
    struct Unk0210bc6c *v22;
    s32 v23;
    struct Unk0210bc6c *v24;
    s32 v25;
    struct Unk0210bc6c *v26;
    s32 v27;
    s32 v28;
    s32 v29;
    s32 v30;
    s32 v31;
    u16 v32;
    u16 v33;
    s32 v34;
    struct Unk0210bc6c *v35;
    s32 v36;
    struct Unk0210bc6c *v37;
    s32 v38;
    struct Unk0210bc6c *v39;
    s32 v40;
    s16 v41;
    s16 v42;
    s32 v43;
    struct Unk0210bc6c *v44;
    s32 v45;
    struct Unk0210bc6c *v46;
    s32 v47;
    struct Unk0210bc6c *v48;
    struct Unk020243c0W *v49;

    v1 = 0;
    func_0206e764();
    v2 = func_020197fc();
    v3 = func_0202f368();
    if (data_020d4590 == 4) {
        v3->mUnk_20 = 0x63;
    }
    v4 = v3->mUnk_20;
    if (v4 <= 0x4d) {
        if (v4 < 0x4d) {
            if (v4 > 1) {
                return;
            }
            if (v4 < 0) {
                return;
            }
            switch (v4) {
                case 0:
                    v23 = v3->mUnk_28 - 1;
                    v3->mUnk_50 = func_0202b024(1, &((u8 *) &data_020d471c)[v23 / 0x10 + 1], v23 % 0x10, -1, 1);
                    func_02024340(v3);
                    if (func_020197fc()->mUnk_16 != 3) {
                        v3->mUnk_54 = func_0202b024(1, data_020d498c, -1, func_020227c4(0, v3->mUnk_28), 1);
                        func_0202beb4(v3->mUnk_54);
                        v24 = v3->mUnk_50;
                        func_0202b014(v3->mUnk_54, v24->mUnk_06, (s16) (v24->mUnk_08 - 0x10), 0x2e);
                        func_0202beb4(v3->mUnk_54);
                    }
                    v3->mUnk_20 = v3->mUnk_20 + 1;
                    break;
                case 1:
                    v25 = data_020d4590;
                    if (v25 != 0 && v25 != 2) {
                        v1 = 1;
                        if (v25 == 0) {
                            func_0202b004(v3->mUnk_50, 0x1f, 0x1f, 0x1f);
                        }
                    } else if (v25 == 2) {
                        func_0202b004(v3->mUnk_50, 0x14, 0x14, 0x14);
                    } else if (v25 == 0) {
                        func_0202b004(v3->mUnk_50, 0x1f, 0x1f, 0x1f);
                    }
                    if (func_0202ac30(v3->mUnk_50, data_020d4588 | (v1 | data_020d4580)) != 0) {
                        func_0202b004(v3->mUnk_50, 0x1f, 0x1f, 0x1f);
                        data_020d4590 = 2;
                        data_020d45a4 = v3->mUnk_28;
                        v3->mUnk_20 = 0x4d;
                    }
                    v26 = v3->mUnk_50;
                    v27 = v3->mUnk_30;
                    v28 = v26->mUnk_0c;
                    v29 = v26->mUnk_0e;
                    v30 = v26->mUnk_06;
                    v31 = v26->mUnk_08;
                    if (v27 != -1) {
                        if (v3->mUnk_2c != 0) {
                            v32 = v28 - 0x80;
                            v33 = v29 - 0x80;
                        } else {
                            v32 = v28 + 0x80;
                            v33 = v29 + 0x80;
                        }
                        if (v27 == 0) {
                            v26->mUnk_0c = v32;
                            v3->mUnk_50->mUnk_0e = v33;
                        } else if (v27 == 1) {
                            v26->mUnk_0c = v32;
                        } else if (v27 == 2) {
                            v26->mUnk_0e = v33;
                        }
                        v34 = v3->mUnk_2c;
                        if (v34 != 0) {
                            v35 = v3->mUnk_50;
                            if (v35->mUnk_0c < 0xe00 || v35->mUnk_0e < 0xe00) {
                                v36 = v34 == 0;
                                v3->mUnk_2c = v36;
                                v3->mUnk_34 = v3->mUnk_34 + 1;
                            }
                        } else {
                            v37 = v3->mUnk_50;
                            if (v37->mUnk_0c > 0x1200 || v37->mUnk_0e > 0x1200) {
                                v38 = v34 == 0;
                                v3->mUnk_2c = v38;
                                v3->mUnk_34 = v3->mUnk_34 + 1;
                            }
                        }
                        if (v3->mUnk_34 >= 2) {
                            v39 = v3->mUnk_50;
                            if (v39->mUnk_0c == 0x1000 && v39->mUnk_0e == 0x1000) {
                                func_020241f0(v3);
                            }
                        }
                    }
                    if (v3->mUnk_40 == -1) {
                        return;
                    }
                    v3->mUnk_48 = v3->mUnk_48 + 1;
                    v40 = v3->mUnk_48;
                    if (v40 % 3 != 0) {
                        return;
                    }
                    if (v3->mUnk_3c != 0) {
                        v41 = v30 - 1;
                        v42 = v31 - 1;
                    } else {
                        v41 = v30 + 1;
                        v42 = v31 + 1;
                    }
                    if (v3->mUnk_40 == 0) {
                        v3->mUnk_50->mUnk_06 = v41;
                    } else {
                        v3->mUnk_50->mUnk_08 = v42;
                    }
                    v43 = v3->mUnk_3c;
                    if (v43 != 0) {
                        v44 = v3->mUnk_50;
                        if (v44->mUnk_06 < v3->mUnk_4c - 1 || v44->mUnk_08 < v3->mUnk_4e - 1) {
                            v45 = v43 == 0;
                            v3->mUnk_3c = v45;
                            v3->mUnk_44 = v3->mUnk_44 + 1;
                        }
                    } else {
                        v46 = v3->mUnk_50;
                        if (v46->mUnk_06 > v3->mUnk_4c + 1 || v46->mUnk_08 > v3->mUnk_4e + 1) {
                            v47 = v43 == 0;
                            v3->mUnk_3c = v47;
                            v3->mUnk_44 = v3->mUnk_44 + 1;
                        }
                    }
                    if (v3->mUnk_44 < 2) {
                        return;
                    }
                    v48 = v3->mUnk_50;
                    if (v48->mUnk_06 != v3->mUnk_4c) {
                        return;
                    }
                    if (v48->mUnk_08 != v3->mUnk_4e) {
                        return;
                    }
                    func_020241f0(v3);
                    break;
            }
        } else {
            func_0202ec14(1);
            v3->mUnk_30 = 0;
            v3->mUnk_50->mUnk_06 = v3->mUnk_4c;
            v3->mUnk_50->mUnk_08 = v3->mUnk_4e;
            v3->mUnk_50->mUnk_08 = v3->mUnk_4e - 8;
            v49 = (struct Unk020243c0W *) func_0202f564((s32(*)()) func_020228b4, 0x21);
            v49->mUnk_24 = data_020d45a4;
            v49->mUnk_28 = v3->mUnk_50->mUnk_06;
            v49->mUnk_2a = v3->mUnk_50->mUnk_08;
            v3->mUnk_20 = v3->mUnk_20 + 1;
        }
    } else if (v4 <= 0x4f) {
        if (v4 < 0x4e) {
            return;
        }
        switch (v4) {
            case 0x4e:
                v5 = v3->mUnk_30;
                if (v5 == 0) {
                    v9 = v3->mUnk_50;
                    v9->mUnk_0c = v9->mUnk_0c + 0x200;
                    v10 = v3->mUnk_50;
                    v10->mUnk_0e = v10->mUnk_0c;
                    func_0202ad80(&v3->mUnk_50->mUnk_0c, 0, 0x1c00);
                    func_0202ad80(&v3->mUnk_50->mUnk_0e, 0, 0x1c00);
                    v11 = v3->mUnk_50;
                    if (v11->mUnk_0c == 0x1c00 && v11->mUnk_0e == 0x1c00) {
                        v3->mUnk_30 = v3->mUnk_30 + 1;
                    }
                } else if (v5 == 1) {
                    v6 = v3->mUnk_50;
                    v6->mUnk_0c = v6->mUnk_0c - 0x100;
                    v7 = v3->mUnk_50;
                    v7->mUnk_0e = v7->mUnk_0c;
                    v8 = v3->mUnk_50;
                    if (v8->mUnk_0c == 0x1000 && v8->mUnk_0e == 0x1000) {
                        v3->mUnk_30 = 2;
                    }
                }
                if (data_020d4598 != 0) {
                    return;
                }
                v12 = data_020d4590;
                if (v12 == 6) {
                    return;
                }
                if (v12 == 2 && data_020d45a4 == v3->mUnk_28) {
                    return;
                }
                if (func_0202ac30(v3->mUnk_50, data_020d4580) != 0) {
                    func_0202ec14(3);
                }
                if (data_020d45a4 == v3->mUnk_28) {
                    v13 = data_020d4590;
                    data_020d45a4 = 0;
                    if (v13 == 2) {
                        data_020d4590 = 0;
                    }
                }
                v3->mUnk_30 = 0;
                v3->mUnk_1c = 0;
                v3->mUnk_20 = v3->mUnk_20 + 1;
                break;
            case 0x4f:
                v14 = v3->mUnk_1c;
                v3->mUnk_1c = v14 + 1;
                if (v14 == 0 && (v15 = data_020d4590) != 0 && v15 == 2) {
                    func_0202b004(v3->mUnk_50, 0x14, 0x14, 0x14);
                }
                if (data_020d4590 >= 3 && v2->mUnk_00 != 0) {
                    return;
                }
                v16 = v3->mUnk_30;
                if (v16 == 0) {
                    v17 = v3->mUnk_50;
                    v17->mUnk_0c = v17->mUnk_0c - 0x200;
                    v18 = v3->mUnk_50;
                    v18->mUnk_0e = v18->mUnk_0c;
                    func_0202ad80(&v3->mUnk_50->mUnk_0c, 0x400, 0x1000);
                    func_0202ad80(&v3->mUnk_50->mUnk_0e, 0x400, 0x1000);
                    v19 = v3->mUnk_50;
                    if (v19->mUnk_0c != 0x400) {
                        return;
                    }
                    if (v19->mUnk_0e != 0x400) {
                        return;
                    }
                    v19->mUnk_08 = v3->mUnk_4e;
                    v3->mUnk_30 = v3->mUnk_30 + 1;
                    return;
                }
                if (v16 == 1) {
                    v20 = v3->mUnk_50;
                    v20->mUnk_0c = v20->mUnk_0c + 0x100;
                    v21 = v3->mUnk_50;
                    v21->mUnk_0e = v21->mUnk_0c;
                    func_0202ad80(&v3->mUnk_50->mUnk_0c, 0x400, 0x1000);
                    func_0202ad80(&v3->mUnk_50->mUnk_0e, 0x400, 0x1000);
                    v22 = v3->mUnk_50;
                    if (v22->mUnk_0c != 0x1000) {
                        return;
                    }
                    if (v22->mUnk_0e == 0x1000) {
                        v3->mUnk_30 = 2;
                    }
                    return;
                }
                func_020241f0(v3);
                v3->mUnk_20 = 1;
                break;
        }
    } else {
        if (v4 != 0x63) {
            return;
        }
        func_0202b1a0((struct Unk0206dd7c **) (&v3->mUnk_50));
        func_0202b1a0((struct Unk0206dd7c **) (&v3->mUnk_54));
        v3->mUnk_10 = 1;
    }
}
