#include<lpc21xx.h>
#include "delay.h"
#define DATA 0xFF
#define RS 1<<8
#define E 1<<9
void LCD_INIT(void);
void LCD_CMD(unsigned char);
void LCD_DATA(unsigned char);
void LCD_STRING(unsigned char*);
void LCD_INTEGER(int);
int a;
void EINT0(void) __irq
{
EXTINT=0x01;
T0PR=6-1;
T0TCR=0x01;
a=T0PC;
if(a==0)
a=6;
VICVectAddr=0;
}
int main()
{
unsigned int count=0;
LCD_INIT();
PINSEL1=0x01;
VICIntSelect=0;
VICVectCntl0=(0X20)|14;
VICVectAddr0=(unsigned long)EINT0;
EXTMODE=0x01;
EXTPOLAR=0x00;
VICIntEnable=1<<14;
while(1)
{
LCD_CMD(0x80);
LCD_STRING("ROLL-DICE");
LCD_CMD(0x8A);
LCD_STRING("COUNT");
LCD_CMD(0xC0);
LCD_INTEGER(a);
LCD_CMD(0xCe);
LCD_INTEGER(count);
if((IOPIN0&1<<16)==0)
{
delay(250);
count++;
}
}
}
 void LCD_INIT(void)
 {
 IODIR0=DATA|RS|E;
 LCD_CMD(0x01);
 LCD_CMD(0x02);
 LCD_CMD(0x0C);
 LCD_CMD(0x38);
 LCD_CMD(0x80);
 }
 void LCD_CMD(unsigned char cmd)
 {
 IOCLR0=DATA;
 IOSET0=cmd;
 IOCLR0=RS;
 IOSET0=E;
 delay(2);
 IOCLR0=E;
 }
 void LCD_DATA(unsigned char d)
 {
 IOCLR0=DATA;
 IOSET0=d;
 IOSET0=RS;
 IOSET0=E;
 delay(2);
 IOCLR0=E;
 }
 void LCD_STRING(unsigned char*s)
 {
 while(*s)
 {
  LCD_DATA(*s++);
  }
  }
void LCD_INTEGER(int n)
{
unsigned char arr[50];
signed char i=0;
if(n==0)
{
LCD_DATA('0');
}
else
{
if(n<0)
{
LCD_DATA('-');
n=-n;
}
while(n>0)
{
	arr[i++]=n%10;
	n=n/10;
	}
	for(i=i-1;i>=0;i--)
	LCD_DATA(arr[i]+48);
	}
	}




