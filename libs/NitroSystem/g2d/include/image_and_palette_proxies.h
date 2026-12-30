#pragma once

#include "types.h"
#include "animation_controller_bind.h"

struct PaletteProxy;
struct CharsData;
struct ImageProxy;
struct ImageProxyView;

void SetupImageProxy(struct CharsData *chars, s32 address, s32 target, struct ImageProxy *proxy);
void UploadImageProxyAtFixedAddress(struct CharsData *chars, s32 address, s32 target, struct ImageProxy *proxy);
void UploadImageProxyAtBlock(struct CharsData *chars, s32 address, s32 target, struct ImageProxy *proxy);
BOOL HasPaletteProxyAddress(struct PaletteProxy *proxy, s32 target);
s32 GetPaletteProxyAddress(struct PaletteProxy *proxy, s32 target);
void SetPaletteProxyAddress(struct PaletteProxy *proxy, s32 target, s32 address);
void InitPaletteProxy(struct PaletteProxy *proxy);
BOOL HasImageProxyAddress(struct ImageProxyView *proxy, s32 target);
s32 GetImageProxyAddress(struct ImageProxyView *proxy, s32 target);
void SetImageProxyAddress(struct ImageProxy *proxy, s32 target, s32 address);
void InitImageProxy(struct ImageProxy *proxy);
void NNSi_G2dSrtcSetInitialValue(NNSG2dSRTControl *pCtrl);
