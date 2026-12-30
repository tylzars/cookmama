#include "sound_archive_info_and_file_access.h"
#include "current_sound_archive.h"

NNSSndArc *NNS_SndArcSetCurrent(NNSSndArc *arc) {
    NNSSndArc *previousArc = sCurrent;

    sCurrent = arc;
    return previousArc;
}
