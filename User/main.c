#include "stm32f10x.h"
#include "Delay.h"
#include "OLED.h"
#include "MyRTC.h"
mst now_time;
void Show_Time(void)
{
    Get_PatTime(RTC_GetCounter(), &now_time);
    OLED_ShowNum(1, 1, (uint16_t)now_time.year+1970, 4);
    OLED_ShowNum(1, 6, now_time.month + 1, 2);
    OLED_ShowNum(1, 9, now_time.mday, 2);
    OLED_ShowString(1,12,WEEKDAY[now_time.wday]);
    OLED_ShowNum(2, 1, now_time.hour, 2);
    OLED_ShowNum(2, 4, now_time.min, 2);
    OLED_ShowNum(2, 7, now_time.sec, 2);
    OLED_ShowNum(2,10,(32767-RTC_GetDivider())*100/32767,2);
}
int main(void)
{
    OLED_Init();
    MyRTC_Init();
    mst_DefaultInit(&now_time);
    Get_WholeTime(RTC_GetCounter(), &now_time);
    OLED_ShowString(1, 1, "xxxx>xx>xx");
    OLED_ShowString(2, 1, "xx:xx:xx.xx");
    while (1)
    {
        Show_Time();
    }
}
