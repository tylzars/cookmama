#pragma once

#include "types.h"
#include "cooking/recipes_and_cooking_progress.h"
#include "main/code_02031a8c.h"

void MemcpyWrapper(void *dest, void *src, s32 size);
s32 MemcmpWrapper(u16 *first, u8 *second, s32 size);
void *MemsetWrapper(void *dest, s32 value, s32 size);
char *StrcatWrapper(char *dest, char *src);
void StrcpyWrapper(char *dest, char *src);
s32 StrlenWrapper(char *string);
void StrncpyWrapper(char *dest, char *src, s32 size);
char *StrstrWrapper(char *string, char *substring);
