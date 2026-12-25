#include "main/code_02053a78.h"
#include "main/code_0201a04c.h"
#include "main/code_02020c84.h"
#include "main/code_0202a2a0.h"
#include "main/code_0202ae20.h"
#include "main/code_0202bb04.h"
#include "main/code_0202dfd8.h"
#include "main/code_0202ec14.h"
#include "main/code_02036f34.h"
#include "main/code_02053080.h"
#include "main/code_0206ce88.h"
#include "main/code_0206e6a4.h"

void func_02053a78(void) {
    struct Unk020537e8Y *v1;
    struct Unk0211399c *v2;
    s16 v3;
    s32 v4;
    s32 v5;
    s32 v6;
    s32 v7;
    s32 v8;
    s32 v9;

    v1 = func_0202f368();
    v2 = func_0206e770();
    v7 = 1;
    if (data_02110ff0 == 0xc && v1->mUnk_34 == 0 && func_0202acbc(data_02110ffc.mUnk_b0, 0) != 0 && v1->mUnk_3a < 4) {
        v1->mUnk_34 = 1;
        v1->mUnk_24 = v1->mUnk_3a;
        data_021110bc[v1->mUnk_3a].mUnk_00->mUnk_06 = v2->mUnk_00;
        data_021110bc[v1->mUnk_3a].mUnk_00->mUnk_08 = v2->mUnk_02;
        data_021110bc[v1->mUnk_3a].mUnk_00->mUnk_0a = 0;
        func_0202ec14(0xb);
        v1->mUnk_3a++;
        if (v1->mUnk_3a < 4) {
            func_0202c03c(data_02110ffc.mUnk_bc, 4 - v1->mUnk_3a);
        } else {
            func_0202b1a0((struct Unk0206dd7c **) &data_02110ffc.mUnk_bc);
        }
    }
    for (v3 = 0; v3 < v1->mUnk_2a; v3++) {
        if (data_021110bc[v3].mUnk_08 == 0) {
            if (v1->mUnk_34 == 0) {
                if (func_0202acbc(data_021110bc[v3].mUnk_00, 0) != 0) {
                    v1->mUnk_34 = 1;
                    v1->mUnk_24 = v3;
                    data_021110bc[v3].mUnk_00->mUnk_0a = 0;
                    func_0202ec14(0xb);
                }
            } else if (v1->mUnk_24 == v3) {
                if (v2->mUnk_04 == 1) {
                    data_021110bc[v3].mUnk_00->mUnk_06 = v2->mUnk_00;
                    data_021110bc[v3].mUnk_00->mUnk_08 = v2->mUnk_02;
                } else {
                    v1->mUnk_24 = -1;
                    func_0202ec14(0x19);
                    if (data_021110bc[v3].mUnk_00->mUnk_06 >= 0xb5 && data_021110bc[v3].mUnk_00->mUnk_06 <= 0xed &&
                        data_021110bc[v3].mUnk_00->mUnk_08 < 0x32) {
                        data_021110bc[v3].mUnk_00->mUnk_0a = 0x15;
                        data_021110bc[v3].mUnk_04 = 0;
                        data_021110bc[v3].mUnk_08 = 1;
                        if (v1->mUnk_32 == 0) {
                            func_0202ebc4(0x47);
                            func_0202ec14(0x46);
                        }
                        v1->mUnk_32++;
                    } else {
                        data_021110bc[v3].mUnk_08 = 8;
                        v1->mUnk_2c++;
                    }
                    v1->mUnk_34 = 0;
                }
            }
        } else if (data_021110bc[v3].mUnk_08 == 1) {
            if (data_021110bc[v3].mUnk_00->mUnk_08 == 0x4f) {
                data_02110ffc.mUnk_00[v3]->mUnk_06 = data_021110bc[v3].mUnk_00->mUnk_06;
            }
            if (data_021110bc[v3].mUnk_00->mUnk_08 < 0x32) {
                data_021110bc[v3].mUnk_00->mUnk_08 += 5;
            }
            if (data_021110bc[v3].mUnk_00->mUnk_08 < 0x50) {
                data_021110bc[v3].mUnk_00->mUnk_08++;
            } else {
                data_021110bc[v3].mUnk_04++;
            }
            if (data_021110bc[v3].mUnk_00->mUnk_08 >= 0x32 && data_021110bc[v3].mUnk_10 == 0) {
                func_0202bfe4(data_021110bc[v3].mUnk_00, data_021110bc[v3].mUnk_0c);
                func_0202bfe4(data_02110ffc.mUnk_9c, 0);
                func_0202b014(data_02110ffc.mUnk_9c, 0xcd, 0x3c, (s16) (data_021110bc[v3].mUnk_00->mUnk_0a + 1));
                data_021110bc[v3].mUnk_10 = 1;
            }
            if (data_021110bc[v3].mUnk_04 >= data_020bb704[data_02110ff0].mUnk_08[data_021110bc[v3].mUnk_0c] * 2 &&
                v1->mUnk_30 < 2) {
                if ((v1->mUnk_38 & 1) == 0) {
                    data_021110bc[v3].mUnk_14 = 1;
                } else {
                    data_021110bc[v3].mUnk_14 = 2;
                }
                v4 = data_021110bc[v3].mUnk_00->mUnk_06;
                v5 = data_021110bc[v3].mUnk_00->mUnk_08;
                v6 = data_021110bc[v3].mUnk_00->mUnk_0a;
                func_0202b1a0((struct Unk0206dd7c **) &data_021110bc[v3].mUnk_00);
                data_021110bc[v3].mUnk_00 = func_0202b024(1, &data_02111214, data_021110bc[v3].mUnk_0c * 9 + 5, -1, 0);
                func_0202b014(data_021110bc[v3].mUnk_00, v4, v5, v6);
                data_021110bc[v3].mUnk_08 = 2;
                data_02110ffc.mUnk_00[v3]->mUnk_06 = -0x28;
                if (data_021110bc[v3].mUnk_14 == 1) {
                    data_021110bc[v3].mUnk_00->mUnk_0a = 0x15;
                } else {
                    data_021110bc[v3].mUnk_00->mUnk_0a = 0x13;
                }
                v1->mUnk_38 |= data_021110bc[v3].mUnk_14;
                v1->mUnk_30++;
            }
        } else if (data_021110bc[v3].mUnk_08 == 2) {
            v8 = data_021110bc[v3].mUnk_14 == 1 ? 0x23 : 0x32;
            if (data_021110bc[v3].mUnk_00->mUnk_08 > v8) {
                data_021110bc[v3].mUnk_00->mUnk_08--;
            } else {
                data_021110bc[v3].mUnk_04 = 0;
                data_021110bc[v3].mUnk_08 = 0x10;
                func_0202b014(data_02110ffc.mUnk_00[v3], data_021110bc[v3].mUnk_00->mUnk_06,
                              data_021110bc[v3].mUnk_00->mUnk_08, (s16) (data_021110bc[v3].mUnk_00->mUnk_0a - 1));
                func_0202bfe4(data_02110ffc.mUnk_00[v3], 5);
                v1->mUnk_28++;
            }
        } else if (data_021110bc[v3].mUnk_08 == 0x10) {
            if (v1->mUnk_24 != v3) {
                data_021110bc[v3].mUnk_04++;
                if (data_021110bc[v3].mUnk_04 == data_020bb704[data_02110ff0].mUnk_08[data_021110bc[v3].mUnk_0c]) {
                    func_0202c03c(data_021110bc[v3].mUnk_00, data_021110bc[v3].mUnk_0c * 9 + 6);
                } else if (data_021110bc[v3].mUnk_04 ==
                           data_020bb704[data_02110ff0].mUnk_08[data_021110bc[v3].mUnk_0c] * 2) {
                    func_0202c03c(data_021110bc[v3].mUnk_00, data_021110bc[v3].mUnk_0c * 9 + 7);
                } else if (data_021110bc[v3].mUnk_04 ==
                           data_020bb704[data_02110ff0].mUnk_08[data_021110bc[v3].mUnk_0c] * 3) {
                    func_0202b1a0((struct Unk0206dd7c **) &data_02110ffc.mUnk_00[v3]);
                    data_021110bc[v3].mUnk_08 = 8;
                    data_021110bc[v3].mUnk_08 |= 0x20;
                    data_021110bc[v3].mUnk_08 |= 0x80;
                    func_0202bfe4(data_021110bc[v3].mUnk_00, data_021110bc[v3].mUnk_0c + 0x10);
                    v1->mUnk_2c++;
                    v1->mUnk_30--;
                    v1->mUnk_38 &= data_021110bc[v3].mUnk_14 ^ 0xffff;
                    v1->mUnk_32--;
                    if (v1->mUnk_32 == 0) {
                        func_0202ebc4(0x46);
                        func_0202ec14(0x47);
                    }
                    func_0202ec14(0x1b);
                    break;
                }
                if (v1->mUnk_34 == 0 && func_0202acbc(data_021110bc[v3].mUnk_00, 0) != 0) {
                    func_0202b1a0((struct Unk0206dd7c **) &data_02110ffc.mUnk_00[v3]);
                    data_021110bc[v3].mUnk_04 += data_020bb704[data_02110ff0].mUnk_08[data_021110bc[v3].mUnk_0c];
                    data_021110bc[v3].mUnk_0e =
                        data_021110bc[v3].mUnk_04 / data_020bb704[data_02110ff0].mUnk_08[data_021110bc[v3].mUnk_0c];
                    v1->mUnk_34 = 1;
                    v1->mUnk_24 = v3;
                    v1->mUnk_30--;
                    data_021110bc[v3].mUnk_00->mUnk_0a = 0;
                    v1->mUnk_38 &= data_021110bc[v3].mUnk_14 ^ 0xffff;
                    v1->mUnk_32--;
                    func_0202ec14(0xb);
                    if (v1->mUnk_32 == 0) {
                        func_0202ebc4(0x46);
                        func_0202ec14(0x47);
                    }
                }
            } else if (v1->mUnk_24 == v3) {
                if (v2->mUnk_04 == 1) {
                    data_021110bc[v3].mUnk_00->mUnk_06 = v2->mUnk_00;
                    data_021110bc[v3].mUnk_00->mUnk_08 = v2->mUnk_02;
                } else {
                    v1->mUnk_24 = -1;
                    v1->mUnk_34 = 0;
                    data_021110bc[v3].mUnk_08 = 0x200;
                    if (!(data_02110ff4.mUnk_00 <= data_021110bc[v3].mUnk_00->mUnk_06 &&
                          data_021110bc[v3].mUnk_00->mUnk_06 <= data_02110ff4.mUnk_04 &&
                          data_02110ff4.mUnk_02 <= data_021110bc[v3].mUnk_00->mUnk_08 &&
                          data_021110bc[v3].mUnk_00->mUnk_08 <= data_02110ff4.mUnk_06)) {
                        func_0202ec14(0x19);
                    }
                }
            }
        } else if (data_021110bc[v3].mUnk_08 == 0x200) {
            if (data_02110ff4.mUnk_00 <= data_021110bc[v3].mUnk_00->mUnk_06 &&
                data_021110bc[v3].mUnk_00->mUnk_06 <= data_02110ff4.mUnk_04 &&
                data_02110ff4.mUnk_02 <= data_021110bc[v3].mUnk_00->mUnk_08 &&
                data_021110bc[v3].mUnk_00->mUnk_08 <= data_02110ff4.mUnk_06) {
                data_021110bc[v3].mUnk_08 = 4;
                data_021110bc[v3].mUnk_00->mUnk_0a = 0x15 - v1->mUnk_2e;
                if ((v1->mUnk_3c & 0x100) == 0) {
                    data_02110ffc.mUnk_a8 = func_0202b024(1, &data_021112e4, 2, -1, 1);
                    func_0202b014(data_02110ffc.mUnk_a8, 0x32, 0x78, 0x18);
                    v1->mUnk_3c |= 0x100;
                }
                if (data_021110bc[v3].mUnk_0e == 2) {
                    func_0206ce88();
                }
                v1->mUnk_2e++;
                v1->mUnk_2c++;
            } else if (data_021110bc[v3].mUnk_00->mUnk_08 < 0x8c) {
                data_021110bc[v3].mUnk_00->mUnk_08 += 5;
            } else {
                data_021110bc[v3].mUnk_08 = 8;
                v1->mUnk_2c++;
            }
        } else if (data_021110bc[v3].mUnk_08 != 4 && (data_021110bc[v3].mUnk_08 & 8) != 0) {
            if ((data_021110bc[v3].mUnk_08 & 0x80) != 0) {
                if ((data_021110bc[v3].mUnk_08 & 0x40) == 0) {
                    data_021110bc[v3].mUnk_00->mUnk_08++;
                    if (data_021110bc[v3].mUnk_00->mUnk_08 >= 0x50) {
                        data_021110bc[v3].mUnk_08 |= 0x40;
                    }
                }
            } else if ((data_021110bc[v3].mUnk_08 & 0x20) == 0) {
                data_021110bc[v3].mUnk_00->mUnk_08 += 5;
                if (data_021110bc[v3].mUnk_00->mUnk_08 >= 0x8c) {
                    func_0202bfe4(data_021110bc[v3].mUnk_00,
                                  data_021110bc[v3].mUnk_0c * 4 + 6 +
                                      data_021110bc[v3].mUnk_04 /
                                          data_020bb704[data_02110ff0].mUnk_08[data_021110bc[v3].mUnk_0c]);
                    data_021110bc[v3].mUnk_00->mUnk_0a = 1;
                    data_02110ffc.mUnk_00[v3 + 0x19] = func_0202b024(1, &data_02111214, -1, 0xf, 0);
                    func_0202b014(data_02110ffc.mUnk_00[v3 + 0x19], data_021110bc[v3].mUnk_00->mUnk_06,
                                  data_021110bc[v3].mUnk_00->mUnk_08, (s16) (data_021110bc[v3].mUnk_00->mUnk_0a + 1));
                    data_02110ffc.mUnk_00[v3 + 0xf] = func_0202b024(1, &data_02111214, -1, 0xe, 0);
                    func_0202b014(data_02110ffc.mUnk_00[v3 + 0xf], data_021110bc[v3].mUnk_00->mUnk_06,
                                  data_021110bc[v3].mUnk_00->mUnk_08, data_021110bc[v3].mUnk_00->mUnk_0a);
                    data_021110bc[v3].mUnk_08 |= 0x20;
                }
            } else if ((data_021110bc[v3].mUnk_08 & 0x40) == 0 && func_0202bdf4(data_021110bc[v3].mUnk_00) != 0) {
                func_0202b1a0((struct Unk0206dd7c **) &data_021110bc[v3].mUnk_00);
                func_0202b1a0((struct Unk0206dd7c **) &data_02110ffc.mUnk_00[v3 + 0x19]);
                func_0202b1a0((struct Unk0206dd7c **) &data_02110ffc.mUnk_00[v3 + 0xf]);
                data_021110bc[v3].mUnk_08 |= 0x40;
            }
        }
    }
    if ((v1->mUnk_3c & 0x100) != 0) {
        data_02110ffc.mUnk_a8->mUnk_0c += 0x46;
        data_02110ffc.mUnk_a8->mUnk_0e += 0x32;
        if (data_02110ffc.mUnk_a8->mUnk_0c >= 0x1fa0) {
            v1->mUnk_3c &= 0xfeff;
        }
    }
    if (v1->mUnk_2c < v1->mUnk_2a) {
        return;
    }
    if (v1->mUnk_2e >= v1->mUnk_2a) {
        for (v3 = 0; v3 < v1->mUnk_2a; v3++) {
            if (data_021110bc[v3].mUnk_0e != 2) {
                v7 = 0;
            }
        }
        if (v7 == 1) {
            v9 = 0;
        } else {
            v9 = 1;
        }
    } else if (v1->mUnk_2a >= 2 && v1->mUnk_2e >= v1->mUnk_2a / 2) {
        v9 = 1;
    } else {
        v9 = 2;
    }
    func_0203773c(v9);
    v1->mUnk_00 = (s32(*)()) func_020537e8;
}
