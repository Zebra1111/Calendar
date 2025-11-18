#include <reg52.h>
#include <intrins.h>
#include <stdio.h>
#include <stdlib.h>
#include "LCD1602.h"
#include "Timer0.h"
#include "Key.h"

void Timer0_Routine();
void TimeAdd();
void TimeShow();
void TimeShow1();
void TimeSet();

unsigned char yearf = 20,
              yearl = 25, month = 1, day = 8, hour = 23, min = 59, sec = 55, week = 3;

unsigned char days_in_month[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
unsigned char KeyNum = 0, MODE = 0, Select = 0, Flash = 0;
unsigned int year = 0, days, i;

void main()
{
    LCD_Init();
    Timer0Init();
    while (1) {
        KeyNum = Key();
        if (KeyNum == 3) {
            if (MODE == 0) {
                Select = 0;
                MODE   = 1;
            } else if (MODE == 1)
                MODE = 0;
        }
        switch (MODE) {
            case 0:
                TimeShow();
                break;
            case 1:
                TimeSet();
                break;
        }
    }
}
void TimeSet()
{
    if (KeyNum == 1) {
        Select = (Select + 1) % 7;
    } else if (KeyNum == 2) {
        if (Select == 0) {
            yearf = (yearf + 1) % 100;
        } else if (Select == 1) {
            yearl = (yearl + 1) % 100;
        } else if (Select == 2) {
            month++;
            if (month > 12) month = 1;
        } else if (Select == 3) {
            day++;
            year = yearf * 100 + yearl;
            if ((year % 4 == 0 && year % 100 != 0) || (year % 400 == 0)) {
                days_in_month[1] = 29;
            } else
                days_in_month[1] = 28;
            if (day > days_in_month[month - 1]) {
                day = 1;
            }
        } else if (Select == 4) {
            if (++hour >= 24) hour = 0;
        } else if (Select == 5) {
            if (++min >= 60) min = 0;
        } else if (Select == 6) {
            if (++sec >= 60) sec = 0;
        }
    } else if (KeyNum == 4) {
        if (Select == 0) {
            if (--yearf == 0xff)
                yearf = 0;
        } else if (Select == 1) {
            if (--yearl == 0xff)
                yearl = 0;
        } else if (Select == 2) {
            if (--month == 0) month = 1;
        } else if (Select == 3) {
            if (--day == 0) day = 1;
        } else if (Select == 4) {
            if (--hour == 0xff) hour = 0;
        } else if (Select == 5) {
            if (--min == 0xff) min = 0;
        } else if (Select == 6) {
            if (--sec == 0xff) sec = 0;
        }
    }
    year = yearf * 100 + yearl;
    
    /* 输入年份之前的年份的天数贡献 */
    days = 365 * (year - 1971) + (year - 1969) / 4;
    /* 输入年份中，输入月份之前的月份的天数贡献 */
    for (i = 0; i < month - 1; ++i) {
        days += days_in_month[i];
    }
    if ((year % 400 == 0 || (year % 4 == 0 && year % 100 != 0)) && month >= 3) {
        days += 1;
    }
    /* 输入月份中的天数贡献 */
    days += day;
    // 更新日期下标
    week = (days + 4) % 7;

    TimeShow1();
}

void TimeShow1()
{
    if (Select == 0 && Flash == 1)
        LCD_ShowString(1, 1, "  ");
    else {
        LCD_ShowChar(1, 1, yearf / 10 + '0');
        LCD_ShowChar(1, 2, yearf % 10 + '0');
    }
    if (Select == 1 && Flash == 1)
        LCD_ShowString(1, 3, "  ");
    else {
        LCD_ShowChar(1, 3, yearl / 10 + '0');
        LCD_ShowChar(1, 4, yearl % 10 + '0');
    }
    if (Select == 2 && Flash == 1)
        LCD_ShowString(1, 6, "  ");
    else {
        LCD_ShowChar(1, 6, month / 10 + '0');
        LCD_ShowChar(1, 7, month % 10 + '0');
    }
    if (Select == 3 && Flash == 1)
        LCD_ShowString(1, 9, "  ");
    else {
        LCD_ShowChar(1, 9, day / 10 + '0');
        LCD_ShowChar(1, 10, day % 10 + '0');
    }
    if (Select == 4 && Flash == 1)
        LCD_ShowString(2, 1, "  ");
    else {
        LCD_ShowChar(2, 1, hour / 10 + '0');
        LCD_ShowChar(2, 2, hour % 10 + '0');
    }
    if (Select == 5 && Flash == 1)
        LCD_ShowString(2, 4, "  ");
    else {
        LCD_ShowChar(2, 4, min / 10 + '0');
        LCD_ShowChar(2, 5, min % 10 + '0');
    }
    if (Select == 6 && Flash == 1)
        LCD_ShowString(2, 7, "  ");
    else {
        LCD_ShowChar(2, 7, sec / 10 + '0');
        LCD_ShowChar(2, 8, sec % 10 + '0');
    }
}
void TimeShow()
{

    LCD_ShowChar(1, 1, yearf / 10 + '0');
    LCD_ShowChar(1, 2, yearf % 10 + '0');
    LCD_ShowChar(1, 3, yearl / 10 + '0');
    LCD_ShowChar(1, 4, yearl % 10 + '0');
    LCD_ShowChar(1, 5, '-');
    LCD_ShowChar(1, 6, month / 10 + '0');
    LCD_ShowChar(1, 7, month % 10 + '0');
    LCD_ShowChar(1, 8, '-');
    LCD_ShowChar(1, 9, day / 10 + '0');
    LCD_ShowChar(1, 10, day % 10 + '0');
    LCD_ShowString(1, 12, "W:");
    LCD_ShowChar(1, 14, week + '0');
    LCD_ShowChar(2, 1, hour / 10 + '0');
    LCD_ShowChar(2, 2, hour % 10 + '0');
    LCD_ShowChar(2, 3, ':');
    LCD_ShowChar(2, 4, min / 10 + '0');
    LCD_ShowChar(2, 5, min % 10 + '0');
    LCD_ShowChar(2, 6, ':');
    LCD_ShowChar(2, 7, sec / 10 + '0');
    LCD_ShowChar(2, 8, sec % 10 + '0');
}
void TimeAdd()
{
    sec++;
    if (sec >= 60) {
        sec = 0;
        min++;
        if (min >= 60) {
            min = 0;
            hour++;
            if (hour >= 24) {
                hour = 0;
                day++;
                week = (week + 1) % 7;
                year = yearf * 100 + yearl;
                if ((year % 4 == 0 && year % 100 != 0) || (year % 400 == 0)) {
                    days_in_month[1] = 29;
                }
                if (day > days_in_month[month - 1]) {
                    day = 1;
                    month++;
                    if (month > 12) {
                        month = 1;
                        year++;
                    }
                }
            }
        }
    }
}
void Timer0_Routine() interrupt 1
{
    static unsigned int T0Count;
    TL0 = 0x18; // 设置定时初值
    TH0 = 0xFC; // 设置定时初值
    T0Count++;
    if (T0Count == 500) Flash = !Flash; // 闪烁
    if (T0Count >= 1000) {
        T0Count = 0;
        if (MODE == 0)
            TimeAdd();
    }
}
