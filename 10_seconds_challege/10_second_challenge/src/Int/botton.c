
#include <STC89C5xRC.H>
#include "botton.h"
u8 button1;
u8 button2;
u8 button3;
void (*s_botton[3])(void);

void button_init(u8 orders, void (*button_callback)(void))
{
    s_botton[orders] = button_callback;
}

void Int_Button_Scan(void)
{
    if (button1== 1)
    {
        s_botton[0]();
        button1 = 0;
    }

    if (button2 == 1)
    {
        s_botton[1]();
        button2 = 0;
    }

    if (button3 == 1)
    {
        s_botton[2]();
        button3 = 0;
    }
}