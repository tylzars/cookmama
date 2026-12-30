#include "animation_controller_frame_playback.h"
#include "memory_compare_and_absolute_value.h"

void NNS_G2dResetAnimCtrlState(NNSG2dCellAnimation *pAnimCtrl);

void SequenceEdgeHandle_(NNSG2dCellAnimation *pAnimCtrl) {
    u32 playMode;
    NNSG2dAnimFrameData *current;
    NNSG2dAnimFrameData *last;

    playMode = pAnimCtrl->mOverriddenPlayMode;
    if (playMode == CELL_ANIM_PLAY_FROM_SEQUENCE) {
        playMode = pAnimCtrl->mPAnimSequence->mPlayMode;
    }
    switch (playMode) {
        case CELL_ANIM_PLAY_BOUNCE_ONCE:
        case CELL_ANIM_PLAY_BOUNCE_REPEAT:
            pAnimCtrl->mReverse = pAnimCtrl->mReverse ^ 1;
            if (pAnimCtrl->mPCurrent <=
                &pAnimCtrl->mPAnimSequence->mPAnmFrameArray[pAnimCtrl->mPAnimSequence->mLoopStartFrameIdx] - 1) {
                if (pAnimCtrl->mCallbackFunctor.mType == CELL_ANIM_CALLBACK_ON_END) {
                    pAnimCtrl->mCallbackFunctor.mFunc(pAnimCtrl->mCallbackFunctor.mParam, pAnimCtrl->mCurrentTime);
                }
                playMode = pAnimCtrl->mOverriddenPlayMode;
                if (playMode == CELL_ANIM_PLAY_FROM_SEQUENCE) {
                    playMode = pAnimCtrl->mPAnimSequence->mPlayMode;
                }
                if (playMode != CELL_ANIM_PLAY_REPEAT && playMode != CELL_ANIM_PLAY_BOUNCE_REPEAT) {
                    pAnimCtrl->mActive = 0;
                } else {
                    NNS_G2dResetAnimCtrlState(pAnimCtrl);
                }
            }
            break;
        default:
            if (pAnimCtrl->mCallbackFunctor.mType == CELL_ANIM_CALLBACK_ON_END) {
                pAnimCtrl->mCallbackFunctor.mFunc(pAnimCtrl->mCallbackFunctor.mParam, pAnimCtrl->mCurrentTime);
            }
            playMode = pAnimCtrl->mOverriddenPlayMode;
            if (playMode == CELL_ANIM_PLAY_FROM_SEQUENCE) {
                playMode = pAnimCtrl->mPAnimSequence->mPlayMode;
            }
            if (playMode != CELL_ANIM_PLAY_REPEAT && playMode != CELL_ANIM_PLAY_BOUNCE_REPEAT) {
                pAnimCtrl->mActive = 0;
            } else {
                NNS_G2dResetAnimCtrlState(pAnimCtrl);
            }
            break;
    }
    current = pAnimCtrl->mPCurrent;
    last = &pAnimCtrl->mPAnimSequence->mPAnmFrameArray[pAnimCtrl->mPAnimSequence->mNumFrames] - 1;
    if (current > last) {
        pAnimCtrl->mPCurrent = last;
        return;
    }
    if (current < pAnimCtrl->mPAnimSequence->mPAnmFrameArray) {
        pAnimCtrl->mPCurrent = pAnimCtrl->mPAnimSequence->mPAnmFrameArray;
    }
}

u32 SetAnimCtrlCurrentFrameImpl_(NNSG2dCellAnimation *pAnimCtrl, u32 index) {
    if (index < pAnimCtrl->mPAnimSequence->mNumFrames) {
        pAnimCtrl->mPCurrent = &pAnimCtrl->mPAnimSequence->mPAnmFrameArray[index];
        return 1;
    }
    return 0;
}

NNSG2dAnimDataSRT *NNS_G2dGetAnimCtrlCurrentElement(NNSG2dCellAnimation *pAnimCtrl) {
    return (NNSG2dAnimDataSRT *) pAnimCtrl->mPCurrent->mPContent;
}

u32 NNS_G2dTickAnimCtrl(NNSG2dCellAnimation *pAnimCtrl, s32 frames) {
    u32 changedFrame;
    s32 atEdge;
    NNSG2dAnimFrameData *next;
    u16 frameIdx;
    s32 *currentTime;

    changedFrame = 0;
    if (pAnimCtrl->mActive != 1) {
        return 0;
    }
    pAnimCtrl->mCurrentTime += Abs(MUL_FIXED12_ROUNDED(pAnimCtrl->mSpeed, frames));
    currentTime = &pAnimCtrl->mCurrentTime;
    while (ShouldAnmCtrlMoveNext_(pAnimCtrl)) {
        changedFrame = 1;
        *currentTime = *currentTime - TO_FIXED12(pAnimCtrl->mPCurrent->mFrames);
        if ((pAnimCtrl->mSpeed > 0) ^ pAnimCtrl->mReverse) {
            pAnimCtrl->mPCurrent++;
        } else {
            pAnimCtrl->mPCurrent--;
        }
        next = pAnimCtrl->mPCurrent;
        if ((pAnimCtrl->mSpeed > 0) ^ pAnimCtrl->mReverse) {
            atEdge = next >= &pAnimCtrl->mPAnimSequence->mPAnmFrameArray[pAnimCtrl->mPAnimSequence->mNumFrames];
        } else {
            atEdge =
                next <= &pAnimCtrl->mPAnimSequence->mPAnmFrameArray[pAnimCtrl->mPAnimSequence->mLoopStartFrameIdx] - 1;
        }
        if (atEdge) {
            SequenceEdgeHandle_(pAnimCtrl);
        }
        if (pAnimCtrl->mCallbackFunctor.mType != CELL_ANIM_CALLBACK_OFF) {
            frameIdx = ((u32) pAnimCtrl->mPCurrent - (u32) pAnimCtrl->mPAnimSequence->mPAnmFrameArray) >> 3;
            CallbackFuncHandling_(pAnimCtrl, frameIdx);
        }
    }
    return changedFrame;
}

u32 NNS_G2dSetAnimCtrlCurrentFrame(NNSG2dCellAnimation *pAnimCtrl, u32 index) {
    u32 result;

    result = SetAnimCtrlCurrentFrameImpl_(pAnimCtrl, index);
    if (result != 0) {
        pAnimCtrl->mCurrentTime = 0;
    }
    return result;
}

u16 NNS_G2dGetAnimCtrlCurrentFrame(const NNSG2dCellAnimation *pAnimCtrl) {
    return ((u32) pAnimCtrl->mPCurrent - (u32) pAnimCtrl->mPAnimSequence->mPAnmFrameArray) /
           sizeof(NNSG2dAnimFrameData);
}

void NNS_G2dInitAnimCtrl(NNSG2dCellAnimation *pAnimCtrl) {
    NNS_G2dInitAnimCallBackFunctor(&pAnimCtrl->mCallbackFunctor);
    pAnimCtrl->mPCurrent = 0;
    pAnimCtrl->mReverse = 0;
    pAnimCtrl->mActive = 1;
    pAnimCtrl->mCurrentTime = 0;
    pAnimCtrl->mSpeed = FIXED12_UNIT;
    pAnimCtrl->mOverriddenPlayMode = CELL_ANIM_PLAY_FROM_SEQUENCE;
    pAnimCtrl->mPAnimSequence = 0;
}

void NNS_G2dInitAnimCallBackFunctor(NNSG2dCallBackFunctor *pCallBack) {
    pCallBack->mType = CELL_ANIM_CALLBACK_OFF;
    pCallBack->mParam = 0;
    pCallBack->mFunc = 0;
    pCallBack->mFrameIdx = 0;
}
