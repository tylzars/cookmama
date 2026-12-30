#pragma once

#include "types.h"
#include "screen_and_palette_unpack.h"

NNSG2dBinaryBlockHeader *FindPartByTag(NNSG2dBinaryFileHeader *file, u32 tag);
