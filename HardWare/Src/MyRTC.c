#include "MyRTC.h"
void define_start(mst* start_time)
{
    start_time->hour=3;
    start_time->min=27;
    start_time->sec=0;
    start_time->mday=16;
    start_time->month=2-1;
    start_time->year=2026-1970;
    start_time->OffSet=8;
}
void MyRTC_Init(void)
{
    RCC_APB1PeriphClockCmd(RCC_APB1Periph_PWR|RCC_APB1Periph_BKP,ENABLE);
    PWR_BackupAccessCmd(ENABLE);
    if(BKP_ReadBackupRegister(BKP_DR1)!=0xA5A5)
    {
        RCC_LSEConfig(RCC_LSE_ON);
        while(RCC_GetFlagStatus(RCC_FLAG_LSERDY)==RESET);

        RCC_RTCCLKConfig(RCC_RTCCLKSource_LSE);
        RCC_RTCCLKCmd(ENABLE);
        RTC_WaitForSynchro();
        RTC_WaitForLastTask();
        RTC_SetPrescaler(32768-1);
        RTC_WaitForLastTask();
        mst start_time;
        define_start(&start_time);
        RTC_SetCounter(mmktime(&start_time));
        RTC_WaitForLastTask();
        BKP_WriteBackupRegister(BKP_DR1,0xA5A5);
    }
    else
    {
        RTC_WaitForSynchro();
        RTC_WaitForLastTask();
    }
}
