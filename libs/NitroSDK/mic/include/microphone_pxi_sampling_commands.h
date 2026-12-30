#pragma once

#include "types.h"

#define RES (mgr->mRenderStateEmitter->mResource->mEmitterSettings)
#define SWAP_BYTES(x, y, sz)                                                                                           \
    do {                                                                                                               \
        size_t k = (sz);                                                                                               \
        char *sy = (y);                                                                                                \
        char *sx = (x);                                                                                                \
        for (; k != 0; k--) {                                                                                          \
            char swapByte = *sx;                                                                                       \
            *sx++ = *sy;                                                                                               \
            *sy++ = swapByte;                                                                                          \
        }                                                                                                              \
    } while (0)
#define XB ((unsigned char *) &x)
#define RAISE_HANDLER_IGNORE ((RaiseHandlerFunc) 1)
#define FORMAT_MAX_LENGTH 0x1fd
#define FORMAT_SPEC_INVALID 0xff
#define FORMAT_FLOAT_DEFAULT_PRECISION 6
#define FORMAT_HEX_FLOAT_DEFAULT_PRECISION 0xd
#define FORMAT_POINTER_DIGITS 8
#define SCAN_SPEC_INVALID 0xff
#define FORMAT_WIDE_MAX_LENGTH 0x1fd
#define FORMAT_WIDE_SPEC_INVALID 0xffff
#define FORMAT_WIDE_FLOAT_DEFAULT_PRECISION 6
#define FORMAT_WIDE_POINTER_DIGITS 8
#define offsetof(type, member) ((size_t) & ((type *) 0)->member)
#define FILE_KIND_NONE 0
#define DOUBLE_EXPONENT_MASK 0x7ff00000
#define DOUBLE_HIGH_MANTISSA_MASK 0xfffff
#define DIGIT_RECORD_MAX_DIGITS 32
#define FP_NAN 1
#define FP_INFINITE 2
#define FP_ZERO 3
#define FP_NORMAL 4
#define FP_SUBNORMAL 5
#define __HI(x) *(1 + (int *) &x)
#define __LO(x) *(int *) &x
#define FILE_MODE_READ 0x1
#define FILE_MODE_WRITE 0x2
#define FILE_BUFFER_MODE_NONE 0
#define FILE_BUFFER_MODE_LINE 1
#define FILE_BUFFER_MODE_FULL 2
#define FILE_KIND_WITH_WRITE_HOOK 2
#define FILE_STATE_IDLE 0
#define FILE_STATE_WRITING 1
#define FILE_STATE_READING 2
#define FILE_STATE_READING_EXTRA_FIRST 3
#define SCAN_OP_READ 0
#define SCAN_OP_UNREAD 1
#define SCAN_OP_AT_END 2
#define SCAN_INT_STATE_READ_SIGN 0x1
#define SCAN_INT_STATE_AFTER_SIGN 0x2
#define SCAN_INT_STATE_CHECK_RADIX_MARK 0x4
#define SCAN_INT_STATE_FIRST_DIGIT 0x8
#define SCAN_INT_STATE_DIGITS 0x10
#define SCAN_INT_STATE_ENDED 0x20
#define SCAN_INT_STATE_FAILED 0x40
#define SCAN_INT_STATES_STOPPED 0x60
#define SCAN_INT_STATES_VALID 0x34
#define SCAN_DOUBLE_STATE_READ_SIGN 0x1
#define SCAN_DOUBLE_STATE_START_NUMBER 0x2
#define SCAN_DOUBLE_STATE_LEADING_ZEROS 0x4
#define SCAN_DOUBLE_STATE_INT_DIGITS 0x8
#define SCAN_DOUBLE_STATE_POINT_FIRST 0x10
#define SCAN_DOUBLE_STATE_FRACTION_DIGITS 0x20
#define SCAN_DOUBLE_STATE_EXPONENT_MARK 0x40
#define SCAN_DOUBLE_STATE_EXPONENT_SIGN 0x80
#define SCAN_DOUBLE_STATE_EXPONENT_FIRST 0x100
#define SCAN_DOUBLE_STATE_EXPONENT_ZEROS 0x200
#define SCAN_DOUBLE_STATE_EXPONENT_DIGITS 0x400
#define SCAN_DOUBLE_STATE_DONE 0x800
#define SCAN_DOUBLE_STATE_FAILED 0x1000
#define SCAN_DOUBLE_STATE_NAN 0x2000
#define SCAN_DOUBLE_STATE_INFINITY 0x4000
#define SCAN_DOUBLE_STATE_HEX 0x8000
#define SCAN_DOUBLE_STATES_STOPPED 0x1800
#define SCAN_DOUBLE_STATES_VALID_END 0xe2c
#define SCAN_HEX_STATE_START 0x1
#define SCAN_HEX_STATE_LEADING_ZEROS 0x2
#define SCAN_HEX_STATE_INT_DIGITS 0x4
#define SCAN_HEX_STATE_FRACTION_DIGITS 0x8
#define SCAN_HEX_STATE_EXPONENT_MARK 0x10
#define SCAN_HEX_STATE_EXPONENT_SIGN 0x20
#define SCAN_HEX_STATE_EXPONENT_FIRST 0x40
#define SCAN_HEX_STATE_EXPONENT_ZEROS 0x80
#define SCAN_HEX_STATE_EXPONENT_DIGITS 0x100
#define SCAN_HEX_STATES_VALID_END 0x18e
#define SCAN_DOUBLE_MAX_DIGITS 20
#define IMAGE_BLOCK_TAG 0x31474d49
#define WIDTH_BLOCK_TAG 0x31444957
#define CODE_MAP_BLOCK_TAG 0x31504d43

typedef struct MICWork {
    /* 00 */ vu32 mLock;
    /* 04 */ void (*mCallback)(u32, u32);
    /* 08 */ u32 mCallbackArg;
    /* 0c */ u32 mCommonResult;
    /* 10 */ void (*mFull)(u32, u32);
    /* 14 */ u32 mFullArg;
    /* 18 */ u16 *mDstBuf;
} MICWork;

void MicGetResultCallback(u32 result, u32 arg);
BOOL MicStopAutoSampling(void);
BOOL MicStartAutoSampling(void *buf, u32 size, u32 span, u8 flags);

extern MICWork micWork;
