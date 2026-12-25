#include "main/code_0203089c.h"
#include "main/code_020166d8.h"
#include "main/code_0201a04c.h"
#include "main/code_0201c078.h"
#include "main/code_02020c84.h"
#include "main/code_0202a2a0.h"
#include "main/code_0202ae20.h"
#include "main/code_0202bb04.h"
#include "main/code_0202dfd8.h"
#include "main/code_0202ec14.h"
#include "main/code_0203058c.h"
#include "main/code_02033f08.h"
#include "main/code_02036f34.h"
#include "main/code_0206ce88.h"
#include "main/code_0206e6a4.h"

// non-matching: size, frame: 104 bytes larger (0xabc vs 0xa54); 274 words differ (first +0x4)
void func_0203089c(void) {
    s32 v1;
    s32 v2;
    s32 v3;
    s32 v4;
    s32 v5;
    s32 v6;
    s32 v7;
    s32 v8;
    s32 v9;
    s32 v10;
    struct Unk021139dc *v11;
    struct Unk021139dc *v12;
    s32 v13;
    s32 v14;
    struct Unk0210bc6c *v15;
    s32 v16;
    s32 v17;
    s32 v18;
    s32 v19;
    u32 v20;
    s32 v21;
    s32 v22;
    s32 v23;
    s32 v24;
    s32 v25;
    s32 v26;
    s32 v27;
    s32 v28;
    s32 v29;
    s32 v30;
    s32 v31;
    s32 v32;
    s32 v33;
    s32 v34;
    s32 v35;
    s32 v36;
    s32 v37;
    s32 v38;
    s32 v39;
    s32 v40;
    s32 v41;
    s32 v42;
    s32 v43;
    s32 v44;
    s32 v45;
    s32 v46;
    s32 v47;
    u32 v48;
    s32 v49;
    struct Unk0210bc6c *v50;
    struct Unk0210bc6c *v51;
    s32 v52;
    s32 v53;
    s32 v54;
    s32 v55;
    s32 v56;
    s32 v57;
    struct Unk0210bc6c *v58;
    struct Unk0210bc6c *v59;
    s32 v60;
    s32 v61;
    s32 v62;
    u8 b84[24];

    v1 = (s32) func_0202f368();
    func_0206e770();
    func_0206e764();
    v2 = 0;
    v3 = *(s16 *) ((u8 *) v1 + 0x30);
    v4 = (s32) b84;
    *(struct Unk0203089cZ *) ((u8 *) v4) = *(struct Unk0203089cZ *) ((u8 *) data_02081b54);
    v5 = 0;
    *(s32 *) ((u8 *) v4) = *(s32 *) ((u8 *) data_02081b54);
    v6 = *(s32 *) ((u8 *) v1 + 0x24);
    v7 = 0;
    if ((v6 & 0x400) != 0) {
        v8 = func_0202acbc((void *) (*(s32 *) ((u8 *) data_0210b1cc)), v2) != 0 ? 6 : 2;
        for (v9 = 0; v9 < v8; v9++) {
            v10 = v9 + 0x2e;
            if (func_0202bdf4((struct Unk0210bc6c *) (*(s32 *) ((u8 *) data_0210b1cc + (v10 << 2)))) != 0) {
                v11 = func_0206eab8();
                *(s32 *) ((u8 *) v11) = *(s32 *) ((u8 *) v11 + 4) * *(s32 *) ((u8 *) v11) + *(s32 *) ((u8 *) v11 + 8);
                if ((u16) ((u32) (((u32) * (s32 *) ((u8 *) v11) >> 0x10) * 0xa) >> 0x10) == 0) {
                    func_0202bfe4((struct Unk0210bc6c *) (*(s32 *) ((u8 *) data_0210b1cc + (v10 << 2))), 6);
                    v12 = func_0206eab8();
                    *(s32 *) ((u8 *) v12) =
                        *(s32 *) ((u8 *) v12 + 4) * *(s32 *) ((u8 *) v12) + *(s32 *) ((u8 *) v12 + 8);
                    *(u16 *) ((u8 *) *(s32 *) ((u8 *) data_0210b1cc + (v10 << 2)) + 6) =
                        (u16) ((u32) (((u32) * (s32 *) ((u8 *) v12) >> 0x10) * 0x50) >> 0x10) + 0x58;
                }
            }
        }
    }
    if (func_02034438((struct Unk0210bc6c **) ((s32) data_0210b1cc), (s16 *) (v1 + 0x30), v3, 0x35, 0x3e, 0x3f) == 1 &&
        (*(s32 *) ((u8 *) v1 + 0x24) & 0x400) != 0) {
        v13 = v3;
        if (v13 == 0) {
            func_0202ebc4(0x26);
        } else if (v13 == 1) {
            func_0202ebc4(0x27);
        } else {
            func_0202ebc4(0x28);
        }
        v14 = *(s16 *) ((u8 *) v1 + 0x30);
        if (v14 == 0) {
            func_0202ec14(0x26);
        } else if (v14 == 1) {
            func_0202ec14(0x27);
        } else {
            func_0202ec14(0x28);
        }
    }
    if ((*(s32 *) ((u8 *) v1 + 0x28) & 0x100) == 0) {
        func_020306d0();
    }
    if ((*(s32 *) ((u8 *) v1 + 0x24) & 0x800) != 0 && func_0206d7c8() == 0) {
        *(s32 *) ((u8 *) v1 + 0x28) |= 1;
    }
    if ((*(s32 *) ((u8 *) v1 + 0x24) & 0x200) != 0 &&
        func_0202bdf4((struct Unk0210bc6c *) (*(s32 *) ((u8 *) data_0210b1cc + 0x104))) != 0) {
        v15 = (struct Unk0210bc6c *) (*(s32 *) ((u8 *) data_0210b1cc + 0x100));
        if (*(s16 *) ((u8 *) v15 + 8) < 0) {
            v16 = *(s32 *) ((u8 *) data_0210b1cc + 0x104);
            func_0202b014(v15, (s16) (*(s16 *) ((u8 *) v16 + 6) - 0x14), *(s16 *) ((u8 *) v16 + 8),
                          (s16) (*(s16 *) ((u8 *) *(s32 *) ((u8 *) data_0210b1cc) + 0xa) - 1));
        }
        v17 = *(s32 *) ((u8 *) data_0210b1cc + 0x100);
        *(u16 *) ((u8 *) v17 + 8) = *(s16 *) ((u8 *) v17 + 8) + 4;
        if (*(s16 *) ((u8 *) *(s32 *) ((u8 *) data_0210b1cc + 0x100) + 8) >= 0x37) {
            func_0202b1a0((struct Unk0206dd7c **) ((s32) data_0210b2d0));
            func_0202ebc4(0x35);
            v18 = *(s16 *) ((u8 *) v1 + 0x30);
            if (v18 == 0) {
                func_0202ec14(0x26);
            } else if (v18 == 1) {
                func_0202ec14(0x27);
            } else {
                func_0202ec14(0x28);
            }
            *(u16 *) ((u8 *) *(s32 *) ((u8 *) data_0210b1cc) + 8) = 0x37;
            *(s32 *) ((u8 *) v1 + 0x24) &= 0xfdff;
            *(s32 *) ((u8 *) v1 + 0x24) |= 0x400;
            *(s16 *) ((u8 *) *(s32 *) ((u8 *) data_0210b1cc + 0x100) + 8) = -0x32;
        }
    }
    if ((*(s32 *) ((u8 *) v1 + 0x24) & 0x400) != 0 && (*(s32 *) ((u8 *) v1 + 0x28) & 0x100) == 0) {
        v19 = *(s32 *) ((u8 *) data_0210b1cc);
        v20 = *(u16 *) ((u8 *) v19 + 0xc);
        if (v20 < 0x1000) {
            *(u16 *) ((u8 *) v19 + 0xc) = v20 + 0xc8;
        } else {
            *(u16 *) ((u8 *) v19 + 0xc) = 0x1000;
        }
        v21 = *(s16 *) ((u8 *) v1 + 0x2e);
        if (v21 < 0x64) {
            *(u16 *) ((u8 *) v1 + 0x2e) = v21 + 1;
            if (*(s16 *) ((u8 *) v1 + 0x2e) == 0x32) {
                func_0202c03c((struct Unk0210bc6c *) (*(s32 *) ((u8 *) data_0210b1cc)), 2);
            }
            if (*(s16 *) ((u8 *) v1 + 0x2e) == 0x64) {
                func_0202c03c((struct Unk0210bc6c *) (*(s32 *) ((u8 *) data_0210b1cc)), 3);
            }
        }
    }
    *(u16 *) ((u8 *) v1 + 0x2c) = *(s16 *) ((u8 *) v1 + 0x2c) + 1;
    v22 = *(s16 *) ((u8 *) v1 + 0x34);
    if (v22 < *(s16 *) ((u8 *) v1 + 0x36)) {
        if (*(s16 *) ((u8 *) v1 + 0x2c) >= *(s16 *) ((u8 *) data_020b056e + (s16) v22 * 6)) {
            *(s32 *) ((u8 *) data_0210b1cc + (*(s16 *) ((u8 *) v1 + 0x34) + 4 << 2)) = (s32) func_0202b024(
                4, (void *) ((s32) data_0210b410),
                *(s16 *) ((u8 *) data_020b023c + (*(s16 *) ((u8 *) data_020b056c + (s16) v22 * 6) << 1)), -1, 0);
            func_0202b014(
                (struct Unk0210bc6c *) (*(s32 *) ((u8 *) data_0210b1cc + (*(s16 *) ((u8 *) v1 + 0x34) + 4 << 2))), 0xfa,
                0xb4, 1);
            *(s32 *) ((u8 *) data_0210b1cc + (*(s16 *) ((u8 *) v1 + 0x34) + 0x18 << 2)) =
                (s32) func_0202b024(4, (void *) ((s32) data_0210b410), 9, -1, 1);
            func_0202b014(
                (struct Unk0210bc6c *) (*(s32 *) ((u8 *) data_0210b1cc + (*(s16 *) ((u8 *) v1 + 0x34) + 0x18 << 2))),
                0xfa, 0xb4, 1);
            v23 = *(s16 *) ((u8 *) v1 + 0x34);
            *(u16 *) ((u8 *) *(s32 *) ((u8 *) data_0210b1cc + (v23 + 0x18 << 2)) + 0xc) =
                *(u16 *) ((u8 *) data_020b0570 + (s16) v23 * 6);
            if (*(s16 *) ((u8 *) data_020b056c + (s16) * (s16 *) ((u8 *) v1 + 0x34) * 6) == 3) {
                func_0206d8ac(0, (u8 *) ((s32) data_0210b3a8), 0xdc, 0x14, 0);
            }
            *(u16 *) ((u8 *) v1 + 0x34) = *(s16 *) ((u8 *) v1 + 0x34) + 1;
            *(u16 *) ((u8 *) v1 + 0x2c) = 0;
        }
    }
    v24 = func_020340d0(*(s16 *) ((u8 *) v1 + 0x3a), *(s16 *) ((u8 *) v1 + 0x2c));
    v25 = v24;
    v26 = 0;
    if (v24 > 0) {
        v27 = 0;
        v28 = 0xa;
        v29 = 0;
        v30 = 8;
        v31 = 0x80;
        v32 = 2;
        v33 = 0;
        v34 = 3;
        v35 = 0;
        v36 = -1;
        v37 = 0x94;
        v38 = 0;
        v39 = 9;
        do {
            v40 = *(s16 *) ((u8 *) v1 + 0x38);
            if (v40 < *(s16 *) ((u8 *) v1 + 0x34)) {
                v41 = v40 * 6 + (s32) data_020b056c;
                do {
                    v42 = v40 + 4;
                    v43 = v40 + 0x18;
                    v44 = *(s32 *) ((u8 *) data_0210b1cc + (v42 << 2));
                    v45 = v42;
                    v46 = *(u16 *) ((u8 *) *(s32 *) ((u8 *) data_0210b1cc + (v43 << 2)) + 0xc);
                    *(u16 *) ((u8 *) v44 + 6) = *(s16 *) ((u8 *) v44 + 6) - 1;
                    v47 = *(s32 *) ((u8 *) data_0210b1cc + (v43 << 2));
                    v48 = v46 << 8;
                    v49 = v48 >> 0x10;
                    *(u16 *) ((u8 *) v47 + 6) = *(s16 *) ((u8 *) v47 + 6) - 1;
                    v50 = (struct Unk0210bc6c *) (*(s32 *) ((u8 *) data_0210b1cc + (v43 << 2)));
                    if (*(s16 *) ((u8 *) v50 + 6) - (v48 >> 0x10) - 2 == 0x28) {
                        func_0202c03c(v50, v28);
                        if (*(s16 *) ((u8 *) v41) == 3) {
                            func_0206d76c(v27);
                            *(s32 *) ((u8 *) v1 + 0x24) |= 0x800;
                        }
                        if (*(s16 *) ((u8 *) v41) == 4) {
                            v51 = func_0202b024(1, (void *) ((s32) data_0210b340), v29, v30, v29);
                            *(s32 *) ((u8 *) data_0210b1cc + 0xf4) = (s32) v51;
                            func_0202b014(v51, v31,
                                          (s16) (*(s16 *) ((u8 *) *(s32 *) ((u8 *) data_0210b1cc) + 8) -
                                                 *(s16 *) ((u8 *) data_020b022c + (*(s16 *) ((u8 *) v1 + 0x3e) << 1))),
                                          1);
                        }
                    }
                    if (*(s16 *) ((u8 *) data_0210b1a4 + (v40 << 1)) == 0) {
                        v52 = *(s16 *) ((u8 *) *(s32 *) ((u8 *) data_0210b1cc + (v43 << 2)) + 6);
                        if (v52 - v49 - 2 <= 0x28 && v49 + v52 >= 0x28) {
                            v53 = *(s16 *) ((u8 *) v41);
                            switch (v53) {
                                case 4:
                                    if ((*(s32 *) ((u8 *) v1 + 0x28) & 0x100) != 0) {
                                        func_0202bfe4((struct Unk0210bc6c *) (*(s32 *) ((u8 *) data_0210b1cc)),
                                                      *(s16 *) ((u8 *) v1 + 0x3e) << 1);
                                        v54 = *(s16 *) ((u8 *) v1 + 0x3e);
                                        if (v54 < 4) {
                                            *(u16 *) ((u8 *) v1 + 0x3e) = v54 + 1;
                                        }
                                        func_0202b1a0((struct Unk0206dd7c **) ((s32) data_0210b2c0));
                                        v55 = *(s16 *) ((u8 *) v1 + 0x3e);
                                        v56 = *(s32 *) ((u8 *) data_0210b1cc);
                                        v2 = 1;
                                        *(u16 *) ((u8 *) &data_020b0234 + 2) =
                                            *(s16 *) ((u8 *) v56 + 8) - *(s16 *) ((u8 *) data_020b022c + (v55 << 1)) -
                                            (v55 + 1) * 0x14;
                                        v57 = *(s16 *) ((u8 *) v1 + 0x3e);
                                        *(u16 *) ((u8 *) &data_020b0234 + 6) =
                                            (v57 + 1) * 0x14 +
                                            (*(s16 *) ((u8 *) v56 + 8) - *(s16 *) ((u8 *) data_020b022c + (v57 << 1)));
                                    }
                                    break;
                                case 3:
                                    if ((*(s32 *) ((u8 *) v1 + 0x28) & 1) != 0) {
                                        func_0202c03c((struct Unk0210bc6c *) (*(s32 *) ((u8 *) data_0210b1cc + 0x100)),
                                                      v34);
                                        v58 = func_0202b024(1, (void *) ((s32) data_0210b3a8), v36, 1, v35);
                                        *(s32 *) ((u8 *) data_0210b1cc + 0x104) = (s32) v58;
                                        func_0202b014(v58, 0x94, 0, 1);
                                        func_02034384((u8 *) (*(s32 *) ((u8 *) b84 + (func_0202f6d0() << 2))));
                                        v2 = 1;
                                        *(s32 *) ((u8 *) v1 + 0x24) |= 0x200;
                                    }
                                    break;
                                case 2:
                                    if (*(s16 *) ((u8 *) v1 + 0x30) == 0) {
                                        v2 = 1;
                                    }
                                    *(u16 *) ((u8 *) v1 + 0x32) = 0;
                                    break;
                                case 1:
                                    if (*(s16 *) ((u8 *) v1 + 0x30) == 1) {
                                        v2 = 1;
                                    }
                                    *(u16 *) ((u8 *) v1 + 0x32) = 1;
                                    break;
                                case 0:
                                    if (*(s16 *) ((u8 *) v1 + 0x30) == 2) {
                                        v2 = 1;
                                    }
                                    *(u16 *) ((u8 *) v1 + 0x32) = 2;
                                    break;
                            }
                            if (v2 == 1) {
                                *(u16 *) ((u8 *) data_0210b1a4 + (v40 << 1)) = 1;
                                func_0202bfe4((struct Unk0210bc6c *) (*(s32 *) ((u8 *) data_0210b1cc + 8)), 1);
                                func_0202ec14(v30);
                            }
                            if ((u32) * (u16 *) ((u8 *) v41) <= 2) {
                                v5 = 1;
                            }
                        }
                    }
                    v59 = (struct Unk0210bc6c *) (*(s32 *) ((u8 *) data_0210b1cc + (v43 << 2)));
                    if (v49 + *(s16 *) ((u8 *) v59 + 6) == 0x28) {
                        func_0202c03c(v59, v39);
                        v60 = *(s32 *) ((u8 *) v1 + 0x24);
                        if ((v60 & 0x800) != 0) {
                            *(s32 *) ((u8 *) v1 + 0x24) = v60 & 0xf7ff;
                        }
                    }
                    if (*(s16 *) ((u8 *) data_0210b1a4 + (v40 << 1)) == 0 &&
                        v49 + *(s16 *) ((u8 *) *(s32 *) ((u8 *) data_0210b1cc + (v43 << 2)) + 6) < 0x28) {
                        v7 = 1;
                        *(u16 *) ((u8 *) data_0210b1a4 + (v40 << 1)) = 2;
                        *(s32 *) ((u8 *) v1 + 0x24) |= 2;
                        func_0202bfe4((struct Unk0210bc6c *) (*(s32 *) ((u8 *) data_0210b1cc + 8)), 2);
                        func_0202ec14(v28);
                        if ((u16) (s16) (*(s16 *) ((u8 *) v41) - 3) <= 1) {
                            func_0203773c(2);
                            *(s32 *) ((u8 *) v1) = (s32) func_0203058c;
                            return;
                        }
                    }
                    if (v49 + *(s16 *) ((u8 *) *(s32 *) ((u8 *) data_0210b1cc + (v43 << 2)) + 6) <= -0x50) {
                        func_0202b1a0((struct Unk0206dd7c **) ((v45 << 2) + (s32) data_0210b1cc));
                        func_0202b1a0((struct Unk0206dd7c **) ((v43 << 2) + (s32) data_0210b1cc));
                        *(u16 *) ((u8 *) v1 + 0x38) = *(s16 *) ((u8 *) v1 + 0x38) + 1;
                        if (*(s16 *) ((u8 *) v1 + 0x38) >= *(s16 *) ((u8 *) v1 + 0x36)) {
                            if ((*(s32 *) ((u8 *) v1 + 0x24) & 2) != 0) {
                                v61 = 1;
                                func_0203773c(v61);
                                *(s32 *) ((u8 *) v1 + 0x24) |= 1;
                                *(s32 *) ((u8 *) v1) = (s32) func_0203058c;
                                return;
                            }
                            v61 = 0;
                            func_0203773c(v61);
                            *(s32 *) ((u8 *) v1 + 0x24) |= 1;
                            *(s32 *) ((u8 *) v1) = (s32) func_0203058c;
                            return;
                        }
                    }
                    v41 += 6;
                    v40++;
                } while (v40 < *(s16 *) ((u8 *) v1 + 0x34));
            }
            v62 = v26 + 1;
            v26 = v62;
        } while (v62 < v25);
    }
    if (v25 <= 0) {
        return;
    }
    if (v5 == 0 && *(s16 *) ((u8 *) v1 + 0x32) != *(s16 *) ((u8 *) v1 + 0x30)) {
        *(s32 *) ((u8 *) v1 + 0x24) |= 2;
        if (*(s16 *) ((u8 *) *(s32 *) ((u8 *) data_0210b1cc + 0x108) + 6) == -0x32 && v7 == 0) {
            func_0202ebc4(0xa);
            func_0202ec14(0xa);
        }
        *(u16 *) ((u8 *) *(s32 *) ((u8 *) data_0210b1cc + 0x108) + 6) = 0xb4;
    } else {
        *(s16 *) ((u8 *) *(s32 *) ((u8 *) data_0210b1cc + 0x108) + 6) = -0x32;
    }
    *(s32 *) ((u8 *) v1 + 0x28) = 0;
}
