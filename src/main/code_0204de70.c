#include "main/code_0204de70.h"
#include "fixed_arctangent.h"
#include "main/code_02000b44.h"
#include "main/code_020166d8.h"
#include "main/code_020194b8.h"
#include "main/code_0201a04c.h"
#include "main/code_02020c84.h"
#include "main/code_0202a2a0.h"
#include "main/code_0202ae20.h"
#include "main/code_0202ec14.h"
#include "main/code_02036f34.h"
#include "main/code_02037b8c.h"
#include "main/code_0204d404.h"
#include "main/code_0206da6c.h"
#include "main/code_0206e6a4.h"

// non-matching: size: 4 bytes smaller (0xdd8 vs 0xddc); 379 words differ (first +0xc)
void func_0204de70(void) {
    s16 v106;
    s32 v105;
    s32 v104;
    s16 v103;
    s32 v102;
    s32 v101;
    s32 v100;
    s32 v99;
    s16 v98;
    s16 v97;
    struct Unk0210bc6c *v96;
    s32 v95;
    struct Unk021139dc *v94;
    struct Unk021139dc *v93;
    struct Unk0204de70W *v92;
    s32 v91;
    s32 v90;
    struct Unk0210bc6c *v89;
    struct Unk021102cc *v88;
    struct Unk021139dc *v87;
    struct Unk021102cc *v86;
    struct Unk0210bc6c *v85;
    s32 v84;
    struct Unk0204de70W *v83;
    s16 v82;
    struct Unk0204de70U *v81;
    s32 v80;
    struct Unk0204de70 *v79;
    struct Unk0204de70 *v78;
    struct Unk0204de70 *v77;
    struct Unk0204de70W *v76;
    s16 v75;
    s32 v74;
    struct Unk0204de70 *v73;
    s32 v72;
    s32 v71;
    s16 v70;
    s32 v69;
    s32 v68;
    s32 v67;
    struct Unk0204de70U *v66;
    s32 v65;
    s32 v64;
    struct Unk0210bc6c *v63;
    s32 v62;
    u16 v61;
    s32 v60;
    struct Unk021102cc *v59;
    s16 v58;
    s16 *v57;
    struct Unk021102cc *v56;
    s32 v55;
    u16 v54;
    s32 v53;
    struct Unk0210bc6c *v52;
    u16 v51;
    s32 v50;
    struct Unk0210bc6c *v49;
    s16 v48;
    struct Unk0204de70W *v47;
    s32 v46;
    struct Unk0210bc6c *v45;
    s32 v44;
    u16 v43;
    s32 v42;
    struct Unk021102cc *v41;
    s32 v40;
    s32 v39;
    s16 v38;
    s16 *v37;
    struct Unk021102cc *v36;
    s16 v35;
    s32 v34;
    u16 v33;
    s32 v32;
    s32 v31;
    struct Unk0210bc6c *v30;
    u16 v29;
    s32 v28;
    s32 v27;
    struct Unk0210bc6c *v26;
    s16 v25;
    struct Unk0204de70W *v24;
    s32 v23;
    s32 v22;
    s32 v21;
    s16 v20;
    s32 v19;
    s32 v18;
    s32 v17;
    s16 v16;
    s32 v15;
    s32 v14;
    s32 v13;
    s32 v12;
    s32 v11;
    s16 v10;
    s32 v9;
    struct Unk0204de70W *v8;
    struct Unk0210bc6c *v7;
    s16 v6;
    s32 v5;
    s32 v4;
    s32 v3;
    struct Unk0211399c *v2;
    struct Unk0204de70S *v1;

    v1 = func_0202f368();
    v2 = func_0206e770();
    if (func_02038374() == 2) {
        v3 = data_0211031c.mUnk_74->mUnk_06;
        if (v3 >= 0xc8 && v3 <= 0xe0) {
            v4 = 0;
        } else if (v3 >= 0x70 && v3 <= 0xc8) {
            v4 = 1;
        } else {
            v4 = 2;
        }
        func_0203773c(v4);
        if ((v1->mUnk_36 & 4) != 0) {
            func_0202b1a0((struct Unk0206dd7c **) data_02110334);
        }
        func_02038384(0);
        v1->mUnk_00 = (s32(*)()) func_0204d9e8;
        return;
    }
    if (v1->mUnk_30 == 0) {
        func_0204da2c();
    }
    if (func_0202ac30(data_0211031c.mUnk_00[0], 0) != 0) {
        v5 = FX_Atan2Idx(v2->mUnk_00 - 0x80, v2->mUnk_02 - 0x60);
        for (v6 = 0; v6 < 0x20; v6++) {
            if (v6 * 0xffff / 0x20 <= v5 && v5 <= (v6 + 1) * 0xffff / 0x20) {
                v1->mUnk_24 = v6;
                v1->mUnk_26 = 0x10;
                break;
            }
        }
        v1->mUnk_38 = v2->mUnk_00;
        v1->mUnk_3a = v2->mUnk_02;
        func_0206dc78(2);
        v1->mUnk_44 = 1;
    }
    if (v2->mUnk_04 == 1 && v1->mUnk_44 == 1) {
        if (v1->mUnk_30 == 0) {
            if ((v1->mUnk_36 & 4) == 0 && (v1->mUnk_38 != v2->mUnk_00 || v1->mUnk_3a != v2->mUnk_02)) {
                v1->mUnk_36 = v1->mUnk_36 | 4;
                v7 = func_0202b024(1, &data_021103e0, 1, -1, 2);
                data_0211031c.mUnk_18 = v7;
                func_0202b014(v7, 0x80, 0x60, 1);
            }
            if ((v1->mUnk_36 & 4) != 0 && v1->mUnk_38 == v2->mUnk_00 && v1->mUnk_3a == v2->mUnk_02) {
                func_0202b1a0((struct Unk0206dd7c **) data_02110334);
                v1->mUnk_36 = v1->mUnk_36 & 0xfffb;
            }
            if ((v1->mUnk_36 & 4) != 0) {
                v8 = (struct Unk0204de70W *) (&data_0211031c);
                v8->mUnk_18->mUnk_06 = v2->mUnk_00;
                v8->mUnk_18->mUnk_08 = v2->mUnk_02;
                data_0211031c.mUnk_18->mUnk_10 =
                    0xffff - FX_Atan2Idx(v1->mUnk_38 - v2->mUnk_00, v1->mUnk_3a - v2->mUnk_02);
                v1->mUnk_38 = v2->mUnk_00;
                v1->mUnk_3a = v2->mUnk_02;
            }
        }
        v9 = FX_Atan2Idx(v2->mUnk_00 - 0x80, v2->mUnk_02 - 0x60);
        for (v10 = 0; v10 < 0x20; v10++) {
            if (v10 * 0xffff / 0x20 <= v9 && v9 <= (v10 + 1) * 0xffff / 0x20) {
                v11 = v10;
                break;
            }
        }
        v12 = v1->mUnk_28;
        if (v12 == -1) {
            if ((v11 < 8 && v1->mUnk_24 > 0x18) || (v21 = v1->mUnk_24) < v11) {
                v1->mUnk_28 = 0;
            } else if ((v11 > 0x18 && v21 < 8) || v21 > v11) {
                v1->mUnk_28 = 1;
            }
        } else if (v12 == 0) {
            if ((v11 < 8 && v1->mUnk_24 > 0x18) || (v17 = v1->mUnk_24) < v11) {
                if (v1->mUnk_3c == 0) {
                    v1->mUnk_3c = 1;
                }
                if (v11 < 8 && v1->mUnk_24 > 0x18) {
                    v1->mUnk_48 = 1;
                }
                if (v1->mUnk_48 == 1 && v1->mUnk_26 < v11) {
                    v18 = v1->mUnk_3c;
                    if (v18 < 0) {
                        v19 = v18 + 5;
                        if (v19 < 0) {
                            v20 = v19;
                        } else {
                            v20 = 0;
                        }
                        v1->mUnk_3c = v20;
                    }
                    v1->mUnk_3c = v1->mUnk_3c + 1;
                    v1->mUnk_48 = 0;
                    v1->mUnk_36 = v1->mUnk_36 | 8;
                    func_0202ec14(data_020ba80a[data_021102c8].mUnk_00);
                }
            } else if ((v11 > 0x18 && v17 < 8) || v17 > v11) {
                v1->mUnk_28 = -1;
                v1->mUnk_48 = 0;
            }
        } else if ((v11 > 0x18 && v1->mUnk_24 < 8) || (v13 = v1->mUnk_24) > v11) {
            if (v1->mUnk_3c == 0) {
                v1->mUnk_3c = -1;
            }
            if (v11 > 0x18 && v1->mUnk_24 < 8) {
                v1->mUnk_48 = 1;
            }
            if (v1->mUnk_48 == 1 && v1->mUnk_26 > v11) {
                v14 = v1->mUnk_3c;
                if (v14 > 0) {
                    v15 = v14 - 5;
                    if (v15 > 0) {
                        v16 = v15;
                    } else {
                        v16 = 0;
                    }
                    v1->mUnk_3c = v16;
                }
                v1->mUnk_3c = v1->mUnk_3c - 1;
                v1->mUnk_48 = 0;
                v1->mUnk_36 = v1->mUnk_36 | 8;
                func_0202ec14(data_020ba80a[data_021102c8].mUnk_00);
            }
        } else if ((v11 < 8 && v13 > 0x18) || v13 < v11) {
            v1->mUnk_28 = -1;
            v1->mUnk_48 = 0;
        }
        v1->mUnk_24 = v11;
    } else {
        if (v1->mUnk_44 == 1) {
            func_0206dc78(1);
        }
        v1->mUnk_28 = -1;
        v1->mUnk_44 = 0;
    }
    if (v1->mUnk_3c > 0) {
        v1->mUnk_2a = 0;
    } else {
        v1->mUnk_2a = 1;
    }
    v22 = v1->mUnk_3c;
    if (v22 < 0) {
        v23 = -v22;
    } else {
        v23 = v22;
    }
    if (v23 > 0) {
        if (v22 < 0) {
            v22 = -v22;
        }
        if (v1->mUnk_2a == 0) {
            v24 = (struct Unk0204de70W *) (&data_0211031c);
            for (v25 = 0; v25 < 3; v25++) {
                v26 = v24->mUnk_00[v25];
                v27 = v26->mUnk_10;
                v28 = v27 - (v22 + 1) * 0x64;
                if (v28 >= 0) {
                    v29 = v28;
                } else {
                    v29 = 0xffff - v27;
                }
                v26->mUnk_10 = v29;
                if (((struct Unk0204de70_108 *) data_020ba808)[data_021102c8].mUnk_00 == 1) {
                    v30 = v24->mUnk_00[v25 + 3];
                    v31 = v30->mUnk_10;
                    v32 = v31 - (v22 + 1) * 0x64;
                    if (v32 >= 0) {
                        v33 = v32;
                    } else {
                        v33 = 0xffff - v31;
                    }
                    v30->mUnk_10 = v33;
                }
            }
            v34 = v1->mUnk_3c;
            if (v34 < 0) {
                v34 = -v34;
            }
            v35 = (v34 + 1) * 0xc8;
            if (v1->mUnk_30 == 0) {
                v36 = data_021102cc;
                v37 = (s16 *) data_0207c53c;
                v38 = 0;
                do {
                    v39 = v36[v38].mUnk_04;
                    v40 = v38 + 1;
                    v41 = &v36[v38];
                    v42 = v39 - v35;
                    if (v42 >= 0) {
                        v43 = v42;
                    } else {
                        v43 = 0xffff - v39;
                    }
                    v41->mUnk_04 = v43;
                    v44 = (s16) v41->mUnk_06 * (s16) v37[(v41->mUnk_04 >> 4 << 1) + 1];
                    v36[v38].mUnk_00->mUnk_06 = v44 / 0x1000 + 0x80;
                    v45 = v36[v38].mUnk_00;
                    v38 = v40;
                    v46 = (s16) v41->mUnk_06 * (s16) * (s16 *) ((u8 *) v37 + (v41->mUnk_04 >> 4 << 2));
                    v45->mUnk_08 = v46 / 0x1000 + 0x60;
                } while (v38 < 0xa);
            }
        } else {
            v47 = (struct Unk0204de70W *) (&data_0211031c);
            for (v48 = 0; v48 < 3; v48++) {
                v49 = v47->mUnk_00[v48];
                v50 = (v22 + 1) * 0x64 + v49->mUnk_10;
                if (v50 <= 0xffff) {
                    v51 = v50;
                } else {
                    v51 = v50 + 0xffff0001;
                }
                v49->mUnk_10 = v51;
                if (((struct Unk0204de70_108 *) data_020ba808)[data_021102c8].mUnk_00 == 1) {
                    v52 = v47->mUnk_00[v48 + 3];
                    v53 = (v22 + 1) * 0x64 + v52->mUnk_10;
                    if (v53 <= 0xffff) {
                        v54 = v53;
                    } else {
                        v54 = v53 + 0xffff0001;
                    }
                    v52->mUnk_10 = v54;
                }
            }
            v55 = v1->mUnk_3c;
            if (v55 < 0) {
                v55 = -v55;
            }
            if (v1->mUnk_30 == 0) {
                v56 = data_021102cc;
                v57 = (s16 *) data_0207c53c;
                v58 = 0;
                do {
                    v59 = &v56[v58];
                    v60 = (v55 + 1) * 0xc8 + v56[v58].mUnk_04;
                    if (v60 <= 0xffff) {
                        v61 = v60;
                    } else {
                        v61 = v60 + 0xffff0001;
                    }
                    v59->mUnk_04 = v61;
                    v62 = (s16) v59->mUnk_06 * (s16) v57[(v59->mUnk_04 >> 4 << 1) + 1];
                    v56[v58].mUnk_00->mUnk_06 = v62 / 0x1000 + 0x80;
                    v63 = v56[v58].mUnk_00;
                    v58++;
                    v64 = (s16) v59->mUnk_06 * (s16) * (s16 *) ((u8 *) v57 + (v59->mUnk_04 >> 4 << 2));
                    v63->mUnk_08 = v64 / 0x1000 + 0x60;
                } while (v58 < 0xa);
            }
        }
    }
    v65 = v1->mUnk_2e;
    if ((v65 == 0 && data_0211031c.mUnk_74->mUnk_06 >= 0x70) || (v65 == 1 && data_0211031c.mUnk_74->mUnk_06 >= 0xc8)) {
        v66 = (struct Unk0204de70U *) func_0202f564((s32(*)()) func_0204ddb8, 0x15);
        v66->mUnk_1e = v1->mUnk_2e;
        v66->mUnk_1c = 0;
        v1->mUnk_2e = v1->mUnk_2e + 1;
    }
    v67 = v1->mUnk_3c;
    v68 = v1->mUnk_2c;
    if (v67 < 0) {
        v69 = -v67;
    } else {
        v69 = v67;
    }
    v70 = 4 - v69 / 0xc;
    if (v70 == 0) {
        v70 = 1;
    }
    if (v68 % v70 == 0) {
        if (v67 < 0) {
            v71 = -v67;
        } else {
            v71 = v67;
        }
        v72 = 0;
        if (v71 > 5) {
            v72 = 1;
        } else {
            if (v67 < 0) {
                v67 = -v67;
            }
            if (v67 > 0) {
                if (v68 % 8 == 0) {
                    v72 = 1;
                }
            } else {
                v73 = data_0211031c.mUnk_74;
                v74 = v73->mUnk_06 - 1;
                if (v74 > 0x10) {
                    v75 = v74;
                } else {
                    v75 = 0x10;
                }
                v73->mUnk_06 = v75;
            }
        }
        v76 = (struct Unk0204de70W *) (&data_0211031c);
        v77 = v76->mUnk_74;
        v77->mUnk_06 = v77->mUnk_06 + v72;
        v78 = v76->mUnk_74;
        if (v78->mUnk_06 > 0xf0) {
            v78->mUnk_06 = 0xf0;
        }
        v79 = data_0211031c.mUnk_74;
        if (v79->mUnk_06 < 0x10) {
            v79->mUnk_06 = 0x10;
        }
        v80 = data_0211031c.mUnk_74->mUnk_06;
        if (v80 == 0xf0) {
            if (v80 == 0xf0) {
                v81 = (struct Unk0204de70U *) func_0202f564((s32(*)()) func_0204dba4, 0x15);
                v82 = 0;
                v81->mUnk_28 = v82;
                v81->mUnk_24 = v1->mUnk_2a;
                v81->mUnk_26 = v1->mUnk_3c;
                v81->mUnk_2c = v1->mUnk_30;
                if (v1->mUnk_30 == 0) {
                    v83 = (struct Unk0204de70W *) (&data_0211031c);
                    do {
                        v84 = v82 + 0x12;
                        v83->mUnk_00[v84] = func_0202b024(1, &data_021103e0, -1, 2, 2);
                        v85 = data_021102cc[v82].mUnk_00;
                        func_0202b014(v83->mUnk_00[v84], v85->mUnk_06, v85->mUnk_08, (s16) (v85->mUnk_0a + 1));
                        v82++;
                    } while (v82 < 0xa);
                } else {
                    v86 = data_021102cc;
                    do {
                        v87 = func_0206eab8();
                        v87->mUnk_00 = v87->mUnk_04 * v87->mUnk_00 + v87->mUnk_08;
                        v86[v82].mUnk_00 =
                            func_0202b024(1, &data_021103e0, -1, (u16) (v87->mUnk_00 >> 0x10 >> 0xf) + 1, 2);
                        v88 = &v86[v82];
                        v89 = v86[v82].mUnk_00;
                        v82++;
                        v90 = (s16) v88->mUnk_06 * (s16) ((s16 *) data_0207c53c)[(v88->mUnk_04 >> 4 << 1) + 1];
                        v89->mUnk_06 = v90 / 0x1000 + 0x80;
                    } while (v82 < 0xa);
                }
            }
            func_0202ec14(data_020ba80c[data_021102c8].mUnk_00);
            func_0203773c(2);
            if ((v1->mUnk_36 & 4) != 0) {
                func_0202b1a0((struct Unk0206dd7c **) data_02110334);
            }
            func_02038384(0);
            v1->mUnk_00 = (s32(*)()) func_0204d9e8;
        }
    }
    v1->mUnk_2c = v1->mUnk_2c + 1;
    v91 = v1->mUnk_34;
    if (v1->mUnk_2c % (v91 / 8) == 0 && v1->mUnk_32 < 0xa && v1->mUnk_30 == 0) {
        v92 = (struct Unk0204de70W *) (&data_0211031c);
        do {
            v93 = func_0206eab8();
            v93->mUnk_00 = v93->mUnk_04 * v93->mUnk_00 + v93->mUnk_08;
            v92->mUnk_00[v1->mUnk_32 + 7]->mUnk_06 = (u16) ((u32) ((v93->mUnk_00 >> 0x10) * 0x8c) >> 0x10) + 0x3a;
            v94 = func_0206eab8();
            v94->mUnk_00 = v94->mUnk_04 * v94->mUnk_00 + v94->mUnk_08;
            v92->mUnk_00[v1->mUnk_32 + 7]->mUnk_08 = (u16) ((u32) ((v94->mUnk_00 >> 0x10) * 0x8c) >> 0x10) + 0x1a;
            v95 = v1->mUnk_32;
            v96 = v92->mUnk_00[v95 + 7];
            v97 = v96->mUnk_08 - 0x60;
            v98 = v96->mUnk_06 - 0x80;
        } while (v98 * v98 + v97 * v97 > 0x1081);
        v1->mUnk_32 = v95 + 1;
    }
    v99 = v1->mUnk_2c;
    if (v99 % 0x19 != 0) {
        return;
    }
    v100 = v1->mUnk_36;
    if ((v100 & 8) == 0) {
        v101 = v1->mUnk_3c;
        if (v101 < 0) {
            v102 = v101 + 5;
            if (v102 < 0) {
                v103 = v102;
            } else {
                v103 = 0;
            }
            v1->mUnk_3c = v103;
        }
        v104 = v1->mUnk_3c;
        if (v104 > 0) {
            v105 = v104 - 5;
            if (v105 > 0) {
                v106 = v105;
            } else {
                v106 = 0;
            }
            v1->mUnk_3c = v106;
        }
    } else {
        v1->mUnk_36 = v100 & 0xfff7;
    }
    if (v1->mUnk_3e == 0 && v1->mUnk_3c == 0 && v2->mUnk_04 != 1) {
        v1->mUnk_44 = 0;
    }
    v1->mUnk_3e = v1->mUnk_3c;
}
