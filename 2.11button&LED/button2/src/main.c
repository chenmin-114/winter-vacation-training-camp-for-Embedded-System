#include <STC89C5xRC.H>
#include <INTRINS.H>

void Delay_nms(int n)	//@11.0592MHz
{
	unsigned char data i, j;

	while(n--){
		_nop_();
		i = 2;
		j = 199;
		do
		{
			while (--j);
		} while (--i);
	}
}



void main(){
	P0=0x00;
	while(1){

		if(P30==0){
			Delay_nms(20);
			if(P30==0){
				while(P30==0);
				P21=~P21;
			}
		}

        if(P31==0){
            Delay_nms(20);
            if(P31==0){
                while(P31==0);
                P20=~P20;
            }
        }

        if(P32==0){
            Delay_nms(20);
            if(P32==0){
                while(P32==0);
                P22=~P22;
            }
        }

        if(P33==0){
            Delay_nms(20);
            if(P33==0){
                while(P33==0);
                P23=~P23;
            }
        }
	}
}
