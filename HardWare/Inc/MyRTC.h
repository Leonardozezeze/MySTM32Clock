#ifndef __MYRTC_H
#define __MYRTC_H
#include "stm32f10x.h"
#include "My_Time.h"
void MyRTC_Init(void);
void mst_DefaultInit(mst* tm);
extern const char* WEEKDAY[7];
#endif