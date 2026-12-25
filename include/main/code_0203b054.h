#pragma once

#include "types.h"

struct Unk0210bc6c;
struct BeatEggPiece;

struct BeatEggPiece {
    /* 0 */ struct Unk0210bc6c *mSprite;
    /* 4 */ u16 mAngle;
    /* 6 */ s16 mRadius;
};

extern struct BeatEggPiece gBeatEggPieces[4];

void BeatEggPlay(void);
