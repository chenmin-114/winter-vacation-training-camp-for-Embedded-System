#ifndef __BOTTON_H__
#define __BOTTON_H__
#include "Com_Util.h"


extern u8 button1;
extern u8 button2;
extern u8 button3;


void Int_Button_Scan();

void button_init(u8 orders, void (*button_callback)(void));

#endif /* __BOTTON_H__ */


