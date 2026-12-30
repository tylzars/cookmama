#include "image_and_palette_proxies.h"
#include "vram_load_2d_graphics.h"
#include "vram_load_3d_graphics.h"
#include "halfword_copy_clear_and_dma_transfers.h"
#include "card_common_init_and_resource_lock.h"
#include "cooking/recipes_and_cooking_progress.h"
#include "menu/step_select.h"
#include "system/sound_renderers_memory_and_picture_loading.h"
#include "animation_controller_bind.h"
#include "registers.h"
#include "menu/result.h"

void NNSi_G2dSrtcSetInitialValue(NNSG2dSRTControl *pCtrl) {
    MIi_CpuClear16(0, &pCtrl->mScaleX, 0x18);
    pCtrl->mScaleX = 0x1000;
    pCtrl->mScaleY = 0x1000;
}

void InitImageProxy(struct ImageProxy *proxy) {
    s32 i;

    for (i = 0; i < 3; i++) {
        proxy->mAddresses[i] = -1;
    }
}

void SetImageProxyAddress(struct ImageProxy *proxy, s32 target, s32 address) {
    proxy->mAddresses[target] = address;
}

s32 GetImageProxyAddress(struct ImageProxyView *proxy, s32 target) {
    return proxy->mWords[target];
}

BOOL HasImageProxyAddress(struct ImageProxyView *proxy, s32 target) {
    return proxy->mWords[target] != -1;
}

void InitPaletteProxy(struct PaletteProxy *proxy) {
    s32 i;

    for (i = 0; i < 3; i++) {
        proxy->mAddresses[i] = -1;
    }
}

void SetPaletteProxyAddress(struct PaletteProxy *proxy, s32 target, s32 address) {
    proxy->mAddresses[target] = address;
}

s32 GetPaletteProxyAddress(struct PaletteProxy *proxy, s32 target) {
    return proxy->mAddresses[target];
}

BOOL HasPaletteProxyAddress(struct PaletteProxy *proxy, s32 target) {
    return proxy->mAddresses[target] != -1;
}

static inline s32 GetTexSizeCode(s32 tileCount) {
    switch (tileCount) {
        case 1:
            return 0;
        case 2:
            return 1;
        case 4:
            return 2;
        case 8:
            return 3;
        case 0x10:
            return 4;
        case 0x20:
            return 5;
        default:
            return 0;
    }
}

void UploadImageProxyAtBlock(struct CharsData *chars, s32 address, s32 target, struct ImageProxy *proxy) {
    s32 mapping;

    mapping = chars->mMapping;
    switch (target) {
        case PICTURE_TARGET_3D:
            break;
        case PICTURE_TARGET_MAIN:
            reg_GX_DISPCNT = (reg_GX_DISPCNT & 0xffcfffef) | mapping;
            break;
        case PICTURE_TARGET_SUB:
            reg_GXS_DB_DISPCNT = (reg_GXS_DB_DISPCNT & 0xffcfffef) | mapping;
            break;
    }
    DC_FlushRange(chars->mData, chars->mSize);
    switch (target) {
        case PICTURE_TARGET_3D:
            GX_BeginLoadTex();
            GX_LoadTex(chars->mData, address, chars->mSize);
            GX_EndLoadTex();
            break;
        case PICTURE_TARGET_MAIN:
            GX_LoadOBJ(chars->mData, address, chars->mSize);
            break;
        case PICTURE_TARGET_SUB:
            GXS_LoadOBJ(chars->mData, address, chars->mSize);
            break;
    }
    if (chars->mMapping == 0) {
        proxy->mTexInfo.mSizeS = GetTexSizeCode(chars->mWidth);
        proxy->mTexInfo.mSizeT = GetTexSizeCode(chars->mHeight);
    } else {
        proxy->mTexInfo.mSizeS = chars->mWidth;
        proxy->mTexInfo.mSizeT = chars->mHeight;
    }
    proxy->mTexInfo.mTexFormat = chars->mTexFormat;
    proxy->mTexInfo.mExtendedPltt = 0;
    proxy->mTexInfo.mColor0Transparent = 1;
    proxy->mTexInfo.mMapping = chars->mMapping;
    SetImageProxyAddress(proxy, target, address);
}

void UploadImageProxyAtFixedAddress(struct CharsData *chars, s32 address, s32 target, struct ImageProxy *proxy) {
    s32 mapping;

    mapping = chars->mMapping;
    switch (target) {
        case PICTURE_TARGET_3D:
            break;
        case PICTURE_TARGET_MAIN:
            reg_GX_DISPCNT = (reg_GX_DISPCNT & 0xffcfffef) | mapping;
            break;
        case PICTURE_TARGET_SUB:
            reg_GXS_DB_DISPCNT = (reg_GXS_DB_DISPCNT & 0xffcfffef) | mapping;
            break;
    }
    DC_FlushRange(chars->mData, chars->mSize);
    switch (target) {
        case PICTURE_TARGET_3D:
            GX_BeginLoadTex();
            GX_LoadTex(chars->mData, address, chars->mSize);
            GX_EndLoadTex();
            break;
        case PICTURE_TARGET_MAIN:
            GX_LoadOBJ(chars->mData, address, chars->mSize);
            break;
        case PICTURE_TARGET_SUB:
            GXS_LoadOBJ(chars->mData, address, chars->mSize);
            break;
    }
    if (chars->mMapping == 0) {
        proxy->mTexInfo.mSizeS = GetTexSizeCode(chars->mWidth);
        proxy->mTexInfo.mSizeT = GetTexSizeCode(chars->mHeight);
    } else {
        proxy->mTexInfo.mSizeS = chars->mWidth;
        proxy->mTexInfo.mSizeT = chars->mHeight;
    }
    proxy->mTexInfo.mTexFormat = chars->mTexFormat;
    proxy->mTexInfo.mExtendedPltt = 0;
    proxy->mTexInfo.mColor0Transparent = 1;
    proxy->mTexInfo.mMapping = chars->mMapping;
    SetImageProxyAddress(proxy, target, address);
}

void SetupImageProxy(struct CharsData *chars, s32 address, s32 target, struct ImageProxy *proxy) {
    s32 mapping;

    DC_FlushRange(chars->mData, chars->mSize);
    mapping = chars->mMapping;
    switch (target) {
        case PICTURE_TARGET_3D:
            break;
        case PICTURE_TARGET_MAIN:
            reg_GX_DISPCNT = (reg_GX_DISPCNT & 0xffcfffef) | mapping;
            break;
        case PICTURE_TARGET_SUB:
            reg_GXS_DB_DISPCNT = (reg_GXS_DB_DISPCNT & 0xffcfffef) | mapping;
            break;
    }
    if (chars->mMapping == 0) {
        proxy->mTexInfo.mSizeS = GetTexSizeCode(chars->mWidth);
        proxy->mTexInfo.mSizeT = GetTexSizeCode(chars->mHeight);
    } else {
        proxy->mTexInfo.mSizeS = chars->mWidth;
        proxy->mTexInfo.mSizeT = chars->mHeight;
    }
    proxy->mTexInfo.mTexFormat = chars->mTexFormat;
    proxy->mTexInfo.mExtendedPltt = 0;
    proxy->mTexInfo.mColor0Transparent = 1;
    proxy->mTexInfo.mMapping = chars->mMapping;
    SetImageProxyAddress(proxy, target, address);
}
