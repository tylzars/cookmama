#include "graphics/shapes_display_and_picture_setup.h"
#include "animation_data_unpack.h"
#include "cell_data_unpack.h"
#include "display_init_mode_and_brightness.h"
#include "vram_bank_disable.h"
#include "vram_bank_assign_matrix_load_and_blend.h"
#include "geometry_engine_init_and_clear.h"
#include "card_common_init_and_resource_lock.h"
#include "textured_quad_drawing.h"
#include "animation_controller_state_reset.h"
#include "animation_controller_frame_playback.h"
#include "cell_animation_sequence_and_frame.h"
#include "cell_animation_init_and_apply.h"
#include "wireless/wireless_session.h"
#include "cooking/cooking_state_and_save_data.h"
#include "cooking/recipes_and_cooking_progress.h"
#include "menu/error_screen.h"
#include "menu/step_select.h"
#include "menu/clamp_press_helpers_and_info_menu.h"
#include "graphics/picture.h"
#include "graphics/shape_drawing.h"
#include "system/text_lines_files_and_fades.h"
#include "system/sound_renderers_memory_and_picture_loading.h"
#include "system/sound_playback.h"
#include "system/game_init_scene_change_and_save_data.h"
#include "system/changed_save_write_and_language.h"
#include "system/task_list_save_and_start_up.h"
#include "system/memory_and_string_wrappers.h"
#include "system/touch.h"
#include "steps/cut.h"
#include "system/random_font_files_and_number_text.h"
#include "graphics/vram_pool.h"
#include "os_reset.h"
#include "sprite_animation_control.h"
#include "registers.h"

struct Shape *gShapesStart;

BOOL IsShapeDrawable(struct Shape *shape) {
    if (shape->mAlpha == 0) {
        return FALSE;
    }
    if (shape->mUnk_10 == 0 || shape->mUnk_12 == 0) {
        return FALSE;
    }
    return TRUE;
}

void FreeShapeAndClearPointer(struct Shape **shapeSlot) {
    struct Shape *shape;

    shape = *shapeSlot;
    if (shape == NULL) {
        return;
    }
    MemsetWrapper(shape, 0, 0x28);
    *shapeSlot = NULL;
}

void FreeAllShapes(void) {
    s32 i;
    struct Shape *shape;

    for (i = 0; i < 4; i++) {
        shape = &gShapesStart[i];
        FreeShapeAndClearPointer(&shape);
    }
}

void InitGraphics(void) {
    G3X_Init();
    G3X_InitMtxStack();
    ClearVram();
    InitScreens();
    InitRenderers();
    InitState3d();
    InitVBlankIntr();
}

void ClearVram(void) {
    GX_SetBankForLCDC(0x1ff);
    MIi_CpuClearFast(0, (void *) HW_LCDC_VRAM_A, 0xa4000);
    GX_DisableBankForLCDC();
    MIi_CpuClearFast(0xc0, (void *) HW_OAM, 0x400);
    MIi_CpuClearFast(0, (void *) HW_BG_PLTT, 0x400);
    MIi_CpuClearFast(0xc0, (void *) HW_DB_OAM, 0x400);
    MIi_CpuClearFast(0, (void *) HW_DB_BG_PLTT, 0x400);
}

void ResetDisplayAndVramPools(void) {
    GX_DisableBankForARM7();
    GX_DisableBankForBG();
    GX_DisableBankForBGExtPltt();
    GX_DisableBankForClearImage();
    GX_DisableBankForLCDC();
    GX_DisableBankForOBJ();
    GX_DisableBankForOBJExtPltt();
    GX_DisableBankForSubBG();
    GX_DisableBankForSubBGExtPltt();
    GX_DisableBankForSubOBJ();
    GX_DisableBankForSubOBJExtPltt();
    GX_DisableBankForTex();
    GX_DisableBankForTexPltt();
    ClearVram();
    ((vu16 *) HW_BG_PLTT)[0] = 0x7fff;
    ((vu16 *) HW_DB_BG_PLTT)[0] = 0x7fff;
    FreeAllVramPools();
}

void InitDisplayAndVramPools(void) {
    GX_SetBankForTex(1);
    GX_SetBankForBG(2);
    GX_SetBankForOBJ(0x50);
    GX_SetBankForTexPltt(0x20);
    GX_SetGraphicsMode(1, 0, 1);
    *(volatile s32 *) 0x4000000 = *(volatile s32 *) 0x4000000 & 0xffcfffef;
    GX_SetBankForSubBG(4);
    GX_SetBankForSubOBJ(8);
    GXS_SetGraphicsMode(0);
    *(volatile s32 *) 0x4001000 = *(volatile s32 *) 0x4001000 & 0xffcfffef;
    ResetBgRegisters();
    InitVramPool(0, 0xb, 0x20000);
    InitVramPool(1, 0xb, 0x4000);
    InitVramPool(2, 7, 0x14000);
    InitVramPool(3, 7, 0x20000);
}

void ResetBgRegisters(void) {
    *(volatile s32 *) 0x4000014 = 0;
    *(volatile s32 *) 0x4000018 = 0;
    *(volatile s32 *) 0x400001c = 0;
    *(volatile s32 *) 0x4001010 = 0;
    *(volatile s32 *) 0x4001014 = 0;
    *(volatile s32 *) 0x4001018 = 0;
    *(volatile s32 *) 0x400101c = 0;
    reg_G2_BG0CNT = reg_G2_BG0CNT & ~3;
    reg_G2_BG1CNT = (reg_G2_BG1CNT & ~3) | 1;
    reg_G2_BG2CNT = (reg_G2_BG2CNT & ~3) | 2;
    reg_G2_BG3CNT = (reg_G2_BG3CNT & ~3) | 3;
    reg_G2S_DB_BG0CNT = reg_G2S_DB_BG0CNT & ~3;
    reg_G2S_DB_BG1CNT = (reg_G2S_DB_BG1CNT & ~3) | 1;
    reg_G2S_DB_BG2CNT = (reg_G2S_DB_BG2CNT & ~3) | 2;
    reg_G2S_DB_BG3CNT = (reg_G2S_DB_BG3CNT & ~3) | 3;
    G2x_SetBlendAlpha_(&reg_G2_BLDCNT, 0, 0, 0, 0);
    G2x_SetBlendAlpha_(&reg_G2S_DB_BLDCNT, 0, 0, 0, 0);
    *(volatile s32 *) 0x4000000 = *(volatile s32 *) 0x4000000 & ~0xe000;
    reg_G2_WINOUT = reg_G2_WINOUT & ~0x3f00;
    reg_G2_WINOUT = reg_G2_WINOUT & ~0x3f;
}

void InitScreens(void) {
    InitDisplayAndVramPools();
    G3X_SetClearColor(0, 0, 0x7fff, 0, 0);
    SetupOrthoProjection();
    reg_GX_POWCNT = reg_GX_POWCNT & ~0x8000;
    SetBrightness(-0x10);
    SetBrightness(0x10);
}

s32 SetDisplaysOn(s32 displaysOn) {
    s32 onValue;
    s32 offValue;

    OS_WaitVBlankIntr();
    if (displaysOn == 1) {
        GX_DispOn();
        onValue = *(volatile s32 *) 0x4001000 | 0x10000;
        *(volatile s32 *) 0x4001000 = onValue;
        return onValue;
    }
    GX_DispOff();
    offValue = *(volatile s32 *) 0x4001000 & ~0x10000;
    *(volatile s32 *) 0x4001000 = offValue;
    return offValue;
}

s32 InitState3d(void) {
    s32 control;

    *(volatile s32 *) 0x40004c0 = 0x4210ffff;
    *(volatile s32 *) 0x40004c4 = 0x4210;
    control = (reg_G3X_DISP3DCNT & ~0x3000) | 8;
    reg_G3X_DISP3DCNT = control;
    return control;
}

void InitPicture(s32 kind, struct Picture *picture, void *files, s32 cell, s32 anim, u16 flags) {
    picture->mKind = kind;
    picture->mFiles = files;
    if (picture->mKind == PICTURE_KIND_3D_IMAGE) {
        InitImagePicture(picture);
    } else if (anim != -1) {
        SetPictureAnim(picture, anim);
    } else {
        SetPictureCell(picture, cell);
    }
    picture->mScaleY = 0x1000;
    picture->mScaleX = picture->mScaleY;
    picture->mAlpha = 0x1f;
    SetPictureColor(picture, 0x1f, 0x1f, 0x1f);
    SetPictureFlags(picture, flags);
    if (GetCooking()->mStepStatus != STEP_STATUS_PLAYING) {
        return;
    }
    if (picture->mKind != PICTURE_KIND_SUB) {
        return;
    }
    SetPictureObjMode(picture, 1);
}

void SetPictureCell(struct Picture *picture, s32 cell) {
    s16 *bounds;

    picture->mImageIndex = cell & 0xff;
    bounds = &NNS_G2dGetCellDataByIdx(picture->mFiles->mCells, picture->mImageIndex)->mMaxX;
    picture->mWidth = ((bounds[0] < 0 ? -bounds[0] : bounds[0]) + (bounds[2] < 0 ? -bounds[2] : bounds[2])) & 0xff;
    picture->mHeight = ((bounds[1] < 0 ? -bounds[1] : bounds[1]) + (bounds[3] < 0 ? -bounds[3] : bounds[3])) & 0xff;
}

void SetPictureAnim(struct Picture *picture, s32 sequence) {
    struct PictureFiles *files;

    if (picture->mCellAnim) {
        FreeCellAnimAndClearPointer(&picture->mCellAnim);
    }
    picture->mCellAnim = AllocCellAnim();
    files = picture->mFiles;
    NNS_G2dInitCellAnimation(picture->mCellAnim, files->mCellAnims->mPSequenceArrayHead, files->mCells);
    SetPictureAnimSequence(picture, sequence);
}

void SetPictureAnimSequence(struct Picture *picture, s32 sequence) {
    s16 *bounds;

    NNS_G2dSetCellAnimationSequence(picture->mCellAnim,
                                    NNS_G2dGetAnimSequenceByIdx(picture->mFiles->mCellAnims, (u16) sequence));
    NNS_G2dSetCellAnimationCurrentFrame(picture->mCellAnim, 0);
    picture->mCellAnim->mActive = 1;
    picture->mImageIndex = sequence & 0xff;
    bounds = &picture->mCellAnim->mPCurrentCell->mMaxX;
    picture->mWidth = ((bounds[0] < 0 ? -bounds[0] : bounds[0]) + (bounds[2] < 0 ? -bounds[2] : bounds[2])) & 0xff;
    picture->mHeight = ((bounds[1] < 0 ? -bounds[1] : bounds[1]) + (bounds[3] < 0 ? -bounds[3] : bounds[3])) & 0xff;
}

void RandomizePictureAnimTime(struct Picture *picture) {
    NNSG2dCellAnimation *cellAnim;
    s32 range;
    struct RandomState *random;
    u16 frames;

    cellAnim = picture->mCellAnim;
    if (!cellAnim) {
        return;
    }
    range = cellAnim->mPAnimSequence->mPAnmFrameArray->mFrames;
    random = GetRandomState();
    random->mValue = random->mMultiplier * random->mValue + random->mIncrement;
    if (range == 0) {
        frames = random->mValue >> 0x10;
    } else {
        frames = (u32) ((random->mValue >> 0x10) * range) >> 0x10;
    }
    NNS_G2dTickAnimCtrl(picture->mCellAnim, frames << 0xc);
}

void SetPictureAnimSpeed(struct Picture *picture, s32 speed) {
    picture->mCellAnim->mSpeed = speed;
}

void RestartPictureAnim(s32 playMode, struct Picture *picture) {
    s32 speed;

    speed = picture->mCellAnim->mSpeed;
    if (playMode == 1) {
        if (speed < 0) {
            SetPictureAnimSpeed(picture, -speed);
        }
        picture->mCellAnim->mReverse = 0;
        picture->mCellAnim->mOverriddenPlayMode = 0;
    } else {
        if (speed > 0) {
            SetPictureAnimSpeed(picture, -speed);
        }
        picture->mCellAnim->mOverriddenPlayMode = playMode;
    }
    NNS_G2dResetAnimCtrlState(picture->mCellAnim);
    picture->mCellAnim->mActive = 1;
}

BOOL IsPictureAnimFinished(struct Picture *picture) {
    NNSG2dCellAnimation *cellAnim;
    s32 finished;

    if (!picture) {
        return TRUE;
    }
    cellAnim = picture->mCellAnim;
    if (!cellAnim) {
        return TRUE;
    }
    if (cellAnim->mActive == 0) {
        finished = TRUE;
    } else {
        finished = FALSE;
    }
    return finished;
}

s32 GetPictureAnimFrame(struct Picture *picture) {
    NNSG2dCellAnimation *cellAnim;

    cellAnim = picture->mCellAnim;
    if (!cellAnim) {
        return 0;
    }
    return NNS_G2dGetAnimCtrlCurrentFrame(cellAnim);
}

void FreePictureAnim(struct Picture *picture) {
    if (!picture->mCellAnim) {
        return;
    }
    FreeCellAnimAndClearPointer(&picture->mCellAnim);
}

void SetPictureWindowMode(struct Picture *picture) {
    s32 count;
    s32 index;
    NNSG2dCellOAMAttrData *oam;
    NNSG2dCellDataWithBR *cell;

    if (picture->mKind == PICTURE_KIND_3D_CELL) {
        return;
    }
    if (picture->mCellAnim != NULL) {
        return;
    }
    cell = NNS_G2dGetCellDataByIdx(picture->mFiles->mCells, picture->mImageIndex);
    oam = cell->mPOamAttrArray;
    index = 0;
    count = cell->mNumOAMAttrs;
    if (count <= 0) {
        return;
    }
    do {
        index++;
        oam->mAttr0 = (oam->mAttr0 & ~0xc00) | 0x800;
        oam++;
    } while (index < cell->mNumOAMAttrs);
}

void SetPictureMosaic(struct Picture *picture, s32 mosaicX, s32 mosaicY) {
    s32 i;
    s32 enable;
    NNSG2dCellOAMAttrData *oam;
    NNSG2dCellDataWithBR *cell;

    enable = 1;
    if (picture->mKind == PICTURE_KIND_3D_CELL) {
        return;
    }
    if (picture->mCellAnim != NULL) {
        return;
    }
    if (mosaicX == 0 && mosaicY == 0) {
        enable = 0;
    }
    cell = NNS_G2dGetCellDataByIdx(picture->mFiles->mCells, picture->mImageIndex);
    oam = cell->mPOamAttrArray;
    for (i = 0; i < cell->mNumOAMAttrs; i++) {
        oam->mAttr0 = (oam->mAttr0 & ~0x1000) | (enable << 0xc);
        oam++;
    }
    if (picture->mKind == PICTURE_KIND_MAIN) {
        ((vu8 *) &reg_G2_MOSAIC)[1] = mosaicX | (mosaicY << 4);
    } else {
        ((vu8 *) &reg_G2S_DB_MOSAIC)[1] = mosaicX | (mosaicY << 4);
    }
}

void SetPictureAlpha(struct Picture *picture, s32 alpha) {
    picture->mAlpha = alpha & 0xff;
    ClampS8((s8 *) (&picture->mAlpha), 0, 0x1f);
}

struct Picture *SetPictureFlags(struct Picture *picture, s32 flags) {
    picture->mFlags = flags;
    return picture;
}

void ApplyPicturePriority(struct Picture *picture) {
    s32 i;
    NNSG2dCellOAMAttrData *oam;
    NNSG2dCellDataWithBR *cell;

    if (picture->mKind == PICTURE_KIND_3D_CELL) {
        return;
    }
    ClampS16(&picture->mPriority, 0, 3);
    cell = picture->mCellAnim != NULL ? picture->mCellAnim->mPCurrentCell
                                      : NNS_G2dGetCellDataByIdx(picture->mFiles->mCells, picture->mImageIndex);
    oam = cell->mPOamAttrArray;
    for (i = 0; i < cell->mNumOAMAttrs; i++, oam++) {
        oam->mAttr2 = (oam->mAttr2 & ~0xc00) | (picture->mPriority << 0xa);
    }
}

void SetPictureObjMode(struct Picture *picture, s32 mode) {
    s32 i;
    NNSG2dCellOAMAttrData *oam;
    NNSG2dCellDataWithBR *cell;

    if ((picture->mFlags & PICTURE_KEEP_LOOK) != 0) {
        return;
    }
    cell = picture->mCellAnim != NULL ? picture->mCellAnim->mPCurrentCell
                                      : NNS_G2dGetCellDataByIdx(picture->mFiles->mCells, picture->mImageIndex);
    oam = cell->mPOamAttrArray;
    for (i = 0; i < cell->mNumOAMAttrs; i++) {
        oam->mAttr0 = (oam->mAttr0 & ~0xc00) | (mode << 0xa);
        oam++;
    }
}

void SetSubPicturesHidden(s32 hidden) {
    s32 i;

    for (i = 0; i < 0x200; i++) {
        if (gPictures[i].mKind == PICTURE_KIND_SUB && (gPictures[i].mFlags & PICTURE_KEEP_LOOK) == 0) {
            if (hidden != 0) {
                gPictures[i].mFlags |= PICTURE_HIDDEN;
            } else {
                gPictures[i].mFlags &= ~PICTURE_HIDDEN;
            }
        }
    }
}
