#include "Int_KeyMatrix.h"
#include "Int_DigitalTube.h"
#include <STC89C5xRC.H>

void main()
{
    u8 key;
    Int_DigitalTube_Init();
    while (1) {
        key = Int_KeyMatrix_CheckSW();
        if (key) {
            // ÊýÂë¹Ü
            Int_DigitalTube_DisplayNum(key);
        }
        Int_DigitalTube_Refresh();
    }

    // P0=0xff;
    // P22=0;
    // P23=1;
    // P24=1;
}