#include "Dri_Timer0.h"
#include "Int_DigitalTube.h"
#include "STC89C5xRC.H"
#include "botton.h"
#include <INTRINS.H>
#include <STC89C5xRC.H>

u8 isstart = 0;
u8 isclear = 0;

u8 isbutton1 = 0;
u8 isbutton2 = 0;
u8 isbutton3 = 0;

u32 count = 0;

u8 s_codes[16] = {
    0x3F, // 0
    0x06, // 1
    0x5B, // 2
    0x4F, // 3
    0x66, // 4
    0x6D, // 5
    0x7D, // 6
    0x07, // 7
    0x7F, // 8
    0x6F, // 9
    0x77, // A
    0x7C, // b
    0x39, // C
    0x5E, // d
    0x79, // E
    0x71, // F
};

void counter()
{

    static u8 i = 2;
    if (isstart == 1)
    {
        count++;
    }

    if (isbutton1)
    {
        isbutton1++;
        if (isbutton1 == 10)
        {
            if (P31 == 0)
            {
                button1 = 1;
            }
            isbutton1 = 0;
        }
    }
    if (isbutton2)
    {
        isbutton2++;
        if (isbutton2 == 10)
        {
            if (P30 == 0)
            {
                button2 = 1;
            }
            isbutton2 = 0;
        }
    }
    if (isbutton3)
    {
        isbutton3++;
        if (isbutton3 == 10)
        {
            if (P32 == 0)
            {
                button3 = 1;
            }
            isbutton3 = 0;
        }
    }

    i--;
    if (i == 0)
    {
        // Int_DigitalTube_DisplayNum(count);
        Int_DigitalTube_DisplayTime(count);
        Int_DigitalTube_Refresh();
        i = 2;
    }
}

void begain(void)
{
    isstart = 1;
    P26 = 1;
    P27 = 1;
}
void stop(void)
{
    isstart = 0;
    if (950 < count && count < 1050)
    {
        P27 = 0;
    }
    else if (850 < count && count < 1150)
    {
        P26 = 0;
        P27 = 0;
    }
}
void clear(void)
{
    count = 0;
    P26 = 1;
    P27 = 1;
}

void main()
{
    Dri_Timer0_Init();
    Int_DigitalTube_Init();
    Dri_Timer0_RegisterCallback(counter);
    button_init(0, begain);
    button_init(1, stop);
    button_init(2, clear);
    while (1)
    {
        Int_Button_Scan();
        if (P31 == 0 && !isbutton1)
        {
            isbutton1 = 1;
        }
        if (P30 == 0 && !isbutton2)
        {
            isbutton2 = 1;
        }
        if (P32 == 0 && !isbutton3)
        {
            isbutton3 = 1;
        }
    }
}
