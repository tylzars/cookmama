#pragma once

#include "types.h"
#include "main/code_020194b8.h"
#include "main/code_0201c690.h"

struct TitleTaskView;
struct PictureFileNames;
struct TextParams;
struct TitlePictureFileNames;

struct TitleTaskView {
    /* 00 */ void (*mUpdateCallback)();
    /* 04 */ s32 pad_04[6];
    /* 1c */ s32 mNextSceneFunc;
};

struct TitlePictureFileNames {
    /* 0 */ struct PictureFileNames mFileNames[10];
};

extern const struct TitlePictureFileNames gTitlePictureFileNames;
extern u8 gInfoD03Bg00NclrName[];
extern char *gTextStrings[][5];
extern struct TextParams gTextParams[];

void TitleMenuLoad(void);
s32 TitleMenuLoadBg(void);
s32 TitleMenuInitDisplay(void);
void TitleMenuExit(void);
void TitleMenuUpdate(void);
void TitleMenuInit(void);
struct TextParams *GetTextParams(s32 index);
struct TextParams *SetupTextParams(s32 index);
s32 CreateTextFromTable(s32 index, void *files);
