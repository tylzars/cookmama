#pragma once

#include "types.h"
#include "thread_scheduler.h"

#define ARCHIVE_SYNC_COMMAND_BITS_MASK 0x1fc
#define ARCHIVE_SYNC_COMMANDS_MASK 0x1fc
#define ARCHIVE_NAME_SINGLE_CHAR_MAX 0xff
#define ARCHIVE_NAME_DOUBLE_CHAR_MAX 0xff00
#define FILE_DIR_ID_MASK 0xfff
#define DIR_ID_LOW12_MASK 0xfff
#define SOUND_PLAYER_COUNT 4
#define SEQ_ARC_COMMON 0x13
#define DOG_NOTE_MIN 0x3d
#define DOG_NOTE_MAX 0x4a
#define TUNE_NOTE_COUNT 0x10
#define TUNE_MATCH_NONE -3
#define TUNE_MATCH_INVALID -1
#define TUNE_MATCH_UNKNOWN -2
#define VOICE_STATE_RECORD_WAIT 0
#define VOICE_STATE_RECORDING 1
#define VOICE_STATE_LISTENING 2
#define VOICE_STATE_CAPTURING 4
#define VOICE_STATE_LESSON_LISTENING 5
#define VOICE_STATE_LESSON_CAPTURING 6
#define MIC_LOUD_PEAK 0x5dc0
#define VOICE_STEP_COUNT 0x59
#define VOICE_CHECKPOINT_COUNT 0x28
#define VOICE_STEP_INDEX_MAX 0x58
#define MIC_SAMPLE_RATE 0x1f40
#define VOICE_WAVE_8BIT 0
#define VOICE_WAVE_16BIT 1
#define VOICE_WAVE_4BIT 2
#define RECOGNIZE_MESSAGE_PLAY 0x504c4159
#define RECOGNIZE_MESSAGE_FINISHED 0x46494e
#define SCROLL_LIST_STATE_INPUT 0
#define SCROLL_LIST_STATE_STEP 1
#define SCROLL_LIST_STATE_DRAG 2
#define SCROLL_LIST_STATE_SETTLE 3
#define SCROLL_LIST_STATE_FIXED 4
#define TRICK_LIST_STATE_MAIN 0
#define TRICK_LIST_STATE_FLASH 1
#define TRICK_LIST_STATE_ASK 2
#define TRICK_LIST_STATE_BACK 3
#define TRICK_LIST_STATE_CONFIRM 4
#define TRICK_LIST_STATE_FORGET 5
#define TRICK_LIST_STATE_VIEW_ONLY 6
#define FRIEND_LIST_STATE_ENTER 0
#define FRIEND_LIST_STATE_ROWS_IN 1
#define FRIEND_LIST_STATE_MAIN 2
#define FRIEND_LIST_STATE_FLASH 3
#define FRIEND_LIST_STATE_PICKED 4
#define FRIEND_LIST_STATE_BACK 5
#define FRIEND_LIST_STATE_ROWS_OUT 6
#define FRIEND_LIST_STATE_LEAVE 7
#define FIELD_CAMERA_CONTROL_DOG 1
#define FIELD_CAMERA_CONTROL_TITLE 4
#define FIELD_CAMERA_CONTROL_OPENING 5
#define FIELD_CAMERA_CONTROL_ITEM 6
#define FIELD_CAMERA_CONTROL_AGILITY 7
#define FIELD_CAMERA_CONTROL_DOG_SHOW 8
#define FIELD_CAMERA_CONTROL_WALK 9
#define CAMERA_ORBIT_MODE_INPUT 0
#define CAMERA_ORBIT_MODE_DEFAULT_HEIGHT 1
#define CAMERA_ORBIT_MODE_FIXED 2
#define ITEM_HOLD_EASE_FRAMES 6
#define CAMERA_BLEND_DEFAULT 0
#define CAMERA_BLEND_CUT 1
#define CAMERA_BLEND_FAST 2
#define CAMERA_BLEND_MEDIUM 3
#define CAMERA_BLEND_SLOW 4
#define CAMERA_BLEND_SLOWEST 5
#define CAMERA_EASE_FRAME_COUNT 0x3c
#define CAMERA_PATH_STEP 0
#define CAMERA_PATH_LINEAR 1
#define CAMERA_PATH_HERMITE 2
#define CAMERA_PATH_BSPLINE 3
#define CAMERA_PATH_CATMULL_ROM 4
#define CHAIN_ANCHOR_BOTH 2
#define CHAIN_ANCHOR_START 0
#define CHAIN_ANCHOR_END 1
#define CHAIN_ANCHOR_BOTH_END_FIRST 3
#define WIRELESS_LINK_CHILD 3
#define WIRELESS_LINK_PARENT 2
#define WIRELESS_LINK_READY 1
#define WIRELESS_LINK_BUSY 4
#define WIRELESS_LINK_OFF 0
#define WIRELESS_EVENT_CONNECTED 7
#define WIRELESS_EVENT_DISCONNECTED 9
#define WIRELESS_EVENT_MP_START 0xa
#define WIRELESS_EVENT_MPEND_IND 0xb
#define WIRELESS_EVENT_MP_IND 0xc
#define WIRELESS_EVENT_PORT_RECV 0x15
#define WIRELESS_EVENT_PARENT_START 0
#define WIRELESS_EVENT_BEACON_SENT 2
#define WIRELESS_EVENT_PARENT_FOUND 5
#define WIRELESS_EVENT_PARENT_NOT_FOUND 4
#define WIRELESS_EVENT_CONNECT_START 6
#define WIRELESS_LINK_GGID 0x400058
#define WIRELESS_LINK_PORT 5
#define WIRELESS_PARENT_TURN_TIME 0x384
#define AGILITY_CAMERA_ORBIT 0
#define AGILITY_CAMERA_FIXED 1
#define AGILITY_CAMERA_FOLLOW 2
#define BLOCK_PACKET_SIZE 0x200
#define BLOCK_STATUS_HW_OFF 0
#define BLOCK_STATUS_HW_ON 1
#define BLOCK_STATUS_CONNECT 2
#define BLOCK_STATUS_BUSY 3
#define BLOCK_STATUS_BUSY_BT 4
#define BLOCK_STATUS_ERROR 5
#define DOG_SHOW_FIELD_THEATER 0x12
#define DOG_SHOW_SWEEP_DOWN 0
#define DOG_SHOW_SWEEP_UP 1
#define DOG_SHOW_SWEEP_PULL_OUT 2
#define DOG_SHOW_STATE_SWEEP 0
#define DOG_SHOW_STATE_DOG_VIEW 1
#define DOG_SHOW_STATE_PULL_BACK 2
#define DOG_SHOW_SWEEP_FRAMES 0x3e8
#define DOG_SHOW_PULL_FRAMES 0x1f4
#define DOG_SHOW_PULL_STEP 0x19a
#define DOG_SHOW_THEATER_PULL_STEP 0xcd
#define WIRELESS_STATE_NOT_INITIALIZE 0
#define WIRELESS_STATE_READY 1
#define WIRELESS_STATE_STOP 2
#define WIRELESS_STATE_IDLE 3
#define WIRELESS_STATE_PARENT 4
#define WIRELESS_STATE_SCAN 7
#define WIRELESS_STATE_CHILD 8
#define WIRELESS_STATE_MP_CHILD 9
#define WIRELESS_STATE_MP_PARENT 5
#define WIRELESS_STATE_MP_PARENT_KS 6
#define WIRELESS_STATE_MP_CHILD_KS 0xa
#define WIRELESS_STATE_DCF_CHILD 0xb
#define WIRELESS_API_MEASURE_CHANNEL 0x1e
#define WIRELESS_API_DISCONNECT 0xd
#define WIRELESS_API_START_PARENT 8
#define WIRELESS_API_INDICATION 0x80
#define WIRELESS_API_START_SCAN 0xa
#define WIRELESS_API_RESET 1
#define WIRELESS_API_START_CONNECT 0xc
#define WIRELESS_API_START_MP 14
#define WIRELESS_API_SET_MP_DATA 15
#define SHOP_REPEAT_NONE 0
#define SHOP_REPEAT_ADD_TEN 2
#define SHOP_REPEAT_ADD 1
#define SHOP_REPEAT_SUBTRACT 3
#define SHOP_REPEAT_SUBTRACT_TEN 4
#define ITEM_LOAD_IDLE 0
#define ITEM_LOAD_LOADING 1
#define ITEM_LOAD_DONE 2
#define ITEM_LOAD_UNLOADING 3
#define ITEM_FREE_FRAMES_MAX 0xea60
#define ITEM_CONTACT_FRAMES 0x32
#define DISC_FLIGHT_GLIDE 0
#define DISC_FLIGHT_BOUNCED 1
#define DISC_FLIGHT_DROPPED 2
#define DOG_CAMERA_IDLE_FRAME_COUNT 0x4b0
#define DOG_CAMERA_VIEW_FRAME_COUNT 0x4b0
#define PICTOCHAT_SCAN_OFF 0
#define PICTOCHAT_SCAN_WAIT 1
#define PICTOCHAT_SCAN_ON 2
#define PICTOCHAT_RADIO_OFF 0
#define PICTOCHAT_RADIO_ENABLED 1
#define PICTOCHAT_RADIO_POWERED 2
#define PICTOCHAT_SCAN_FRAMES 0x3c
#define PICTOCHAT_SCAN_WAIT_FRAMES 0x258
#define PICTOCHAT_FOUND_FRAMES 2
#define BLOCK_BT_READY 0
#define BLOCK_BT_ERROR 2
#define BLOCK_EVENT_USER_BYTE 0xa
#define BLOCK_EVENT_SEND_DONE 8
#define BLOCK_EVENT_BLOCK_COUNT 3
#define BLOCK_EVENT_BLOCK_NODE 7
#define BLOCK_EVENT_BLOCK_DATA 5
#define BLOCK_EVENT_BYTE_SENT 0xb
#define BLOCK_EVENT_RESET 0x10
#define BLOCK_ID 0x438
#define BLOCK_SEND_DONE_ID_MIN 0x3e8
#define PICTOCHAT_SEEN_FRAMES 0x3c
#define DISC_CAMERA_TIMER_UNSET -1
#define DISC_CAMERA_TIMER_OFF -2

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
