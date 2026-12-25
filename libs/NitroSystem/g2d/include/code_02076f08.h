#pragma once

#include "types.h"
#include "code_02076fc8.h"

void RelocateBgCharsData(s32 charData);
BOOL UnpackBgCharsFile(NNSG2dBinaryFileHeader *file, s32 *charData);
void RelocateObjCharsData(s32 charData);
BOOL UnpackObjCharsFile(NNSG2dBinaryFileHeader *file, s32 *charData);
