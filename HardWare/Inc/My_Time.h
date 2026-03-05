#ifndef __MY_TIME_H
#define __MY_TIME_H
#include <stdint.h>
#define DEFAUT_OFFSET 8
typedef struct
{
    uint8_t year;
    int8_t month;
    int8_t mday;
    uint16_t yday;
    uint8_t wday;
    int8_t hour;
    uint8_t min;
    uint8_t sec;
    uint8_t OffSet;
}mst;
void Get_WholeTime(uint32_t nt, mst *ntm);
void Get_PatTime(uint32_t nt, mst *ntm);
uint32_t mmktime(mst* ntm);
#endif
