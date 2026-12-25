#include "code_02078f20.h"
#include "cell_data_unpack.h"
#include "code_020066a0.h"
#include "code_0200c800.h"
#include "code_02078b2c.h"
#include "code_02079b5c.h"
#include "main/code_0201a04c.h"
#include "main/code_0202ae20.h"
#include "main/code_0202dfd8.h"
#include "main/code_0207a3a8.h"
#include "main/code_0207aba8.h"
#include "main/code_0207b7cc.h"

// non-matching: size: 88 bytes smaller (0x490 vs 0x4e8); 122 words differ (first +0x58)
void func_02079674(void *a0) {
    struct Unk0202e848 *v1;
    struct Unk0202e848 *v2;
    struct Unk0202e848B *v3;
    struct Unk02116cd4 *v4;
    s32 v5;
    struct Unk0207bd88T *v6;
    s32 v7;
    s32 v8;
    s32 v9;
    s32 v10;
    struct Unk0207bd88T *v11;
    s32 v12;
    s32 v13;
    s32 v14;
    s32 v15;
    struct Unk0202e848 *v16;
    struct Unk02116cd4 *v17;
    s32 v18;
    struct Unk0207bd88T *v19;
    struct Unk0207bd88T *v20;
    struct Unk0207bd88T *v21;
    s32 v22;
    s32 v23;
    struct Unk0202e848 *v24;
    struct Unk0207bd88T *v25;
    struct Unk0207bd88T *v26;
    struct Unk0207bd88T *v27;
    s32 v28;
    s32 v29;

    v1 = data_0211654c;
    v2 = v1;
    v3 = v1->mUnk_70;
    if ((v1->mUnk_7c & 2) != 0) {
        if (v3->mUnk_14 != 0) {
            v4 = 0;
            v5 = data_02116548 == 0 && data_020c2b10 != 0xfffe;
            if (v5 != 0) {
                if (data_021170d4.mUnk_404 != 0) {
                    v4 = data_021170d8[data_021170d4.mUnk_00];
                    if (!v4) {
                        func_0207a000();
                        v4 = &data_02116cd4[data_021165d4[(u16) data_02116550].mUnk_00];
                        data_021170d8[data_021170d4.mUnk_00] = v4;
                    }
                } else {
                    func_0207a000();
                    v4 = &data_02116cd4[data_021165d4[(u16) data_02116550].mUnk_00];
                }
            }
            if (data_02116548 == 0) {
                v6 = &data_021166d4[data_02116550];
            } else {
                v7 = data_02116550 * 0x18;
                v6 = data_020c2b18;
                v8 = *(s32 *) ((u8 *) data_021166e8 + v7);
                v6->mUnk_10 = *(s32 *) ((u8 *) data_021166e4 + v7);
                v6->mUnk_14 = v8;
            }
            func_0207b974(v6, v4);
            v9 = data_020c2b14;
            v10 = v9 != -1;
            if (v10 != 0) {
                func_0207b59c(a0, v9);
                return;
            }
            func_0207b690(a0);
            return;
        }
        func_0207b96c(v2, data_02116554[data_02116550]);
        if (data_02116548 == 0) {
            v11 = &data_021166d4[data_02116550];
        } else {
            v12 = data_02116550 * 0x18;
            v11 = data_020c2b18;
            v13 = *(s32 *) ((u8 *) data_021166e8 + v12);
            v11->mUnk_10 = *(s32 *) ((u8 *) data_021166e4 + v12);
            v11->mUnk_14 = v13;
        }
        func_0207b98c(v11);
        v14 = data_020c2b14;
        v15 = v14 != -1;
        if (v15 != 0) {
            func_0207b59c(a0, v14);
            return;
        }
        func_0207b690(a0);
        return;
    }
    if (!v3) {
        return;
    }
    do {
        if (v3->mUnk_10 != 0) {
            if (v3->mUnk_14 != 0) {
                v16 = data_0211654c;
                v16->mUnk_74 = v3;
                func_0207b964(v16, v3);
                func_0207b9f4(v16, v3->mUnk_28, v3->mUnk_2c);
                func_0207b7cc(v16);
                v17 = 0;
                v18 = data_02116548 == 0 && data_020c2b10 != 0xfffe;
                if (v18 != 0) {
                    if (data_021170d4.mUnk_404 != 0) {
                        v17 = data_021170d4.mUnk_04[data_021170d4.mUnk_00];
                        if (!v17) {
                            func_0207a000();
                            v17 = &data_02116cd4[data_021165d4[(u16) data_02116550].mUnk_00];
                            data_021170d4.mUnk_04[data_021170d4.mUnk_00] = v17;
                        }
                    } else {
                        func_0207a000();
                        v17 = &data_02116cd4[data_021165d4[(u16) data_02116550].mUnk_00];
                    }
                }
                if (data_02116548 == 0) {
                    v19 = &data_021166d4[data_02116550];
                } else {
                    v20 = &data_021166d4[data_02116550];
                    v19 = data_020c2b18;
                    v21 = v19;
                    v21->mUnk_10 = v20->mUnk_10;
                    v21->mUnk_14 = v20->mUnk_14;
                }
                func_0207b974(v19, v17);
                v22 = data_020c2b14;
                v23 = v22 != -1;
                if (v23 != 0) {
                    func_0207b59c(a0, v22);
                } else {
                    func_0207b690(a0);
                }
                data_0211654c->mUnk_74 = 0;
                func_0207b760();
            } else {
                v24 = data_0211654c;
                v24->mUnk_74 = v3;
                func_0207b964(v24, v3);
                func_0207b7cc(v24);
                func_0207b96c(v2, data_02116554[data_02116550]);
                if (data_02116548 == 0) {
                    v25 = &data_021166d4[data_02116550];
                } else {
                    v26 = &data_021166d4[data_02116550];
                    v25 = data_020c2b18;
                    v27 = v25;
                    v27->mUnk_10 = v26->mUnk_10;
                    v27->mUnk_14 = v26->mUnk_14;
                }
                func_0207b98c(v25);
                v28 = data_020c2b14;
                v29 = v28 != -1;
                if (v29 != 0) {
                    func_0207b59c(a0, v28);
                } else {
                    func_0207b690(a0);
                }
                data_0211654c->mUnk_74 = 0;
                func_0207b760();
            }
        }
        v3 = v3->mUnk_30;
    } while (v3);
}

// non-matching: size: 24 bytes smaller (0x160 vs 0x178); 22 words differ (first +0x28)
void func_020794fc(struct Unk0207754c *a0) {
    void *v1;
    s32 v2;
    s32 v3;
    s32 v4;
    s32 v5;
    struct Unk0207c53c *v6;
    s32 v7;
    s32 v8;
    s32 v9;

    v1 = a0->mUnk_2c;
    if (a0->mUnk_38.mUnk_12 == 0) {
        v2 = a0->mUnk_34;
        v3 = v2 != -1;
        if (v3 != 0) {
            data_020c2b14 = v2;
            func_02079674(v1);
            data_020c2b14 = -1;
            return;
        }
        func_02079674(v1);
        return;
    }
    func_02078f20();
    if ((a0->mUnk_38.mUnk_12 & 8) != 0) {
        v4 = a0->mUnk_38.mUnk_0e;
        v5 = a0->mUnk_38.mUnk_0c;
        if (func_0207b950(data_0211654c) != 0) {
            v5 = -v5;
        }
        if (func_0207b93c(data_0211654c) != 0) {
            v4 = -v4;
        }
        func_02078dc8(v5 << 0xc, v4 << 0xc, 0);
    }
    if ((a0->mUnk_38.mUnk_12 & 4) != 0) {
        v6 = data_0207c53c;
        v7 = a0->mUnk_38.mUnk_10 >> 4 << 1;
        func_02078b4c(v6->mUnk_00[v7], v6->mUnk_00[v7 + 1]);
    }
    if ((a0->mUnk_38.mUnk_12 & 2) != 0) {
        func_02078c70(a0->mUnk_38.mUnk_04, a0->mUnk_38.mUnk_08, 0x1000);
    }
    v8 = a0->mUnk_34;
    v9 = v8 != -1;
    if (v9 != 0) {
        data_020c2b14 = v8;
        func_02079674(v1);
        data_020c2b14 = -1;
    } else {
        func_02079674(v1);
    }
    func_02078ed0(1);
}

void func_02079424(struct Unk0202e848 *a0) {
    s32 v1;
    struct Unk02116cd4 *v2;

    func_0207ba0c(a0);
    v1 = 0;
    a0->mUnk_70 = (struct Unk0202e848B *) v1;
    a0->mUnk_74 = (struct Unk0202e848B *) v1;
    a0->mUnk_78 = (u16 *) v1;
    a0->mUnk_7c = v1;
    a0->mUnk_80 = v1;
    a0->mUnk_84 = v1;
    a0->mUnk_88 = v1;
    a0->mUnk_8a = v1;
    a0->mUnk_8c = v1;
    a0->mUnk_90 = v1;
    a0->mUnk_94 = v1;
    v2 = data_02116cd4;
    data_02116550 = v1;
    data_020c2b10 = 0xfffe;
    do {
        MIi_CpuClearFast(-1, v2->mUnk_10, 0x10);
        v1++;
        v2++;
    } while (v1 < 0x20);
    data_02116540 = 0;
    data_02116544 = 0;
    MIi_CpuClearFast(0, data_021165d4, 0x100);
    data_02116548 = 0;
}

void func_02079414(struct Unk0202e848 *a0, struct Unk0202e848B *a1) {
    a1->mUnk_30 = a0->mUnk_70;
    a0->mUnk_70 = a1;
}

void func_020793b4(struct Unk0202e848B *a0) {
    MIi_CpuClear16(0, a0, 0x48);
    a0->mUnk_10 = 1;
    a0->mUnk_14 = 3;
    a0->mUnk_18 = (s32(*)()) func_02079ec4;
    a0->mUnk_1c = (s32(*)()) func_02079e24;
    a0->mUnk_20 = (s32(*)()) func_02079c14;
    a0->mUnk_24 = (s32(*)()) func_02079b5c;
}

void func_020792e8(struct Unk0202e848 *a0) {
    s32 v1;
    s32 v2;
    struct Unk02116cd4 *v3;

    v1 = 0;
    v2 = data_02116540;
    data_0211654c = a0;
    data_02116550 = v1;
    data_020c2b10 = 0xfffe;
    if (v2 > 0) {
        v3 = data_02116cd4;
        do {
            MIi_CpuClearFast(-1, v3->mUnk_10, 0x10);
            v1++;
            v3++;
        } while (v1 < data_02116540);
    }
    data_02116540 = 0;
    data_02116544 = 0;
    MIi_CpuClearFast(0, data_021165d4, 0x100);
    *(volatile s32 *) 0x4000444 = 0;
    *(volatile s32 *) 0x4000454 = 0;
    func_0207a178();
}

void func_02079268(void) {
    struct Unk0202e848 *v1;
    s32 v2;

    *(volatile s32 *) 0x4000448 = 1;
    v1 = data_0211654c;
    v2 = v1->mUnk_7c;
    if (v2 != 0) {
        if ((v2 & 1) != 0) {
            data_02116548 = 0;
        }
        if ((v2 & 2) != 0) {
            v1->mUnk_74 = 0;
            func_0207b760();
        }
        data_0211654c->mUnk_7c = 0;
    }
    data_0211654c = 0;
}

void func_020791ec(NNSG2dCellDataWithBR *a0) {
    s32 v1;

    if (data_0211654c->mUnk_80 != 0) {
        v1 = func_0207a644();
        func_0207a678(1);
        func_0207a654(data_0211654c->mUnk_80);
        func_02079674(a0);
        func_0207a678(0);
        func_0207a654(v1);
        func_0207a664();
        return;
    }
    func_02079674(a0);
}

void func_02079170(struct Unk0207754c *a0) {
    s32 v1;

    if (data_0211654c->mUnk_80 != 0) {
        v1 = func_0207a644();
        func_0207a678(1);
        func_0207a654(data_0211654c->mUnk_80);
        func_020794fc(a0);
        func_0207a678(0);
        func_0207a654(v1);
        func_0207a664();
        return;
    }
    func_020794fc(a0);
}

// non-matching: size, frame: 24 bytes smaller (0x238 vs 0x250); 121 words differ (first +0x0)
void func_02078f20(void) {
    s32 v1;
    s32 v2;
    u16 v3;
    s32 v4;
    s32 v5;
    s32 v6;
    s32 v7;
    s32 v8;
    s32 v9;
    s32 v10;
    s32 v11;
    s32 v12;
    s32 v13;
    u16 v14;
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

    if ((*(s32 *) ((u8 *) *(s32 *) ((u8 *) &data_0211654c) + 0x7c) & 1) == 0) {
        v1 = *(s32 *) ((u8 *) &data_02116550);
        v2 = v1 + 1;
        v3 = v1;
        v4 = v2 < 0x20;
        if (v4 != 0) {
            if (*(s32 *) ((u8 *) &data_02116548) != 0) {
                v5 = *(s32 *) ((u8 *) &data_02116550);
                v6 = *(s32 *) ((u8 *) data_02116554 + (v5 << 2));
                *(s32 *) ((u8 *) data_021166e4 + v2 * 0x18) = *(s32 *) ((u8 *) data_021166e4 + v5 * 0x18);
                v7 = *(s32 *) ((u8 *) data_021166e8 + v5 * 0x18);
                *(s32 *) ((u8 *) data_02116554 + (v2 << 2)) = v6;
                *(s32 *) ((u8 *) data_021166e8 + v2 * 0x18) = v7;
            } else {
                v8 = *(s32 *) ((u8 *) &data_02116550);
                v9 = v8 * 0x18 + (s32) data_021166d4;
                v10 = v2 * 0x18 + (s32) data_021166d4;
                v11 = *(s32 *) ((u8 *) data_02116554 + (v8 << 2));
                *(struct Unk02078f20Z *) ((u8 *) v10) = *(struct Unk02078f20Z *) ((u8 *) v9);
                v12 = *(s32 *) ((u8 *) v9);
                v13 = *(s32 *) ((u8 *) v9 + 4);
                *(s32 *) ((u8 *) data_02116554 + (v2 << 2)) = v11;
                *(s32 *) ((u8 *) v10) = v12;
                *(s32 *) ((u8 *) v10 + 4) = v13;
                *(struct Unk02078f20Y *) ((u8 *) data_021169d4 + v2 * 0x18) =
                    *(struct Unk02078f20Y *) ((u8 *) data_021169d4 + v8 * 0x18);
            }
            *(s32 *) ((u8 *) &data_02116550) = v2;
        }
        v14 = *(s32 *) ((u8 *) &data_02116550);
        v15 = (v3 << 3) + (s32) data_021165d4;
        v16 = (v14 << 3) + (s32) data_021165d4;
        v17 = *(u16 *) ((u8 *) v15 + 2);
        *(u16 *) ((u8 *) data_021165d4 + (v14 << 3)) = *(u16 *) ((u8 *) data_021165d4 + (v3 << 3));
        *(u16 *) ((u8 *) v16 + 2) = v17;
        v18 = *(u16 *) ((u8 *) v15 + 6);
        *(u16 *) ((u8 *) v16 + 4) = *(u16 *) ((u8 *) v15 + 4);
        *(u16 *) ((u8 *) v16 + 6) = v18;
        v19 = *(u16 *) ((u8 *) data_021165d8 + (v3 << 3));
        if (v19 == 1) {
            *(u16 *) ((u8 *) data_021165d8 + (v14 << 3)) = 2;
        } else {
            *(u16 *) ((u8 *) data_021165d8 + (v14 << 3)) = v19;
        }
        return;
    }
    v20 = *(s32 *) ((u8 *) &data_02116550) + 1;
    v21 = v20 < 0x20;
    if (v21 == 0) {
        return;
    }
    if (*(s32 *) ((u8 *) &data_02116548) != 0) {
        v22 = *(s32 *) ((u8 *) &data_02116550);
        v23 = *(s32 *) ((u8 *) data_02116554 + (v22 << 2));
        *(s32 *) ((u8 *) data_021166e4 + v20 * 0x18) = *(s32 *) ((u8 *) data_021166e4 + v22 * 0x18);
        v24 = *(s32 *) ((u8 *) data_021166e8 + v22 * 0x18);
        *(s32 *) ((u8 *) data_02116554 + (v20 << 2)) = v23;
        *(s32 *) ((u8 *) data_021166e8 + v20 * 0x18) = v24;
    } else {
        v25 = *(s32 *) ((u8 *) &data_02116550);
        v26 = v25 * 0x18 + (s32) data_021166d4;
        v27 = v20 * 0x18 + (s32) data_021166d4;
        v28 = *(s32 *) ((u8 *) data_02116554 + (v25 << 2));
        *(struct Unk02078f20Z *) ((u8 *) v27) = *(struct Unk02078f20Z *) ((u8 *) v26);
        v29 = *(s32 *) ((u8 *) v26 + 4);
        *(s32 *) ((u8 *) v27) = *(s32 *) ((u8 *) v26);
        *(s32 *) ((u8 *) v27 + 4) = v29;
        *(struct Unk02078f20Y *) ((u8 *) data_021169d4 + v20 * 0x18) =
            *(struct Unk02078f20Y *) ((u8 *) data_021169d4 + v25 * 0x18);
        *(s32 *) ((u8 *) data_02116554 + (v20 << 2)) = v28;
    }
    *(s32 *) ((u8 *) &data_02116550) = v20;
}
