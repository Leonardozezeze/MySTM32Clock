#include "My_Time.h"
uint8_t mdays[12] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
const uint32_t DAY_TO_SEC = 86400;
#define START_YEAR 1970
const char *WEEKDAY[7] = {"Sun", "Mon", "Tues","Weds", "Thurs", "Fri", "Sat"};
void mst_DefaultInit(mst *tm)
{
    tm->hour = 0;
    tm->mday = 0;
    tm->min = 0;
    tm->month = 0;
    tm->OffSet = DEFAUT_OFFSET;
    tm->sec = 0;
    tm->wday = 0;
    tm->yday = 0;
    tm->year = 0;
}
uint8_t Is_LeapYear(uint16_t year)
{
    if (year % 4 == 0 && year % 100 != 0)
    {
        return 1;
    }
    else if (year % 400 == 0)
    {
        return 1;
    }
    else
    {
        return 0;
    }
}
void conv_yday(mst *ntm)
{
    ntm->yday = 0;
    if (Is_LeapYear(ntm->year))
    {
        mdays[1] = 29;
    }
    for (uint8_t i = 0; i < ntm->month; i++)
    {
        ntm->yday += mdays[i];
    }
    ntm->yday += ntm->mday;
    mdays[1] = 28;
}
uint32_t mmktime(mst *ntm)
{
    conv_yday(ntm);
    if ((!(ntm->yday)) && ((ntm->hour) < (ntm->OffSet)))
    {
        return 0;
    }
    uint8_t Ly = 0;
    for (uint8_t i = 0; i < ntm->year; i++)
    {
        if (Is_LeapYear(START_YEAR + i))
        {
            Ly++;
        }
    }
    uint16_t allday = 365 * ntm->year + Ly + ntm->yday - 1;
    uint32_t daysec = ntm->hour * 3600 + ntm->min * 60 + ntm->sec;
    return (uint32_t)allday * DAY_TO_SEC + daysec - 3600 * (ntm->OffSet);
}
void Get_WholeTime(uint32_t nt, mst *ntm)
{
    nt += (ntm->OffSet) * 3600;
    uint16_t allday = nt / DAY_TO_SEC;
    uint32_t daysec = nt % DAY_TO_SEC;
    ntm->hour = daysec / 3600;
    uint16_t minsec = daysec % 3600;
    ntm->min = minsec / 60;
    ntm->sec = minsec % 60;
    ntm->wday = (4 + allday) % 7;
    ntm->year = 0;
    while (allday >= 365)
    {
        if (Is_LeapYear(START_YEAR + ntm->year))
        {
            if (allday > 365)
            {
                allday -= 366;
            }
            else
            {
                break;
            }
        }
        else
        {
            allday -= 365;
        }
        ntm->year++;
    }
    if (Is_LeapYear(START_YEAR + ntm->year))
    {
        mdays[1] = 29;
    }
    uint8_t i = 0;
    for (i = 0; i < 12; i++)
    {
        if (allday < mdays[i])
        {
            break;
        }
        allday -= mdays[i];
    }
    ntm->month = i;
    ntm->mday = allday + 1;
    mdays[1] = 28;
}
void Get_PatTime(uint32_t nt, mst *ntm)
{
    nt += (ntm->OffSet) * 3600;
    uint32_t daysec = nt % DAY_TO_SEC;
    if (!daysec)
    {
        Get_WholeTime(nt - (ntm->OffSet) * 3600, ntm);
        return;
    }
    ntm->hour = daysec / 3600;
    uint16_t minsec = daysec % 3600;
    ntm->min = minsec / 60;
    ntm->sec = minsec % 60;
}
