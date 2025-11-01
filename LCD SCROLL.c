#include<lpc21xx.h>
#include "delay.h"
#define DATA 0xFF
#define RS 1<<8
#define E 1<<9
void LCD_INIT(void);
void LCD_CMD(unsigned char);
void LCD_DATA(unsigned char);
void LCD_STRING(unsigned char*);
int main()
{
LCD_INIT();
while(1)
{
   LCD_CMD(0x80);
   LCD_STRING("SURIYA");
   delay(500);
   LCD_CMD(0x18);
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




