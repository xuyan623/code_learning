#include <reg52.h>
#define TIMS (65536-9216)

sbit led = P2^7;
unsigned int count = 0;

void Timer0() interrupt 1{
	count ++;
	if(count >= 100){
		led = ~led;
		count = 0;
	}
	TL0 = TIMS;
	TH0 = TIMS >> 8;
}


void main(){
	TMOD = 0x01;//mode1 system1 GAT10
	TR0 = 1;
	
	//10ms
	TL0 = TIMS;
	TH0 = TIMS >> 8;
	
	ET0 = 1;
	EA = 1;
	
	while(1);
}