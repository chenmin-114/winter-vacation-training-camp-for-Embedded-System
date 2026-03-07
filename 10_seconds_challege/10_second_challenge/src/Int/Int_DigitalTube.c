#include "Int_DigitalTube.h"
#include <STC89C5xRC.H>

// 数字0-f的编码
static u8 s_codes[16] = {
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

static u8 s_buffer[8];

void Int_DigitalTube_Init()
{
    SMG_EN = 0;
    LED_EN = 0;
}

/**
 * @brief 内部方法，让数码管某一位显示特定数字
 *
 * @param position 片选, 从左到右[0-7]
 * @param num_code 显示想要的数字编码
 */
static void Int_DigitalTube_DisplaySingle(u8 position, u8 num_code)
{
    P0 = 0x00;
    // 位选：P15 P14 P13
    position=position^0x07;

    position <<= 2;
    P2 &= 0xe3;
    P2 |= position;


    // 段选：P0
    P0 = num_code;
}

void Int_DigitalTube_DisplayNum(u32 num)
{
    u8 i;
    for (i = 0; i < 8; i++) {
        s_buffer[i] = 0x00;
    }

    if (num == 0) {
        s_buffer[7] = s_codes[0];
        return;
    }
    
    //从右往左显示,1-16
    i = 7;
    while (num > 0) {
        s_buffer[i] = s_codes[num % 10];
        num /= 10;
        i--;
    }

    // // 从右往左显示,0-f
    // s_buffer[7] = s_codes[num-1];
}

void Int_DigitalTube_DisplayTime(u32 time)
{
    u8 i;
    static u8 pos[6]={0,1,3,4,6,7};
    for (i = 0; i < 8; i++) {
        s_buffer[i] = s_codes[0];
    }
    // for (i = 5; i >= 0; i--) {
    //     s_buffer[pos[i]] = s_codes[time % 10];
    //     time /= 10;
    // }
    i=5;
    if(time>6000){
        time=time/3*5+time%6000;
    }
    while(time>0 && i>=0){
        s_buffer[pos[i]] = s_codes[time % 10];
        time /= 10;
        i--;
    }
    s_buffer[2] = 0x40;
    s_buffer[5] = 0x40;

}

void Int_DigitalTube_Refresh()
{
    u8 i;
    for (i = 0; i < 8; i++) {
        Int_DigitalTube_DisplaySingle(i, s_buffer[i]);
        Com_Util_Delay1ms(1);
    }
}

