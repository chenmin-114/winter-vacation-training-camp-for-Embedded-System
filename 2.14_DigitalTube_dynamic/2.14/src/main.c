#include <INTRINS.H>
#include <STC89C5xRC.H>

typedef unsigned char u8;
u8 Digital_Table[] = {0x3f, 0x06, 0x5b, 0x4f, 0x66, 0x6d, 0x7d, 0x07, 0x7f, 0x6f};

void Delay_nms(int n) //@11.0592MHz
{
    unsigned char data i, j;

    while (n--)
    {
        _nop_();
        i = 2;
        j = 199;
        do
        {
            while (--j)
                ;
        } while (--i);
    }
}
void main()
{
    while (1)
    {
        int i;
        for (i = 0; i < 10; i++)
        {
            P0 = Digital_Table[i];
            Delay_nms(500);

            if (P30 == 0)
            {
                Delay_nms(20);
                if (P30 == 0)
                {
                    while (P30 == 0)
                        ;
                    P22 = ~P22;
                }
            }
            if (P31 == 0)
            {
                Delay_nms(20);
                if (P31 == 0)
                {
                    while (P31 == 0)
                        ;
                    P21 = ~P21;
                }
            }
            if (P32 == 0)
            {
                Delay_nms(20);
                if (P32 == 0)
                {
                    while (P32 == 0)
                        ;
                    P23 = ~P23;
                }
            }
            if (P33 == 0)
            {
                Delay_nms(20);
                if (P33 == 0)
                {
                    while (P33 == 0)
                        ;
                    P24 = ~P24;
                }
            }
        }
    }
}
