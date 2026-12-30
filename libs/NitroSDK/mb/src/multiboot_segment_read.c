#include "multiboot_segment_read.h"
#include "file_command_translation.h"
#include "file_path_and_open_close_commands.h"
#include "thread_scheduler.h"
#include "archive_register_load_and_async_end.h"
#include "archive_lookup_by_name.h"
#include "file_read_and_seek.h"
#include "file_open_and_close.h"
#include "file_lookup_open_and_read_request.h"
#include "card_common_init_and_resource_lock.h"
#include "multiboot_file_register_and_segment_copy.h"
#include "multiboot_communication.h"
#include "multiboot_cache_init.h"
#include "console_type_detection.h"
#include "autoload_callback.h"

const struct SegmentReadRange gSegmentReadRangeTable[3] = {
    {0x4000, 0x1000},
    {0x7000, 0x1000},
    {0, 0},
};

const struct SegmentReadRange *mbi_seg_header = gSegmentReadRangeTable;
char gMultiBootRomArchiveLabel[4] = "rom";

s32 MB_GetSegmentLength(FSFile *file) {
    RomHeaderStart *headerPtr;
    s32 size;
    s32 backupPosition;
    RomHeaderStart header;

    headerPtr = NULL;
    size = 0;
    if (file) {
        backupPosition = file->mPosition - file->mProp.p.mUnk_04;
        if (FS_ReadFile(file, &header, sizeof(header)) >= sizeof(header)) {
            headerPtr = &header;
        }
        FS_SeekFile(file, backupPosition, 0);
    } else {
        headerPtr = &SYSTEM_WORK_PTR->mRomHeader.mHead;
    }
    if (headerPtr && (u32) (size = headerPtr->mMainSize + 0x268 + headerPtr->mSubSize) < 0x10000) {
        size = 0x10000;
    }
    return size;
}

s32 MB_ReadSegment(FSFile *file, void *buffer, u32 bufferSize) {
    CARDRomHeader *header = buffer;
    s32 result = 0;
    u32 remaining;
    u8 *writePos;
    MBiCacheList *rangeTable;
    struct RomOffsetTable *offsetTable;
    s32 openedHere;
    s32 basePosition;
    s32 seekOffset;
    s32 value;
    s32 mainOffset;
    const s8 *arcBytes;
    const struct SegmentReadRange *segmentPairs;
    CARDRomHeader *romHeader;
    u8 *patchPos;
    MBiSegmentHeaderInfo segmentParams;
    FSFile openedFile;

    if (bufferSize >= 0x164) {
        writePos = buffer;
        remaining = bufferSize;
        openedHere = 0;
        rangeTable = NULL;
        offsetTable = NULL;
        writePos += 0x160;
        remaining -= 0x160;
        if (file) {
            basePosition = file->mPosition - file->mProp.p.mUnk_04;
            if (FS_ReadFile(file, header, 0x160) < 0x160) {
                remaining = 0;
            }
            seekOffset = header->mRomSize;
            if (seekOffset == 0) {
                seekOffset = 0x1000000;
            }
        } else {
            romHeader = &SYSTEM_WORK_PTR->mRomHeader;
            seekOffset = romHeader->mRomSize;
            if (seekOffset == 0) {
                seekOffset = 0x1000000;
            }
            openedHere = 1;
            FS_InitFile((FSFile *) &openedFile);
            FS_OpenFileDirect((FSFile *) &openedFile, FS_FindArchive(gMultiBootRomArchiveLabel, 3), 0,
                              seekOffset + 0x88, -1);
            file = &openedFile;
            basePosition = openedFile.mPosition - openedFile.mProp.w.mUnk_04;
            MI_CpuCopy8(romHeader, header, sizeof(*header));
            header->mRomCtrl |= 0x406000;
        }
        if (remaining < 0x88) {
            remaining = 0;
        } else {
            FS_SeekFile(file, basePosition + seekOffset, 0);
            FS_ReadFile(file, writePos, 0x88);
            writePos += 0x88;
            remaining -= 0x88;
        }
        if (remaining >= 0x70) {
            rangeTable = (MBiCacheList *) writePos;
            MBi_InitCache(rangeTable);
            writePos += 0x70;
            remaining -= 0x70;
            MBi_AttachCacheBuffer(rangeTable, 0, 0x160, (u8 *) header, 3);
            arcBytes = (const s8 *) file->mArc;
            for (value = 0; value < 3 && arcBytes[value] != 0; value++) {
            }
            MI_CpuCopy8(arcBytes, rangeTable->mArcName, value);
            rangeTable->mArcNameLen = value;
        } else {
            remaining = 0;
        }
        if (remaining < 0x10) {
            remaining = 0;
        } else {
            offsetTable = (struct RomOffsetTable *) writePos;
            offsetTable->mHeaderOffset = 0;
            offsetTable->mMainOffset = header->mHead.mMainRomOffset + (basePosition + file->mProp.p.mUnk_04);
            offsetTable->mSubOffset = header->mHead.mSubRomOffset + (basePosition + file->mProp.p.mUnk_04);
            writePos += 0x10;
            remaining -= 0x10;
        }
        if (remaining >= (u32) (header->mHead.mMainSize + header->mHead.mSubSize)) {
            value = file->mProp.p.mUnk_04;
            FS_SeekFile(file, offsetTable->mMainOffset - value, 0);
            FS_ReadFile(file, writePos, header->mHead.mMainSize);
            MBi_AttachCacheBuffer(rangeTable, offsetTable->mMainOffset, header->mHead.mMainSize, writePos, 3);
            writePos += header->mHead.mMainSize;
            FS_SeekFile(file, offsetTable->mSubOffset - value, 0);
            FS_ReadFile(file, writePos, header->mHead.mSubSize);
            MBi_AttachCacheBuffer(rangeTable, offsetTable->mSubOffset, header->mHead.mSubSize, writePos, 3);
            result = 1;
        } else if (remaining >= 0xcc00) {
            value = file->mProp.p.mUnk_04;
            mainOffset = offsetTable->mMainOffset;
            FS_SeekFile(file, mainOffset - value, 0);
            FS_ReadFile(file, writePos, 0x4400);
            MBi_AttachCacheBuffer(rangeTable, mainOffset, 0x4400, writePos, 3);
            FS_SeekFile(file, mainOffset + 0x4400 - value, 0);
            FS_ReadFile(file, writePos + 0x4400, 0x4400);
            MBi_AttachCacheBuffer(rangeTable, mainOffset + 0x4400, 0x4400, writePos + 0x4400, 2);
            FS_SeekFile(file, mainOffset + 0x8800 - value, 0);
            FS_ReadFile(file, writePos + 0x8800, 0x4400);
            MBi_AttachCacheBuffer(rangeTable, mainOffset + 0x8800, 0x4400, writePos + 0x8800, 2);
            result = 1;
        }
        FS_SeekFile(file, basePosition, 0);
        if (openedHere != 0) {
            FS_CloseFile(&openedFile);
            if (result != 0) {
                segmentPairs = mbi_seg_header;
                segmentParams.mRomSrc = header->mHead.mMainRomOffset;
                segmentParams.mMemSrc = (u8 *) (header->mHead.mMainRamAddress - header->mHead.mMainRomOffset);
                segmentParams.mMemDst = (u8 *) ((s32) rangeTable->mList[1].mPtr - header->mHead.mMainRomOffset);
                segmentParams.mLen = bufferSize;
                MBi_ReadSegmentHeader(&segmentParams, 0x4000, 0x8000, TRUE);
                for (; segmentPairs->mSize != 0; segmentPairs++) {
                    MBi_ReadSegmentHeader(&segmentParams, segmentPairs->mOffset,
                                          segmentPairs->mOffset + segmentPairs->mSize, FALSE);
                }
                patchPos = rangeTable->mList[1].mPtr;
                patchPos += (s32) AutoloadCallback - header->mHead.mMainRamAddress;
                *(u32 *) patchPos = 0xe12fff1e;
            }
        }
        if (result != 0) {
            DC_FlushRange(header, bufferSize);
        }
    }
    return result;
}
