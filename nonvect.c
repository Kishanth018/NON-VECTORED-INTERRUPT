#include<lpc21xx.h>
#include"delay.h"
#define LED1 1<<17
#define LED2 1<<18
#define SW1 14
#define SW2 15
void Non_vect_isr(void)__irq
{
if(((VICIRQStatus>>SW1)&1)==0)
{
	EXTINT=0x01;
	IOSET0=LED1;
	delay_millisecond(5);
	IOCLR0=LED1;
}
if(((VICIRQStatus>>SW2)&1)==0)
{
	EXTINT=0x02;
	IOSET0=LED2;
	delay_millisecond(5);
	IOCLR0=LED2;
}
	VICVectAddr=0;
}
int main()
{
	int count=0;
	IODIR0=LED1|LED2;
	PINSEL1=1<<0;
	PINSEL0=1<<29;
	VICIntSelect=0;
	VICDefVectAddr=(unsigned long)Non_vect_isr;
	EXTMODE=0x03;
	EXTPOLAR=0x00;
	VICIntEnable=1<<14|1<<15;
	while(1)
	{
		count++;
	}
}