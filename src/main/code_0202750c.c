#include "main/code_0202750c.h"
#include "main/code_02000b44.h"
#include "main/code_020187d8.h"
#include "main/code_020194b8.h"
#include "main/code_0201c078.h"
#include "main/code_0201f1a4.h"
#include "main/code_02025e9c.h"
#include "main/code_0202692c.h"
#include "main/code_02026d38.h"
#include "main/code_02027b44.h"
#include "main/code_0202ae20.h"
#include "main/code_0202c648.h"
#include "main/code_0202ec14.h"
#include "main/code_0206e6a4.h"

void (*gOpeningNextScene)();

void AdvanceOpening(void) {
    struct OpeningWork *work;
    s32 state;
    s32 caseNumber;
    s32 fadeFrames;
    s32 fadeOutFrames;
    s32 fadeInFrames;
    s32 logoFrames;
    s32 halfScroll;
    s32 subScroll;
    s32 revealFrames;
    s32 scroll;
    s32 nextHalf;
    s32 nextSub;
    s32 outcome;

    GetPressedTouch();
    work = GetCurrentTask();
    GetCooking();
    state = work->mState;
    caseNumber = state + 3;
    switch (caseNumber) {
        case 3:
            gOpeningState = 1;
            OpeningLoadBg(2);
            OpeningLoadBg(1);
            *(volatile s32 *) 0x4001000 = (*(volatile s32 *) 0x4001000 & ~0x1f00) | 0x800;
            *(volatile s32 *) 0x4000000 = (*(volatile s32 *) 0x4000000 & ~0x1f00) | 0x800;
            *(volatile s32 *) 0x400101c = 0;
            work->mState = work->mState + 1;
            break;
        case 4:
            work->mStateFrames = work->mStateFrames + 1;
            fadeFrames = work->mStateFrames;
            if (fadeFrames % 3 != 0) {
                return;
            }
            if (AdvanceScreenFadeIn(3) == 0) {
                work->mStateFrames = 0;
                work->mState = -3;
            }
            break;
        case 0:
            work->mStateFrames = work->mStateFrames + 1;
            if (work->mStateFrames > 0x3c) {
                work->mStateFrames = 0;
                work->mState = -2;
            }
            break;
        case 1:
            work->mStateFrames = work->mStateFrames + 1;
            fadeOutFrames = work->mStateFrames;
            if (fadeOutFrames % 4 != 0) {
                return;
            }
            if (AdvanceFadeOut() != 0x10) {
                return;
            }
            work->mStateFrames = 0;
            OpeningLoadBg(0);
            *(volatile s32 *) 0x4000000 = (*(volatile s32 *) 0x4000000 & ~0x1f00) | 0x800;
            *(volatile s32 *) 0x400001c = 0;
            work->mState = -1;
            break;
        case 2:
            work->mStateFrames = work->mStateFrames + 1;
            fadeInFrames = work->mStateFrames;
            if (fadeInFrames % 4 != 0) {
                return;
            }
            if (AdvanceScreenFadeIn(FADE_SCREEN_MAIN) == 0) {
                work->mStateFrames = 0;
                work->mState = 4;
            }
            break;
        case 5:
            work->mState = state + 1;
            break;
        case 6:
            work->mStateFrames = work->mStateFrames + 1;
            logoFrames = work->mStateFrames;
            if (logoFrames % 3 != 0) {
                return;
            }
            if (AdvanceScreenFadeIn(FADE_SCREEN_MAIN) != 0) {
                return;
            }
            work->mStateFrames = 0;
            work->mState = work->mState + 1;
            break;
        case 7:
            work->mStateFrames = work->mStateFrames + 1;
            if (work->mStateFrames <= 0x3c) {
                return;
            }
            work->mStateFrames = 0;
            work->mState = work->mState + 1;
            break;
        case 8:
            if (AdvanceFadeOut() != 0x10) {
                return;
            }
            gOpeningScrollY = 0x24;
            OpeningLoadBg(3);
            if (gCompletionFlags != 0) {
                OpeningLoadBg(5);
            } else {
                OpeningLoadBg(4);
            }
            OpeningLoadBg(6);
            OpeningLoadBg(7);
            *(volatile s32 *) 0x4000000 = (*(volatile s32 *) 0x4000000 & ~0x1f00) | 0x1b00;
            *(volatile s32 *) 0x4000014 = 0x1ff0000 & (gOpeningScrollY << 0x10);
            halfScroll = gOpeningScrollY;
            *(volatile s32 *) 0x400001c = 0x1ff0000 & (halfScroll / 2 << 0x10);
            *(volatile s32 *) 0x4001000 = (*(volatile s32 *) 0x4001000 & ~0x1f00) | 0x1800;
            subScroll = gOpeningScrollY;
            *(volatile s32 *) 0x400101c = 0x1ff0000 & (subScroll / 2 << 0x10);
            work->mStateFrames = 0;
            work->mState = 6;
            AddTask(AdvanceOpeningPictures, 0x10);
            AddTask(AdvanceCompletionPictures, 0x10);
            PlayMusic(0);
            break;
        case 9:
            work->mStateFrames = work->mStateFrames + 1;
            revealFrames = work->mStateFrames;
            if (revealFrames % 3 != 0) {
                return;
            }
            if (AdvanceScreenFadeIn(3) != 0) {
                return;
            }
            work->mStateFrames = 0;
            gOpeningState = 2;
            work->mState = work->mState + 1;
            break;
        case 0xa:
            if (gOpeningState != 3) {
                return;
            }
            work->mStateFrames = 0;
            gOpeningState = 4;
            work->mState = work->mState + 1;
            break;
        case 0xb:
            scroll = gOpeningScrollY - 1;
            gOpeningScrollY = scroll;
            *(volatile s32 *) 0x4000014 = 0x1ff0000 & (scroll << 0x10);
            nextHalf = gOpeningScrollY;
            *(volatile s32 *) 0x400001c = 0x1ff0000 & (nextHalf / 2 << 0x10);
            nextSub = gOpeningScrollY;
            *(volatile s32 *) 0x400101c = 0x1ff0000 & (nextSub / 2 << 0x10);
            if (gOpeningScrollY > 0) {
                return;
            }
            work->mStateFrames = 0;
            gOpeningState = 5;
            work->mState = work->mState + 1;
            break;
        case 0xc:
            if (gOpeningState != 7) {
                return;
            }
            PlaySoundEffect(9);
            *(volatile s32 *) 0x4001000 = (*(volatile s32 *) 0x4001000 & ~0x1f00) | 0x1c00;
            *(volatile s32 *) 0x4001018 = 0x40000;
            gOpeningState = 8;
            work->mStateFrames = 0;
            work->mState = 0xa;
            break;
        case 0xd:
            work->mStateFrames = work->mStateFrames + 1;
            if (work->mStateFrames <= 0x3c) {
                return;
            }
            AddTask(AdvanceOpeningButton, 0xff01);
            AddTask(AdvanceOpeningFade, 0xff01);
            work->mStateFrames = 0;
            work->mState = 0xb;
            break;
        case 0xe:
            outcome = gOpeningOutcome;
            if (outcome == 0) {
                return;
            }
            if (outcome == 1) {
                gOpeningOutcome = 0;
                gOpeningNextScene = TitleMenuInit;
                work->mState = 0x63;
                return;
            }
            gOpeningOutcome = 0;
            work->mStateFrames = 0;
            work->mState = work->mState + 1;
            StopMusicEx(0x78);
            break;
        case 0xf:
            work->mStateFrames = work->mStateFrames + 1;
            if (work->mStateFrames <= 0x3c) {
                return;
            }
            if (AdvanceFadeOut() != 0x10) {
                return;
            }
            FreeAllPictures();
            gOpeningState = 9;
            work->mStateFrames = 0;
            work->mState = work->mState + 1;
            break;
        case 0x10:
            work->mStateFrames = work->mStateFrames + 1;
            if (work->mStateFrames > 0xb4) {
                gOpeningState = 9;
                work->mState = 0;
            }
            break;
    }
}
