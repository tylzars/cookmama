#include "main/code_02071790.h"

void ReleaseCaption(void);
void DeleteAllTexts(void);
void FreeAllPictures(void);
void SauteRelease(void);

void SauteExit(void) {
    ReleaseCaption();
    DeleteAllTexts();
    FreeAllPictures();
    SauteRelease();
}
