#include "main/code_020352f4.h"
#include "main/code_02000b44.h"
#include "main/code_020166d8.h"
#include "main/code_020187d8.h"
#include "main/code_020194b8.h"
#include "main/code_0201a04c.h"
#include "main/code_0201c078.h"
#include "main/code_02020c84.h"
#include "main/code_0202a2a0.h"
#include "main/code_0202ae20.h"
#include "main/code_0202bb04.h"
#include "main/code_0202dfd8.h"
#include "main/code_0202ec14.h"
#include "main/code_02033f08.h"
#include "main/code_02034b08.h"
#include "main/code_02036f34.h"
#include "main/code_0206ce88.h"
#include "main/code_0206da6c.h"
#include "main/code_0206e6a4.h"

// non-matching: size, frame: 136 bytes larger (0xeb0 vs 0xe28); 302 words differ (first +0x18)
void func_020352f4(void) {
    struct Unk02035084Z *v1;
    s32 v2;
    s32 v3;
    s32 v4;
    s32 v5;
    struct Unk020d3328 *v6;
    s32 v7;
    s32 v8;
    s32 v9;
    struct Unk021139dc *v10;
    struct Unk021139dc *v11;
    s32 v12;
    s32 v13;
    s32 v14;
    s32 v15;
    s32 v16;
    s32 v17;
    s32 v18;
    s32 v19;
    s32 v20;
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
    s32 v48;
    s32 v49;
    s32 v50;
    struct Unk0210bc6c *v51;
    s32 v52;
    s32 v53;
    struct Unk0210bc6c *v54;
    u32 v55;
    s32 v56;
    struct Unk0210bc6c *v57;
    s32 v58;
    s32 v59;
    s32 v60;
    struct Unk0210bc6c *v61;
    struct Unk0210bc6c *v62;
    struct Unk0210bc6c *v63;
    struct Unk0210bc6c *v64;
    s32 v65;
    struct Unk02035084W *v66;
    struct Unk0210bc6c *v67;
    struct Unk0210bc6c *v68;
    struct Unk0210bc6c *v69;
    s32 v70;
    s32 v71;
    struct Unk0210b878B *v72;
    s32 v73;
    s32 v74;
    s32 v75;
    s32 v76;
    s32 v77;

    v1 = func_0202f368();
    func_0206e770();
    func_0206e764();
    v2 = 0;
    v3 = 0;
    v4 = 0;
    v5 = v1->mUnk_2e;
    v6 = func_020197fc();
    v7 = func_0202acbc(data_0210bcb4.mUnk_00, 0) != 0 ? 6 : 2;
    for (v8 = 0; v8 < v7; v8++) {
        v9 = v8 + 0x30;
        if (func_0202bdf4(data_0210bcb4.mUnk_c0[v8]) != 0) {
            v10 = func_0206eab8();
            v10->mUnk_00 = v10->mUnk_04 * v10->mUnk_00 + v10->mUnk_08;
            if ((u16) ((u32) (((u32) v10->mUnk_00 >> 0x10) * 0xa) >> 0x10) == 0) {
                func_0202bfe4(data_0210bcb4.mUnk_c0[v8], 6);
                v11 = func_0206eab8();
                v11->mUnk_00 = v11->mUnk_04 * v11->mUnk_00 + v11->mUnk_08;
                data_0210bcb4.mUnk_c0[v8]->mUnk_06 = (u16) ((u32) (((u32) v11->mUnk_00 >> 0x10) * 0x50) >> 0x10) + 0x58;
            }
        }
    }
    if (func_02034438((struct Unk0210bc6c **) &data_0210bcb4, &v1->mUnk_2e, v5, 0x37, 0x40, 0x41) == 1 &&
        (v1->mUnk_24 & 4) != 0) {
        func_0202ebc4(0x26);
        func_0202ebc4(0x27);
        func_0202ebc4(0x28);
        v12 = v1->mUnk_2e;
        if (v12 == 0) {
            func_0202ec14(0x26);
        } else if (v12 == 1) {
            func_0202ec14(0x27);
        } else {
            func_0202ec14(0x28);
        }
    }
    v13 = v1->mUnk_24;
    if ((v13 & 0x100) == 0 && (v13 & 4) != 0 && v1->mUnk_38 + v1->mUnk_3a < 3) {
        func_02035084();
    }
    if ((v1->mUnk_24 & 0x100) == 0 && func_0202ac30(data_0210bcb4.mUnk_00, 0) != 0) {
        v1->mUnk_24 |= 0x8000;
    }
    if ((v1->mUnk_24 & 0x400) != 0 && v1->mUnk_42[v1->mUnk_40] == func_0206d7c8()) {
        v1->mUnk_24 |= 0x1000;
        v1->mUnk_24 &= 0xfbff;
    }
    v14 = v1->mUnk_2c;
    if (v14 > 0) {
        if (v14 == 0xf) {
            func_0202ebc4(0x29);
        }
        v1->mUnk_2c = v1->mUnk_2c - 1;
    }
    if (v1->mUnk_2c == 0 && (v1->mUnk_24 & 0x2000) == 0 && func_0202ac30(data_0210bcb4.mUnk_00, 0) != 0) {
        func_0202ebc4(0x29);
        func_0202ec14(0x29);
        v1->mUnk_2c = 0x28;
    }
    v1->mUnk_28 = v1->mUnk_28 + 1;
    if (data_0210bc74->mUnk_06 > 0 && (v1->mUnk_24 & 4) != 0) {
        v1->mUnk_2a = v1->mUnk_2a + 1;
        v15 = 0x190 / data_0210bc78->mUnk_00;
        v16 = v1->mUnk_2a;
        v17 = v16 / v15;
        if (v16 % v15 == 0 && v17 <= data_0210bc74->mUnk_06) {
            func_0202c03c(data_0210bcb4.mUnk_00, (v17 << 1) + 1);
            v1->mUnk_3a = v1->mUnk_3a + 1;
        }
    }
    v18 = v1->mUnk_32;
    if (v18 < v1->mUnk_34 && v1->mUnk_28 >= data_020b4818[data_0210bc78->mUnk_00]) {
        data_0210bcb4.mUnk_18[v1->mUnk_32] =
            func_0202b024(4, data_0210bf74, data_020b4938[data_0210bc88->mUnk_00[(s16) v18].mUnk_00], -1, 0);
        func_0202b014(data_0210bcb4.mUnk_18[v1->mUnk_32], 0xfa, 0xb4, 1);
        data_0210bcb4.mUnk_68[v1->mUnk_32] = func_0202b024(4, data_0210bf74, 9, -1, 1);
        func_0202b014(data_0210bcb4.mUnk_68[v1->mUnk_32], 0xfa, 0xb4, 1);
        v19 = v1->mUnk_32;
        data_0210bcb4.mUnk_68[v19]->mUnk_0c = data_0210bc88->mUnk_00[(s16) v19].mUnk_04;
        v20 = func_0203468c(data_0210bc88->mUnk_00[v1->mUnk_32].mUnk_00);
        if (v20 == 1) {
            v21 = func_0206d878(v20);
            v1->mUnk_42[v1->mUnk_3e] = v21;
            if (data_0210bc88->mUnk_00[v1->mUnk_32].mUnk_00 != 7) {
                func_0206d8ac(v21, data_0210bf0c, 0xdc, (s16) ((v21 << 5) + 0x14), v1->mUnk_3e);
            } else {
                func_0206d8ac(v21, data_0210bf0c, 0xdc, (s16) ((v21 << 5) + 0x14), 2);
            }
            v1->mUnk_3e = v1->mUnk_3e + 1;
        }
        v1->mUnk_32 = v1->mUnk_32 + 1;
        v1->mUnk_28 = 0;
    }
    v22 = func_020340d0(v1->mUnk_3c, v1->mUnk_28);
    v23 = v22;
    v24 = 0;
    if (v22 > 0) {
        v25 = 0xa;
        v26 = 0x94;
        v27 = 0x8f;
        v28 = 0x81;
        v29 = 0x3d;
        v30 = 9;
        v31 = 4;
        v32 = -1;
        v33 = 0;
        v34 = 0xb;
        v35 = 2;
        v36 = 0;
        v37 = 0;
        v38 = 0;
        v39 = 0;
        v40 = 3;
        v41 = 0;
        v42 = 0;
        v43 = 0;
        v44 = -0x32;
        v45 = 8;
        v46 = 0x80;
        do {
            v47 = v1->mUnk_36;
            if (v47 < v1->mUnk_32) {
                v48 = v47 * 6;
                do {
                    v49 = v47 + 6;
                    v50 = v47 + 0x1a;
                    v51 = data_0210bcb4.mUnk_18[v47];
                    v52 = v49;
                    v53 = data_0210bcb4.mUnk_68[v47]->mUnk_0c;
                    v51->mUnk_06 = v51->mUnk_06 - 1;
                    v54 = data_0210bcb4.mUnk_68[v47];
                    v55 = v53 << 8;
                    v56 = v55 >> 0x10;
                    v54->mUnk_06 = v54->mUnk_06 - 1;
                    v57 = data_0210bcb4.mUnk_68[v47];
                    if (v57->mUnk_06 - (v55 >> 0x10) - 2 == 0x28) {
                        func_0202c03c(v57, v25);
                        if (func_0203468c(data_0210bc88->mUnk_00[v47].mUnk_00) == 1) {
                            v1->mUnk_24 |= 0x400;
                            func_0206d76c(v1->mUnk_42[v1->mUnk_40]);
                        }
                        if (data_0210bc88->mUnk_00[v47].mUnk_00 == 4) {
                            func_0202b014(data_0210bcb4.mUnk_fc, v26, v27, 1);
                        }
                        if (data_0210bc88->mUnk_00[v47].mUnk_00 == 3) {
                            func_0206dd6c(v28, v29);
                        }
                    }
                    if (data_0210bc8c[v47] == 0) {
                        v58 = data_0210bcb4.mUnk_68[v47]->mUnk_06;
                        if (v58 - v56 - 2 <= 0x28 && v56 + v58 >= 0x28) {
                            v59 = data_0210bc88->mUnk_00[v47].mUnk_00;
                            switch (v59) {
                                case 3:
                                    if ((v1->mUnk_24 & 0x8000) != 0) {
                                        func_0206dc78(v35);
                                        v2 = 1;
                                    }
                                    break;
                                case 4:
                                    if ((v1->mUnk_24 & 0x100) != 0) {
                                        func_0202bfe4(data_0210bcb4.mUnk_00, v1->mUnk_38 + 3);
                                        v60 = v1->mUnk_38;
                                        v2 = 1;
                                        if (v60 < 2) {
                                            v1->mUnk_38 = v60 + 1;
                                        }
                                        v1->mUnk_24 ^= 0x20;
                                        data_0210bcb4.mUnk_fc->mUnk_06 = v44;
                                    }
                                    break;
                                case 5:
                                    if ((v1->mUnk_24 & 0x1000) != 0) {
                                        v61 = func_0202b024(1, data_0210bf0c, v31, v32, v42);
                                        v62 = data_0210bcb4.mUnk_00;
                                        data_0210bcb4.mUnk_10c = v61;
                                        func_0202b014(v61, v28, v43, (s16) (v62->mUnk_0a - 1));
                                        v1->mUnk_24 |= 0x800;
                                        func_02034384(data_020b4ea4[func_0202f6d0()][data_0210bc84][v1->mUnk_40]);
                                        func_0202f564((s32(*)()) func_020348a4, 0x15);
                                        v2 = 1;
                                        v1->mUnk_40 = v1->mUnk_40 + 1;
                                    }
                                    break;
                                case 7:
                                    if ((v1->mUnk_24 & 0x1000) != 0) {
                                        v63 = func_0202b024(1, data_0210bf0c, v40, v32, v39);
                                        data_0210bcb4.mUnk_114 = (struct Unk02034d88 *) v63;
                                        func_0202b014(v63, 0x81, 0, 0xb);
                                        ((struct Unk02035084W *) func_0202f564((s32(*)()) func_02034a8c, 0x15))
                                            ->mUnk_24 = &v1->mUnk_24;
                                        v2 = 1;
                                        v1->mUnk_40 = v1->mUnk_40 + 1;
                                    }
                                    break;
                                case 6:
                                case 9:
                                case 0xa:
                                case 0xb:
                                    if ((v1->mUnk_24 & 0x1000) != 0) {
                                        v64 = func_0202b024(1, data_0210bf0c, v31, v32, v30);
                                        data_0210bcb4.mUnk_118 = v64;
                                        func_0202b014(v64, 0x81, 0, 0xb);
                                        v65 = data_0210bc88->mUnk_00[v47].mUnk_00;
                                        v66 =
                                            (struct Unk02035084W *) (v65 == 0xa
                                                                         ? func_0202f564((s32(*)()) func_020347c0, 0x15)
                                                                     : v65 == 0xb
                                                                         ? func_0202f564((s32(*)()) func_020346a0, 0x15)
                                                                         : func_0202f564((s32(*)()) func_02034974,
                                                                                         0x15));
                                        v66->mUnk_24 = &v1->mUnk_24;
                                        v66->mUnk_28 = v38;
                                        func_02034384(data_020b4ea4[func_0202f6d0()][data_0210bc84][v1->mUnk_40]);
                                        v2 = 1;
                                        v1->mUnk_40 = v1->mUnk_40 + 1;
                                    }
                                    break;
                                case 8:
                                    if ((v1->mUnk_24 & 0x1000) != 0) {
                                        v67 = func_0202b024(1, data_0210bf0c, v32, v37, v37);
                                        v68 = data_0210bcb4.mUnk_00;
                                        data_0210bcb4.mUnk_118 = v67;
                                        func_0202b014(v67, v28, v29, (s16) (v68->mUnk_0a - 1));
                                        func_02034384(data_020b4ea4[func_0202f6d0()][data_0210bc84][v1->mUnk_40]);
                                        ((struct Unk02035084W *) func_0202f564((s32(*)()) func_02034900, 0x15))
                                            ->mUnk_24 = &v1->mUnk_24;
                                        v2 = 1;
                                        v1->mUnk_40 = v1->mUnk_40 + 1;
                                    }
                                    break;
                                case 2:
                                    if (v1->mUnk_2e == 0) {
                                        v2 = 1;
                                    }
                                    v1->mUnk_30 = 0;
                                    break;
                                case 1:
                                    if (v1->mUnk_2e == 1) {
                                        v2 = 1;
                                    }
                                    v1->mUnk_30 = 1;
                                    break;
                                case 0:
                                    if (v1->mUnk_2e == 2) {
                                        v2 = 1;
                                    }
                                    v1->mUnk_30 = 2;
                                    break;
                            }
                            if (v2 == 1) {
                                data_0210bc8c[v47] = 1;
                                func_0202bfe4(data_0210bcb4.mUnk_10, 1);
                                func_0202ebc4(v45);
                                func_0202ec14(v45);
                            }
                            if ((u16) data_0210bc88->mUnk_00[v47].mUnk_00 <= 2) {
                                v3 = 1;
                            }
                        }
                    }
                    v69 = data_0210bcb4.mUnk_68[v47];
                    if (v56 + v69->mUnk_06 == 0x28) {
                        func_0202c03c(v69, v30);
                        if (data_0210bc88->mUnk_00[v47].mUnk_00 == 3) {
                            func_0206dc78(v35);
                        }
                    }
                    if (data_0210bc8c[v47] == 0 && v56 + data_0210bcb4.mUnk_68[v47]->mUnk_06 < 0x28) {
                        v4 = 1;
                        data_0210bc8c[v47] = v46;
                        v1->mUnk_24 |= 0x80;
                        func_0202bfe4(data_0210bcb4.mUnk_10, 2);
                        func_0202ebc4(v25);
                        func_0202ec14(v25);
                        v70 = data_0210bc88->mUnk_00[v47].mUnk_00;
                        if (v70 == 4) {
                            data_0210bc78->mUnk_04 = 1;
                            func_0203773c(2);
                            func_0202bfe4(data_0210bcb4.mUnk_00, v1->mUnk_38 + 6);
                            func_0202bfe4(data_0210bcb4.mUnk_0c, 1);
                            v1->mUnk_00 = (s32(*)()) func_02034b08;
                            return;
                        }
                        if (func_0203468c(v70) == 1 || v6->mUnk_16 == 4) {
                            data_0210bc78->mUnk_04 = 1;
                            if (data_0210bc88->mUnk_00[v47].mUnk_00 == 9) {
                                func_0202c03c(data_0210bcb4.mUnk_00, 9);
                                func_0203773c(2);
                                v1->mUnk_00 = (s32(*)()) func_02034b08;
                                return;
                            }
                            func_0203773c(2);
                            v1->mUnk_00 = (s32(*)()) func_02034b08;
                            return;
                        }
                    }
                    if (v56 + data_0210bcb4.mUnk_68[v47]->mUnk_06 <= -0x50) {
                        func_0202b1a0((struct Unk0206dd7c **) &data_0210bcb4.mUnk_18[v47]);
                        func_0202b1a0((struct Unk0206dd7c **) &data_0210bcb4.mUnk_68[v47]);
                        v1->mUnk_36 = v1->mUnk_36 + 1;
                        if (v1->mUnk_36 >= v1->mUnk_34) {
                            if ((v1->mUnk_24 & 0x80) == 0) {
                                v71 = 0;
                                v72 = data_0210bc78;
                                v73 = v72->mUnk_00;
                                v74 = v72->mUnk_01 - 1;
                                if (v74 <= v73) {
                                    v72->mUnk_04 = 2;
                                    func_0203773c(v71);
                                    v1->mUnk_24 |= 1;
                                    v1->mUnk_00 = (s32(*)()) func_02034b08;
                                    return;
                                }
                                func_0203773c(v71);
                                v1->mUnk_24 |= 1;
                                v1->mUnk_00 = (s32(*)()) func_02034b08;
                                return;
                            }
                            v71 = 1;
                            data_0210bc78->mUnk_04 = v71;
                            func_0203773c(v71);
                            v1->mUnk_24 |= 1;
                            v1->mUnk_00 = (s32(*)()) func_02034b08;
                            return;
                        }
                    }
                    v48 += 6;
                    v47++;
                } while (v47 < v1->mUnk_32);
            }
            v75 = v24 + 1;
            v24 = v75;
        } while (v75 < v23);
    }
    if (v23 <= 0) {
        return;
    }
    if (v3 == 0 && v1->mUnk_30 != v1->mUnk_2e) {
        v1->mUnk_24 |= 0x80;
        if (data_0210bcb4.mUnk_11c->mUnk_06 == -0x32 && v4 == 0) {
            func_0202ebc4(0xa);
            func_0202ec14(0xa);
        }
        data_0210bcb4.mUnk_11c->mUnk_06 = 0xb4;
        if (v6->mUnk_16 == 4) {
            data_0210bc78->mUnk_04 = 1;
            func_0203773c(2);
            v1->mUnk_00 = (s32(*)()) func_02034b08;
            return;
        }
    } else {
        data_0210bcb4.mUnk_11c->mUnk_06 = -0x32;
    }
    v76 = v1->mUnk_24;
    if ((v76 & 0x1000) != 0) {
        v1->mUnk_24 = v76 & 0xefff;
    }
    v77 = v1->mUnk_24;
    if ((v77 & 0x8000) != 0) {
        v1->mUnk_24 = v77 & 0x7fff;
    }
}
