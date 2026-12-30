#pragma once

#include "types.h"
#include "thread_scheduler.h"

// Bits of FSArchive.mFlag.
enum {
    ARCHIVE_FLAG_LOADED = 0x2,
    ARCHIVE_FLAG_TABLES_IN_MEMORY = 0x4,
    ARCHIVE_FLAG_SUSPENDED = 0x8,
    ARCHIVE_FLAG_RUNNING = 0x10,
    ARCHIVE_FLAG_CANCEL_PENDING = 0x20,
    ARCHIVE_FLAG_SUSPEND_REQUESTED = 0x40,
    ARCHIVE_FLAG_UNLOADING = 0x80,
    ARCHIVE_FLAG_ASYNC_COMMAND = 0x100,
    ARCHIVE_FLAG_SYNC_COMMAND = 0x200,
};

// Bits of FSArchive.mProcFlag: the commands mProc also wants to see.
enum {
    ARCHIVE_PROC_START_RUN = 0x200,
    ARCHIVE_PROC_STOP_RUN = 0x400,
};

// FSArchive.mName packs up to three characters; a directory word keeps the id of its parent in the low 12 bits.
#define ARCHIVE_NAME_SINGLE_CHAR_MAX 0xff
#define ARCHIVE_NAME_DOUBLE_CHAR_MAX 0xff00
#define FILE_DIR_ID_MASK 0xfff

typedef struct FSArchive FSArchive;

typedef struct FSFileID {
    /* 00 */ FSArchive *mArc;
    /* 04 */ u32 mFileId;
} FSFileID;

// A 12-byte area that FSFile.mProp, FSFile.mArg and the lookups through FSFile.mResult read in a different layout for
// each command: h directory position, d file id, e directory entry, b path buffer, w three words, p pointer and two
// sizes or positions.
typedef union FileCommandData {
    struct {
        /* 00 */ u32 mUnk_00;
        /* 04 */ u32 mUnk_04;
        /* 08 */ u32 mUnk_08;
    } w;
    struct {
        /* 00 */ FSFileID mId;
        /* 08 */ u32 mUnk_08;
    } d;
    struct {
        /* 00 */ FSArchive *mArc;
        /* 04 */ u16 mOwnId;
        /* 06 */ u16 mIndex;
        /* 08 */ u32 mPos;
    } h;
    struct {
        /* 00 */ struct FSDirEntry *mEntry;
        /* 04 */ u32 mSkipString;
        /* 08 */ u32 mUnk_08;
    } e;
    struct {
        /* 00 */ u8 *mBuf;
        /* 04 */ u32 mBufLen;
        /* 08 */ u16 mTotalLen;
        /* 0a */ u16 mDirId;
    } b;
    struct {
        /* 00 */ void *mUnk_00;
        /* 04 */ s32 mUnk_04;
        /* 08 */ s32 mUnk_08;
    } p;
} FileCommandData;

struct FSDirEntry {
    /* 00 */ FileCommandData mUnk_00;
    /* 0c */ u32 mIsDirectory;
    /* 10 */ u32 mNameLength;
    /* 14 */ u8 mName[0x80];
};

typedef u32 OSIntrMode;

typedef struct FSFile FSFile;

typedef int FSResult;

typedef int FSCommandType;

typedef FSResult (*FS_ARCHIVE_READ_FUNC)(FSArchive *archive, void *dst, u32 src, u32 len);

typedef FSResult (*FS_ARCHIVE_WRITE_FUNC)(FSArchive *archive, const void *src, u32 dst, u32 len);

typedef FSResult (*FS_ARCHIVE_PROC_FUNC)(FSFile *file, FSCommandType command);

typedef struct FSFileLink {
    /* 00 */ FSFile *mPrev;
    /* 04 */ FSFile *mNext;
} FSFileLink;

// A file system file or directory: its link, archive, status, command, error, thread queue, the locations mProp and
// mArg, the position or parent id, the path, a directory flag and the result pointer.
struct FSFile {
    /* 00 */ FSFileLink mLink;
    /* 08 */ FSArchive *mArc;
    /* 0c */ volatile u32 mStat;
    /* 10 */ u32 mCommand;
    /* 14 */ FSResult mError;
    /* 18 */ OSThreadQueue mQueue;
    /* 20 */ FileCommandData mProp;
    union {
        /* 2c */ u32 mPosition;
        /* 2c */ u32 mParentId;
    };
    /* 30 */ FileCommandData mArg;
    /* 3c */ const u8 *mPath;
    /* 40 */ u32 mFindDirectory;
    /* 44 */ FileCommandData *mResult;
};

// A file system archive: its name, links to other archives, two thread queues, flags, file list, base address, FAT and
// FNT offsets and sizes with their backups, load memory, access functions and mProcFlag.
struct FSArchive {
    /* 00 */ u32 mName;
    /* 04 */ FSArchive *mNext;
    /* 08 */ FSArchive *mPrev;
    /* 0c */ OSThreadQueue mSyncQ;
    /* 14 */ OSThreadQueue mStatQ;
    /* 1c */ volatile u32 mFlag;
    /* 20 */ FSFileLink mList;
    /* 28 */ u8 *mBase;
    /* 2c */ u32 mFat;
    /* 30 */ u32 mFatSize;
    /* 34 */ u32 mFnt;
    /* 38 */ u32 mFntSize;
    /* 3c */ u32 mFatBak;
    /* 40 */ u32 mFntBak;
    /* 44 */ u32 mLoadMem;
    /* 48 */ FS_ARCHIVE_READ_FUNC mRead;
    /* 4c */ FS_ARCHIVE_WRITE_FUNC mWrite;
    /* 50 */ FS_ARCHIVE_READ_FUNC mTable;
    /* 54 */ FS_ARCHIVE_PROC_FUNC mProc;
    /* 58 */ u32 mProcFlag;
};

FSArchive *FS_FindArchive(const char *name, s32 nameLen);
