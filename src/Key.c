#include <reg52.h>
#include "Delay.h"

sbit k1 = P3 ^ 1;
sbit k2 = P3 ^ 0;
sbit k3 = P3 ^ 2;
sbit k4 = P3 ^ 3;

unsigned char Key()
{
    unsigned char KeyNumber = 0;
    if (k1 == 0) {
        Delay(20);
        while (k1 == 0);
        Delay(20);
        KeyNumber = 1;
    }
    if (k2 == 0) {
        Delay(20);
        while (k2 == 0);
        Delay(20);
        KeyNumber = 2;
    }
    if (k3 == 0) {
        Delay(20);
        while (k3 == 0);
        Delay(20);
        KeyNumber = 3;
    }
    if (k4 == 0) {
        Delay(20);
        while (k4 == 0);
        Delay(20);
        KeyNumber = 4;
    }

    return KeyNumber;
}
