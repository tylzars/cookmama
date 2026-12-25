#pragma once

#include "types.h"
#include "sprite_animation_control.h"

struct PaletteProxy;
struct CharsData;
struct ImageProxy;
struct Unk02078834;
struct Unk02078850;
struct ImageProxyView;

struct Unk02078834 {
    /* 0 */ u8 pad_00[0x8];
    /* 8 */ s32 mUnk_08[1];
};

struct Unk02078850 {
    /* 0 */ u8 pad_00[0x8];
    /* 8 */ s32 mUnk_08[1];
};

void SetupImageProxy(struct CharsData *chars, s32 address, s32 target, struct ImageProxy *proxy);
void UploadImageProxyAtFixedAddress(struct CharsData *chars, s32 address, s32 target, struct ImageProxy *proxy);
void UploadImageProxyAtBlock(struct CharsData *chars, s32 address, s32 target, struct ImageProxy *proxy);
BOOL HasPaletteProxyAddress(struct Unk02078834 *proxy, s32 target);
s32 GetPaletteProxyAddress(struct Unk02078850 *proxy, s32 target);
void SetPaletteProxyAddress(struct PaletteProxy *proxy, s32 target, s32 address);
void InitPaletteProxy(struct PaletteProxy *proxy);
BOOL HasImageProxyAddress(struct ImageProxyView *proxy, s32 target);
s32 GetImageProxyAddress(struct ImageProxyView *proxy, s32 target);
void SetImageProxyAddress(struct ImageProxy *proxy, s32 target, s32 address);
void InitImageProxy(struct ImageProxy *proxy);
void NNSi_G2dSrtcSetInitialValue(NNSG2dSRTControl *pCtrl);
