#include "main/code_0205a8b0.h"
#include "main/code_02000b44.h"
#include "main/code_020166d8.h"
#include "main/code_020187d8.h"
#include "main/code_020194b8.h"
#include "main/code_0201a04c.h"
#include "main/code_0201d884.h"
#include "main/code_0202a2a0.h"
#include "main/code_0202ae20.h"
#include "main/code_0202bb04.h"
#include "main/code_0202ec14.h"
#include "main/code_02037b8c.h"
#include "main/code_02059c34.h"
#include "main/code_0206e6a4.h"

// non-matching: order: 2 words differ (first +0x48)
void func_0205b1c4(void) {
    struct Unk0205b1c4W *v1;
    s32 v2;
    struct Unk020bc3f8 *v3;
    struct Unk020bc3f8 *v4;
    struct Unk0205b1c4Z *v5;
    s32 v6;
    s32 v7;
    s32 v8;

    v1 = func_0202f368();
    v2 = v1->mUnk_34;
    if (v2 < 0x1e) {
        v1->mUnk_34 = v2 + 1;
        if (data_02111cec == 0x11) {
            v3 = data_02111cf0;
            v1->mUnk_20->mUnk_06 = (v3->mUnk_08 >> 1) + 0x24 - v3->mUnk_0c;
        } else {
            v4 = data_02111cf0;
            v1->mUnk_20->mUnk_06 = (v4->mUnk_08 >> 1) + 0x44 - v4->mUnk_0c;
        }
        v5 = v1->mUnk_20;
        v6 = 0x1e - v1->mUnk_34;
        v5->mUnk_06 = v5->mUnk_06 - (v6 << 7) / 0x1e;
        v7 = (0x1e - v1->mUnk_34) * 0x98;
        v1->mUnk_20->mUnk_08 = v7 / 0x1e + 0x48;
        v1->mUnk_24->mUnk_06 = v1->mUnk_20->mUnk_06 + 4;
        v1->mUnk_24->mUnk_08 = v1->mUnk_20->mUnk_08 + 4;
        v8 = v1->mUnk_34 * 0x1f;
        v1->mUnk_28->mUnk_1a = v8 / 0x1e;
        return;
    }
    func_020197fc()->mUnk_1c = 0;
    if (func_0201e140() != 0) {
        return;
    }
    v1->mUnk_34 = 0;
    func_02038384(1);
    v1->mUnk_00 = (s32(*)()) func_0205b010;
}

void func_0205b010(void) {
    struct Unk0205b010V *v1;
    s32 v2;
    s32 v3;
    struct Unk020bc3f8 *v4;
    s32 v5;
    s32 v6;
    struct Unk0205b010Z *v7;
    struct Unk0210bc6c *v8;
    struct Unk0205b010W *v9;

    v1 = func_0202f368();
    v2 = 0;
    v1->mUnk_38 = v1->mUnk_38 + 1;
    v3 = v1->mUnk_34;
    if (v3 == 0) {
        if (func_0202ac30(v1->mUnk_28, v2) != 0) {
            v1->mUnk_30 = v1->mUnk_30 + 1;
            v1->mUnk_34 = v1->mUnk_34 + 1;
            func_0205adb8();
            if (data_02111cec == 0x11) {
                v1->mUnk_2c->mUnk_1a = 0x1f;
                func_0202c03c(v1->mUnk_28, 0xe);
            } else {
                func_0202c03c(v1->mUnk_28, 0xf);
            }
            func_0202ec14(data_02111cf0->mUnk_12);
        }
    } else {
        v1->mUnk_34 = v3 + 1;
        if (v1->mUnk_34 == 8) {
            v1->mUnk_34 = v2;
            v1->mUnk_38 = v2;
            v4 = data_02111cf0;
            v5 = v4->mUnk_10;
            v6 = v1->mUnk_30;
            if (v6 >= v5) {
                v2 = 1;
            } else {
                v7 = v1->mUnk_20;
                v7->mUnk_06 = v7->mUnk_06 - v4->mUnk_0c;
                v1->mUnk_24->mUnk_06 = v1->mUnk_20->mUnk_06 + 4;
                v8 = v1->mUnk_28;
                v8->mUnk_06 = v8->mUnk_06 - data_02111cf0->mUnk_0c;
            }
            if (data_02111cec == 0x11) {
                func_0202c03c(v1->mUnk_28, 0xd);
                v9 = v1->mUnk_2c;
                v9->mUnk_06 = v9->mUnk_06 - data_02111cf0->mUnk_0c;
            } else {
                func_0202c03c(v1->mUnk_28, 0x10);
            }
        }
    }
    if (v1->mUnk_34 != 0) {
        return;
    }
    if (v2 != 1 && func_02038374() != 2) {
        return;
    }
    func_02038384(0);
    v1->mUnk_00 = (s32(*)()) func_0205aed8;
}

void func_0205aed8(void) {
    struct Unk0205aed8Z *v1;
    struct Unk020d3328 *v2;
    s32 v3;
    s32 v4;
    s32 v5;

    v1 = func_0202f368();
    v2 = func_020197fc();
    if (v1->mUnk_34 == 0x14) {
        if (v2->mUnk_16 == 4) {
            v2->mUnk_30.mUnk_02 = v2->mUnk_30.mUnk_00;
            if (v1->mUnk_30 == data_02111cf0->mUnk_10) {
                if (v2->mUnk_30.mUnk_00 == v2->mUnk_30.mUnk_01 - 1) {
                    v2->mUnk_30.mUnk_04 = 2;
                }
                func_02019818(0);
            } else {
                v2->mUnk_30.mUnk_04 = 1;
                func_02019818(2);
            }
        } else {
            v3 = v1->mUnk_30;
            v4 = data_02111cf0->mUnk_10;
            if (v3 == v4 && v1->mUnk_3c >= (v4 << 3) / 0xa) {
                func_02019818(0);
            } else {
                v5 = v4 << 3;
                if (v3 >= v5 / 0xa) {
                    func_02019818(1);
                } else {
                    func_02019818(2);
                }
            }
        }
    }
    v1->mUnk_34 = v1->mUnk_34 + 1;
    if (func_02019808() == 3) {
        data_02111ce8 = (s32(*)()) func_02019c34;
        v1->mUnk_10 = 1;
    }
}

// non-matching: order: 1 word differs (first +0x5c)
void func_0205adb8(void) {
    struct Unk0205adb8Z *v1;
    struct Unk0205adb8Y *v2;
    struct Unk020bc3f8 *v3;
    struct Unk020bc3f8 *v4;
    struct Unk020bc3f8 *v5;

    v1 = func_0202f368();
    v2 = (struct Unk0205adb8Y *) (data_02111cf0->mUnk_0e == 0 ? func_0202f564((s32(*)()) func_0205a8b0, 0x10)
                                                              : func_0202f564((s32(*)()) func_0205a794, 0x10));
    v3 = data_02111cf0;
    v2->mUnk_24 = (v3->mUnk_08 >> 1) + 0x68 - v3->mUnk_0c * v1->mUnk_30;
    v2->mUnk_26 = 0x58;
    v4 = data_02111cf0;
    v2->mUnk_28 = v4->mUnk_04 + v4->mUnk_08 - v4->mUnk_0c * v1->mUnk_30;
    v2->mUnk_2a = data_02111cf0->mUnk_06;
    v2->mUnk_2e = data_02111cf0->mUnk_0a;
    v2->mUnk_30 = v1->mUnk_30;
    v2->mUnk_34 = v1->mUnk_38;
    if (v1->mUnk_38 < 0x10) {
        v1->mUnk_3c = v1->mUnk_3c + 1;
    }
    v5 = data_02111cf0;
    func_0202b464(v1->mUnk_1c, v5->mUnk_04, v5->mUnk_06, (u16) (v5->mUnk_08 - v5->mUnk_0c * v1->mUnk_30), v5->mUnk_0a);
}

// non-matching: size, frame: 24 bytes smaller (0x4f0 vs 0x508); 182 words differ (first +0x4)
void func_0205a8b0(void) {
    s32 v1;
    struct Unk0205a8b0Y *v2;
    s32 v3;
    s32 v4;
    s32 v5;
    s32 v6;
    s32 v7;
    s32 v8;
    s32 v9;
    s32 v10;
    struct Unk021139dc *v11;
    u16 v12;
    s32 v13;
    s16 v14;
    s16 v15;
    s16 v16;
    s32 v17;
    struct Unk021139dc *v18;
    s32 v19;
    struct Unk021139dc *v20;
    struct Unk0205a8b0Z *v21;
    struct Unk0205a8b0Z *v22;
    s32 v23;
    struct Unk0205a8b0Z *v24;
    struct Unk0205a8b0Z *v25;
    struct Unk0205a8b0Z *v26;
    struct Unk0205a8b0Z *v27;
    struct Unk0205a8b0Z *v28;
    struct Unk0205a8b0Z *v29;
    struct Unk021139dc *v30;
    s32 v31;
    struct Unk021139dc *v32;
    struct Unk0205a8b0Z *v33;
    struct Unk0205a8b0Z *v34;
    s32 v35;
    struct Unk0205a8b0Z *v36;
    struct Unk0205a8b0Z *v37;
    struct Unk0205a8b0Z *v38;
    struct Unk0205a8b0Z *v39;
    struct Unk0205a8b0Z *v40;
    struct Unk0205a8b0Z *v41;
    s32 v42;
    struct Unk0205a8b0Z *v43;
    struct Unk0205a8b0Z *v44;
    struct Unk0205a8b0Z *v45;
    struct Unk0205a8b0Z *v46;
    struct Unk0205a8b0Z *v47;
    struct Unk0205a8b0Z *v48;

    v1 = 0;
    v2 = func_0202f368();
    v3 = 0x40;
    v4 = 0x3c;
    v5 = 0x48;
    v6 = 0x44;
    v7 = v1;
    v8 = v1;
    v9 = 0x800;
    do {
        v10 = data_02111cec;
        if (v10 != 4 && v10 != 0xa && v10 != 0xd) {
            if (v2->mUnk_34 < 0x10 || v1 != 1) {
                goto l34;
            }
        } else {
            switch (v1) {
                case 1:
                l34:;
                    v11 = func_0206eab8();
                    v11->mUnk_00 = v11->mUnk_04 * v11->mUnk_00 + v11->mUnk_08;
                    v12 = (u16) (v11->mUnk_00 >> 0x10 >> 0xe);
                    v2->mUnk_1c = func_0202b024(1, &data_02111d5c, v7, v12, 1);
                    v2->mUnk_20 = func_0202b024(1, &data_02111d5c, v8, v12 + 4, 1);
                    v2->mUnk_1c->mUnk_06 = v2->mUnk_24 - 4;
                    v2->mUnk_20->mUnk_06 = v2->mUnk_24 - 4;
                    v2->mUnk_1c->mUnk_0a = 0x3b - v2->mUnk_30;
                    v2->mUnk_20->mUnk_0a = v4;
                    v13 = data_02111cf0->mUnk_0c * v2->mUnk_30;
                    if (v13 <= 8) {
                        v16 = v5;
                        v2->mUnk_1c->mUnk_08 = v16;
                        v2->mUnk_20->mUnk_08 = v16;
                    } else if (v13 <= 0x10) {
                        v14 = v6;
                        v2->mUnk_1c->mUnk_08 = v14;
                        v2->mUnk_20->mUnk_08 = v14;
                    } else {
                        v15 = v3;
                        v2->mUnk_1c->mUnk_08 = v15;
                        v2->mUnk_20->mUnk_08 = v15;
                    }
                    v17 = data_02111cec;
                    if (v17 == 4) {
                        v42 = v2->mUnk_34;
                        if (v42 < 8) {
                            v2->mUnk_1c->mUnk_0e = 0xaaa;
                            v47 = v2->mUnk_1c;
                            v47->mUnk_0c = v47->mUnk_0e;
                            v2->mUnk_20->mUnk_0e = 0xaaa;
                            v48 = v2->mUnk_20;
                            v48->mUnk_0c = v48->mUnk_0e;
                        } else if (v42 < 0x10) {
                            v2->mUnk_1c->mUnk_0e = 0xccc;
                            v43 = v2->mUnk_1c;
                            v43->mUnk_0c = v43->mUnk_0e;
                            v2->mUnk_20->mUnk_0e = 0xccc;
                            v44 = v2->mUnk_20;
                            v44->mUnk_0c = v44->mUnk_0e;
                        } else {
                            v2->mUnk_1c->mUnk_0e = 0x1000;
                            v45 = v2->mUnk_1c;
                            v45->mUnk_0c = v45->mUnk_0e;
                            v2->mUnk_20->mUnk_0e = 0x1000;
                            v46 = v2->mUnk_20;
                            v46->mUnk_0c = v46->mUnk_0e;
                        }
                    } else if (v17 != 0xa && v17 != 0xd) {
                        v18 = func_0206eab8();
                        v18->mUnk_00 = v18->mUnk_04 * v18->mUnk_00 + v18->mUnk_08;
                        v19 = (u16) ((u32) ((v18->mUnk_00 >> 0x10) * 3) >> 0x10) << 2;
                        v20 = func_0206eab8();
                        v20->mUnk_00 = v20->mUnk_04 * v20->mUnk_00 + v20->mUnk_08;
                        v21 = v2->mUnk_1c;
                        if ((u16) (v20->mUnk_00 >> 0x10 >> 0xf) != 0) {
                            v19 *= -1;
                        }
                        v21->mUnk_08 = v21->mUnk_08 + v19;
                        v22 = v2->mUnk_20;
                        v22->mUnk_08 = v22->mUnk_08 + v19;
                        v23 = v2->mUnk_34;
                        if (v23 < 8) {
                            v2->mUnk_1c->mUnk_0e = v9;
                            v28 = v2->mUnk_1c;
                            v28->mUnk_0c = v28->mUnk_0e;
                            v2->mUnk_20->mUnk_0e = v9;
                            v29 = v2->mUnk_20;
                            v29->mUnk_0c = v29->mUnk_0e;
                        } else if (v23 < 0x10) {
                            v2->mUnk_1c->mUnk_0e = 0xaaa;
                            v24 = v2->mUnk_1c;
                            v24->mUnk_0c = v24->mUnk_0e;
                            v2->mUnk_20->mUnk_0e = 0xaaa;
                            v25 = v2->mUnk_20;
                            v25->mUnk_0c = v25->mUnk_0e;
                        } else {
                            v2->mUnk_1c->mUnk_0e = 0x1000;
                            v26 = v2->mUnk_1c;
                            v26->mUnk_0c = v26->mUnk_0e;
                            v2->mUnk_20->mUnk_0e = 0x1000;
                            v27 = v2->mUnk_20;
                            v27->mUnk_0c = v27->mUnk_0e;
                        }
                    } else {
                        v30 = func_0206eab8();
                        v30->mUnk_00 = v30->mUnk_04 * v30->mUnk_00 + v30->mUnk_08;
                        v31 = (u16) ((u32) ((v30->mUnk_00 >> 0x10) * 3) >> 0x10) << 1;
                        v32 = func_0206eab8();
                        v32->mUnk_00 = v32->mUnk_04 * v32->mUnk_00 + v32->mUnk_08;
                        v33 = v2->mUnk_1c;
                        if ((u16) (v32->mUnk_00 >> 0x10 >> 0xf) != 0) {
                            v31 *= -1;
                        }
                        v33->mUnk_08 = v33->mUnk_08 + v31;
                        v34 = v2->mUnk_20;
                        v34->mUnk_08 = v34->mUnk_08 + v31;
                        v35 = v2->mUnk_34;
                        if (v35 < 8) {
                            v2->mUnk_1c->mUnk_0e = 0xaaa;
                            v40 = v2->mUnk_1c;
                            v40->mUnk_0c = v40->mUnk_0e;
                            v2->mUnk_20->mUnk_0e = 0xaaa;
                            v41 = v2->mUnk_20;
                            v41->mUnk_0c = v41->mUnk_0e;
                        } else if (v35 < 0x10) {
                            v2->mUnk_1c->mUnk_0e = 0xccc;
                            v36 = v2->mUnk_1c;
                            v36->mUnk_0c = v36->mUnk_0e;
                            v2->mUnk_20->mUnk_0e = 0xccc;
                            v37 = v2->mUnk_20;
                            v37->mUnk_0c = v37->mUnk_0e;
                        } else {
                            v2->mUnk_1c->mUnk_0e = 0x1000;
                            v38 = v2->mUnk_1c;
                            v38->mUnk_0c = v38->mUnk_0e;
                            v2->mUnk_20->mUnk_0e = 0x1000;
                            v39 = v2->mUnk_20;
                            v39->mUnk_0c = v39->mUnk_0e;
                        }
                    }
                    break;
            }
        }
        v1++;
        v5 += 0x10;
        v6 += 0x14;
        v3 += 0x18;
    } while (v1 < 3);
    v2->mUnk_00 = (s32(*)()) func_0205a6b4;
}
