#include "Int_KeyMatrix.h"
#include <STC89C5xRC.H>

u8 Int_KeyMatrix_CheckSW()
{
    u8 i, j;
    // u8 lines[4]   = {0xef, 0xdf, 0xbf, 0x7f};
    // u8 columns[4] = {0x01, 0x02, 0x04, 0x08};
    u8 columns[4] = {0x08, 0x04, 0x02, 0x01};
    u8 lines[4]   = {0x7f, 0xbf, 0xdf, 0xef};

    for (i = 0; i < 4; i++) {
        P1 = lines[i];
        for (j = 0; j < 4; j++) {
            if ((P1 & columns[j]) == 0x00) {
                Com_Util_Delay1ms(10);
                if ((P1 & columns[j]) == 0x00) {
                    while ((P1 & columns[j]) == 0x00);
                    return 1+j + 4 * i;

                }
            }
        }
    }
    return 0;
}