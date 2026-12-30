#include "graphics/shape_drawing.h"
#include "geometry_engine_init_and_clear.h"
#include "textured_quad_drawing.h"

#define SHAPE_FREE 4

#define SHAPE_LINE 1
#define SHAPE_RECT 2

s8 *gMainBrightnessPointer;
struct Shape *gShapesPointer;

struct Shape gShapes[4];

void InitShapePointers(void) {
    gShapesPointer = gShapes;
    gShapesStart = gShapes;
    gMainBrightnessPointer = &gMainBrightness;
}

void DrawAllShapes(void) {
    s32 index;
    struct Shape *shape;

    G3X_Reset();
    index = 0;
    *(volatile s32 *) 0x4000440 = index;
    *(volatile s32 *) 0x4000454 = index;
    *(volatile s32 *) 0x4000440 = 2;
    *(volatile s32 *) 0x4000454 = index;
    shape = gShapes;
    *(volatile s32 *) 0x4000444 = index;
    do {
        if (shape->mKind != 0) {
            DrawShape(shape);
        }
        index++;
        shape++;
    } while (index < 4);
    *(volatile s32 *) 0x4000448 = 1;
    SetupOrthoProjection();
}

static inline void SendVertex16(s16 x, s16 y, s16 z) {
    *(volatile u32 *) 0x400048c = (u32) ((u16) x | ((u16) y << 0x10));
    *(volatile s32 *) 0x400048c = (u16) z;
}

void DrawShape(struct Shape *shape) {
    s16 left;
    s16 top;
    s16 right;
    s16 bottom;

    if (IsShapeDrawable(shape) != 0) {
        *(volatile s32 *) 0x40004a4 = (shape->mAlpha << 0x10) | ((shape->mPolygonId << 0x18) | 0xc0);
        left = (shape->mLeft - 0x80 << 0xc) / 0x80;
        top = (0x60 - shape->mTop << 0xc) / 0x60;
        right = (shape->mRight - 0x80 << 0xc) / 0x80;
        bottom = (0x60 - shape->mBottom << 0xc) / 0x60;
        switch (shape->mKind) {
            case SHAPE_LINE:
                *(volatile s32 *) 0x4000500 = 0;
                *(volatile s32 *) 0x4000480 = shape->mTopLeftColor;
                SendVertex16(left, top, 0);
                *(volatile s32 *) 0x4000480 = shape->mTopRightColor;
                SendVertex16(right, bottom, 0);
                *(volatile s32 *) 0x4000480 = 0;
                SendVertex16(left, top, 1);
                *(volatile s32 *) 0x4000504 = 0;
                break;
            case SHAPE_RECT:
                *(volatile s32 *) 0x4000500 = 1;
                *(volatile s32 *) 0x4000480 = shape->mTopLeftColor;
                SendVertex16(left, top, 0);
                *(volatile s32 *) 0x4000480 = shape->mTopRightColor;
                SendVertex16(right, top, 0);
                *(volatile s32 *) 0x4000480 = shape->mBottomRightColor;
                SendVertex16(right, bottom, 0);
                *(volatile s32 *) 0x4000480 = shape->mBottomLeftColor;
                SendVertex16(left, bottom, 0);
                *(volatile s32 *) 0x4000504 = 0;
                break;
        }
    }
    if ((shape->mFlags & SHAPE_FREE) == 0) {
        return;
    }
    FreeShapeAndClearPointer(&shape);
}
