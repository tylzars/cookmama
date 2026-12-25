#pragma once

#include "types.h"

struct Picture;
struct BeatEggPiece;

struct BeatEggPiece {
    /* 0 */ struct Picture *mSprite;
    /* 4 */ u16 mAngle;
    /* 6 */ s16 mRadius;
};

extern struct BeatEggPiece gBeatEggPieces[4];

void BeatEggPlay(void);
