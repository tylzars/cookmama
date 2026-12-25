#pragma once

#include "types.h"

struct RendererOamView;
struct CellRenderer;
struct Unk0207bd88T;

void RunAfterOamCallback(s32 unused, s32 cell, s32 index);
void OverwriteOamAndRunCallback(struct RendererOamView *view, s32 cell, s32 index);
void RunAfterCellCallback(s32 unused, s32 cell);
void RunBeforeCellCallbacks(struct CellRenderer *renderer, s32 cell);
void CacheStackAffine(void);
void ResetMtxStackTop(void);
void ConcatAffineMtx(const struct Unk0207bd88T *left, const struct Unk0207bd88T *right, struct Unk0207bd88T *out);
