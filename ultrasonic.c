#include<lpc21xx.h>
#include<string.h>
#include<stdio.h>
#include "4_bit.h"
void triger()
{
	IOCLR0=1<<5;
	delay_us(2);
	IOSET0=1<<5;
	delay_us(20);
	IOCLR0=1<<5;
}

int main()
{
int i;
char ar[10];
lcd_init();
IODIR0 |=1<<5;
while(1)
{
	triger();
	while((IOPIN0 &(1<<6))==0);
	T0TC=0;
	T0TCR=0X01;
	while(IOPIN0 &(1<<6));
	i=T0TC;
	i=i/54;
	sprintf(ar,"%d",i);
	cmd(0x80);
	lcd_string("distance :");
	lcd_string(ar);
	lcd_string("cm");
	delay(2000);
	cmd(0x01);
}
}
