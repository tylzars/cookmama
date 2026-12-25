#include "main/code_0201c078.h"
#include "main/code_02000b44.h"
#include "main/code_020187d8.h"
#include "main/code_020194b8.h"
#include "main/code_0201a04c.h"
#include "main/code_0201aac4.h"
#include "main/code_0201b118.h"
#include "main/code_0201b204.h"
#include "main/code_0201be28.h"
#include "main/code_0202bb04.h"
#include "main/code_0202c648.h"
#include "main/code_0202d308.h"
#include "main/code_0202ec14.h"
#include "main/code_0206e6a4.h"

// non-matching: size, frame: 116 bytes smaller (0x5a4 vs 0x618); 208 words differ (first +0x0)
void func_0201c078(void) {
    struct Unk0201be28Y *v1;
    s32 v2;
    s32 v3;
    s32 v4;
    s32 v5;
    s32 v6;
    s32 v7;
    s32 v8;
    s32 v9;
    s32 v10;
    s32 v11;
    s32 v12;
    struct Unk0210bc6c *v13;

    func_0206e764();
    v1 = func_0202f368();
    v2 = *(s32 *) ((u8 *) v1 + 0x20);
    v3 = (s32) func_020197fc();
    if (v2 <= 0x56) {
        if (v2 < 0x56) {
            if (v2 <= 0xa) {
                switch (v2) {
                    case 0:
                        *(u16 *) ((u8 *) v3 + 0x1a) = 0;
                        func_0201be28(v1);
                        func_0201b96c(0);
                        *(s32 *) ((u8 *) &data_020d34ac) = 1;
                        func_0202f564((s32(*)()) func_0201a7bc, 0x10);
                        func_0202f564((s32(*)()) func_0201a50c, 0x10);
                        (*(s32 *) ((u8 *) v1 + 0x20))++;
                        break;
                    case 1:
                        if (func_0202cab4() != 0) {
                            return;
                        }
                        if (func_0202bdcc((struct Unk0210bc6c *) (*(s32 *) ((u8 *) v1 + 0x44))) < 9) {
                            return;
                        }
                        func_0202bea8((struct Unk0210bc6c *) (*(s32 *) ((u8 *) v1 + 0x48)), 0x3000);
                        *(u16 *) ((u8 *) *(s32 *) ((u8 *) v1 + 0x48) + 0x1a) = 0x1f;
                        func_0201b174();
                        (*(s32 *) ((u8 *) v1 + 0x20))++;
                        break;
                    case 2:
                        if (*(s32 *) ((u8 *) *(s32 *) ((u8 *) v3 + 0x24) + (*(s16 *) ((u8 *) v3 + 0x20) << 2) + 0x18) <
                            0x129) {
                            func_0202bea8((struct Unk0210bc6c *) (*(s32 *) ((u8 *) v1 + 0x2c)), 0x2000);
                            func_0202bea8((struct Unk0210bc6c *) (*(s32 *) ((u8 *) v1 + 0x30)), 0x2000);
                            func_0202ec14(5);
                        }
                        (*(s32 *) ((u8 *) v1 + 0x20))++;
                        break;
                    case 3:
                        if (*(s16 *) ((u8 *) v3 + 0x16) == 1) {
                            if (*(s32 *) ((u8 *) *(s32 *) ((u8 *) v3 + 0x24) + (*(s16 *) ((u8 *) v3 + 0x20) << 2) +
                                          0x18) <= 0x129) {
                                *(s32 *) ((u8 *) v1 + 0x20) = 4;
                                return;
                            }
                            func_0202f564((s32(*)()) func_0201aac4, 0x10);
                            *(s32 *) ((u8 *) v1 + 0x20) = 5;
                            return;
                        }
                        *(s32 *) ((u8 *) v1 + 0x20) = 4;
                        break;
                    case 4:
                        if (func_0202bdcc((struct Unk0210bc6c *) (*(s32 *) ((u8 *) v1 + 0x2c))) < 3) {
                            return;
                        }
                        func_0201b118();
                        if (*(s16 *) ((u8 *) v3 + 0x16) == 2) {
                            func_0201bdf0();
                        }
                        *(s32 *) ((u8 *) &data_020d34b0) = 0;
                        *(s32 *) ((u8 *) v1 + 0x20) = 0xa;
                        break;
                    case 5:
                        v4 = *(s32 *) ((u8 *) &data_020d34a8);
                        if (v4 == -1) {
                            return;
                        }
                        v5 = *(s32 *) ((u8 *) v3 + 0x2c);
                        if (v4 != *(u8 *) ((u8 *) v5) - 1) {
                            *(s32 *) ((u8 *) v3) = *(u8 *) ((u8 *) v5 + v4 * 0x18 + 8);
                            *(s32 *) ((u8 *) v3 + 0x24) = (s32) func_02019758(*(s32 *) ((u8 *) v3));
                            *(u16 *) ((u8 *) v3 + 0x20) = *(u8 *) ((u8 *) (*(s32 *) ((u8 *) &data_020d34a8) * 0x18) +
                                                                   *(s32 *) ((u8 *) v3 + 0x2c) + 9);
                            v6 = *(s16 *) ((u8 *) v3 + 0x38);
                            while (v6 < 0x28) {
                                v7 = v3 + (v6 << 3);
                                v6++;
                                *(s32 *) ((u8 *) v7 + 0x3c) = 0;
                            }
                            v8 = 0;
                            *(u16 *) ((u8 *) v3 + 0x3a) = *(s16 *) ((u8 *) v3 + 0x38);
                            v9 = *(s16 *) ((u8 *) v3 + 0x20);
                            v10 = *(s32 *) ((u8 *) v3 + 0x24);
                            v11 = *(s32 *) ((u8 *) v10 + (v9 << 2) + 0x18);
                            if (v11 != 0) {
                                v12 = v3 + 0x3a;
                                do {
                                    if (v11 < 0x128) {
                                        *(s32 *) ((u8 *) v3 + (*(s16 *) ((u8 *) v3 + 0x38) + v8 << 3) + 0x3c) =
                                            *(s32 *) ((u8 *) v10 + (v9 << 2) + 0x18);
                                        v8++;
                                        *(u16 *) ((u8 *) v12) = *(s16 *) ((u8 *) v12) + 1;
                                    }
                                    v10 = *(s32 *) ((u8 *) v3 + 0x24);
                                    v9++;
                                    v11 = *(s32 *) ((u8 *) v10 + (v9 << 2) + 0x18);
                                } while (v11 != 0);
                            }
                            func_02019bc8();
                            *(s32 *) ((u8 *) &data_020d34bc) = 1;
                            *(s32 *) ((u8 *) v1 + 0x20) = 0x58;
                            *(s32 *) ((u8 *) v1 + 0x1c) = 0;
                            *(s32 *) ((u8 *) &data_020d34ac) = 2;
                        } else {
                            *(u16 *) ((u8 *) v3 + 0x20) = *(s16 *) ((u8 *) v3 + 0x20) + 1;
                            *(s32 *) ((u8 *) v1 + 0x1c) = 0xa;
                            *(s32 *) ((u8 *) v1 + 0x20) = 0x42;
                            *(s32 *) ((u8 *) &data_020d34ac) = 3;
                        }
                        *(s32 *) ((u8 *) &data_020d34a8) = 0;
                        break;
                    case 0xa:
                        if (*(s32 *) ((u8 *) v1 + 0x1c) == 0) {
                            func_0202ec14(0x15);
                        }
                        (*(s32 *) ((u8 *) v1 + 0x1c))++;
                        if (*(s32 *) ((u8 *) &data_020d34b0) != 1) {
                            return;
                        }
                        func_0202be24(3, (struct Unk0210bc6c *) (*(s32 *) ((u8 *) v1 + 0x2c)));
                        func_0202be24(3, (struct Unk0210bc6c *) (*(s32 *) ((u8 *) v1 + 0x30)));
                        func_0202bea8((struct Unk0210bc6c *) (*(s32 *) ((u8 *) v1 + 0x2c)), 0x2000);
                        func_0202bea8((struct Unk0210bc6c *) (*(s32 *) ((u8 *) v1 + 0x30)), 0x2000);
                        func_0202ec14(0x16);
                        *(s32 *) ((u8 *) &data_020d34ac) = 0;
                        *(s32 *) ((u8 *) v1 + 0x1c) = 0;
                        *(s32 *) ((u8 *) v1 + 0x20) = 0x63;
                        break;
                    case 6:
                    case 7:
                    case 8:
                    case 9:
                    default:
                        break;
                }
            } else {
                if (v2 != 0x42) {
                    return;
                }
                (*(s32 *) ((u8 *) v1 + 0x1c))--;
                if (*(s32 *) ((u8 *) v1 + 0x1c) >= 0) {
                    return;
                }
                func_0202ec14(5);
                func_0202bea8((struct Unk0210bc6c *) (*(s32 *) ((u8 *) v1 + 0x2c)), 0x2000);
                func_0202bea8((struct Unk0210bc6c *) (*(s32 *) ((u8 *) v1 + 0x30)), 0x2000);
                *(s32 *) ((u8 *) v1 + 0x20) = 4;
            }
        } else {
            if (func_0202bdf4((struct Unk0210bc6c *) (*(s32 *) ((u8 *) v1 + 0x3c))) != 1) {
                return;
            }
            func_0201b174();
            func_0202ec14(5);
            func_0202bea8((struct Unk0210bc6c *) (*(s32 *) ((u8 *) v1 + 0x2c)), 0x2000);
            func_0202bea8((struct Unk0210bc6c *) (*(s32 *) ((u8 *) v1 + 0x30)), 0x2000);
            *(s32 *) ((u8 *) v1 + 0x20) = 3;
        }
    } else {
        if (v2 <= 0x58) {
            if (v2 < 0x58) {
                if (v2 != 0x57) {
                    return;
                }
                if (func_0202bdf4((struct Unk0210bc6c *) (*(s32 *) ((u8 *) v1 + 0x3c))) != 1) {
                    return;
                }
                v13 = (struct Unk0210bc6c *) (*(s32 *) ((u8 *) v1 + 0x3c));
                func_0202bfe4(v13, *(u16 *) ((u8 *) v13 + 0x18));
                func_0202bea8((struct Unk0210bc6c *) (*(s32 *) ((u8 *) v1 + 0x3c)), 0x4000);
                (*(s32 *) ((u8 *) v1 + 0x20))--;
                return;
            }
            func_0201b96c(*(s16 *) ((u8 *) v3 + 0x38));
            *(s32 *) ((u8 *) &data_020d34bc) = 0;
            func_0202be24(3, (struct Unk0210bc6c *) (*(s32 *) ((u8 *) v1 + 0x3c)));
            func_0202bea8((struct Unk0210bc6c *) (*(s32 *) ((u8 *) v1 + 0x3c)), 0x4000);
            func_0202dd68(4);
            (*(s32 *) ((u8 *) v1 + 0x20))--;
            return;
        }
        if (v2 != 0x63) {
            return;
        }
        if (func_0202bdcc((struct Unk0210bc6c *) (*(s32 *) ((u8 *) v1 + 0x2c))) == 6 &&
            *(s32 *) ((u8 *) v1 + 0x1c) == 0) {
            func_0202ec14(6);
            *(s32 *) ((u8 *) v1 + 0x1c) = 1;
        }
        if (func_0202bdf4((struct Unk0210bc6c *) (*(s32 *) ((u8 *) v1 + 0x2c))) == 1) {
            *(s32 *) ((u8 *) &data_020d34b0) = 2;
            if (*(s32 *) ((u8 *) v1 + 0x24) != 0 && ((*(s32 *) ((u8 *) v1 + 0x1c))++) > 0x18) {
                *(s32 *) ((u8 *) &data_020d34b8) = *(s32 *) ((u8 *) v1 + 0x24);
                *(s32 *) ((u8 *) v1 + 0x24) = 0;
            }
        }
        if (func_0202bdcc((struct Unk0210bc6c *) (*(s32 *) ((u8 *) v1 + 0x2c))) != 5) {
            return;
        }
        func_0202dd68(3);
    }
}
