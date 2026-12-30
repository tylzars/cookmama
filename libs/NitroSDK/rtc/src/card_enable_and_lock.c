#include "card_enable_and_lock.h"

s32 RTC_GetDayOfWeek(RTCDate *date) {
    s32 year = date->mYear + 2000;
    s32 shiftedMonth = date->mMonth - 2;
    s32 day = date->mDay;
    s32 century;
    s32 yearInCentury;
    s32 total;

    if (shiftedMonth < 1) {
        year--;
        shiftedMonth += 12;
    }
    century = year / 100;
    yearInCentury = year % 100;
    total = day + (26 * shiftedMonth - 2) / 10 + yearInCentury + yearInCentury / 4 + century / 4 + century * 5;
    return total % 7;
}
