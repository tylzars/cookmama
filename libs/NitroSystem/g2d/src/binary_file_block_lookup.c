#include "binary_file_block_lookup.h"
#include "shared_interrupt_callback.h"

NNSG2dBinaryBlockHeader *FindPartByTag(NNSG2dBinaryFileHeader *file, u32 tag) {
    u16 blockIndex;
    u16 count;
    NNSG2dBinaryBlockHeader *part;

    part = OFFSET_PTR(NNSG2dBinaryBlockHeader, file, file->mHeaderSize);
    count = file->mDataBlocks;
    for (blockIndex = 0; blockIndex < count; blockIndex++) {
        if (part->mKind == tag) {
            return part;
        }
        part = OFFSET_PTR(NNSG2dBinaryBlockHeader, part, part->mSize);
    }
    return 0;
}
