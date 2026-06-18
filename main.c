#include "LPC213x.h"
#include "Target.h"
#include "irq.h"
#include "define.h"
#include "Global.h"
#include "Timer.h"
#include "Uart.h"
#include "LCD.h"
#include "string.h"
#include "adc.h"
#include "eint.c"

char LimitEx='N';
char LCStatus='L';
char fall,a1,a2;
int Count123,lungCapa; 
 int j;
 int setP=1000;
char DataBuffer[1000];
extern char first;
long payloadDataS[5] = {0};
long payloadDataB[32] = {0};
char checksum=0,generatedchecksum=0;
char jj;
unsigned int Raw_data,Poorquality,Plength,Eye_Enable=0,On_Flag=0,Off_Flag=1 ;
unsigned int aj=0,n=0;
long Temp,Avg_Raw,Temp_Avg;

char ii;

//-------------

char icount1,icount2,mode;

unsigned int Temperature,X2,Y2,Z2,count,X1,Y1,Z1;
unsigned char FLEX1,FLEX2,bit1,bit2;
unsigned char PulChk,com,kflag,Random,DispBit,PassOk;
unsigned char ActPul,countP,kflag1,key,kcnt;



unsigned char str[10];
unsigned char Buff[10];
unsigned int Temperature,Temp1,Temp2,Temp3,Volt1,Volt2,Volt3,Curr,TotalVolt;
extern volatile unsigned char Second1,Second2;

	uint8  temp,scan;
	uint8 RecBit,recBit,recBit1;
	
	uint8 i;
BYTE RxFlag1=0,Rxcnt1=0;

//extern DWORD UART0Count;
BYTE RxFlag,Rxcnt;
extern BYTE UART0Buffer[UART_BUFSIZE];
//extern BYTE UART1Count;
//extern BYTE UART1Buffer[UART_BUFSIZE];
extern int Uart0Count,UART1Count;


void ReadTemp()
{				
	ADC0Value[1] = 0;
	ADC0Value[1] = ADC0Read(1);
	Temp1=(unsigned int)ADC0Value[1];
 
   	Delay(2000);
	ADC0Value[2] = 0;
	ADC0Value[2] = ADC0Read(2);
	Temp2=(unsigned int)ADC0Value[2];

   	Delay(2000);
	ADC0Value[3] = 0;
	ADC0Value[3] = ADC0Read(3);
	Temp3=(unsigned int)ADC0Value[3];
 	LCD_DisplayString(1,1,"T1:     T2:");	
 	LCD_DisplayString(1,1,"T3:    ");
	dispnum(Temp1,4,7,6,1);
	dispnum(Temp2,12,15,14,1);
	dispnum(Temp3,4,7,6,2);

	   
}

void ReadVolt()
{				
	ADC0Value[7] = 0;
	ADC0Value[7] = ADC0Read(7);
	Volt1=(unsigned int)ADC0Value[7];
 
   	Delay(2000);
	ADC1Value[0] = 0;
	ADC1Value[0] = ADC1Read(0);
	Volt2=(unsigned int)ADC1Value[0];

   	Delay(2000);
	ADC1Value[2] = 0;
	ADC1Value[2] = ADC1Read(2);
	Volt3=(unsigned int)ADC1Value[2];
 	LCD_DisplayString(1,1,"V1:     V2:");	
 	LCD_DisplayString(1,1,"V3:    ");
	dispnum(Volt1,4,7,6,1);
	dispnum(Volt2,12,15,14,1);
	dispnum(Volt3,4,7,6,2);

	   
}
void ReadCurrent()
{
	Delay(2000);
	ADC1Value[3] = 0;
	ADC1Value[3] = ADC1Read(3);
	Curr=(unsigned int)ADC1Value[3];
 	LCD_DisplayString(1,1,"I:     ");
	dispnum(Curr,4,7,6,1);
}
void main ( void )
{	
	PINSEL0 = 0x00000000;
	PINSEL1 = 0x00000000;
	init_VIC();
	init_timer0();
	enable_timer(0);
	RELAY1_DIR;
	RELAY2_DIR
	RELAY1_LOW;
	RELAY2_LOW;
	 ADCInit( ADC_CLK );
	UART0Init(9600);
	UART1Init(9600);
	LCD_Init();
	LCD_CursorOff();
	LCD_Clear();	
	LCD_DisplayString(1,1,"Battery  ");
	LCD_DisplayString(2,1,"  Monitoring");
	Delay(5000);
	UART1Count=0;		
	RecBit=0;		
	RxFlag = 0 ;
	Rxcnt = 0 ;
	Second2=0;
	RxFlag1=0;
	Rxcnt1=0;
	mode=1;
	scan=0;
while(1)
{

	if(Second1>=1)
	{
		if(scan==0)
		{
			ReadTemp();
			scan=1;
		}
		else if(scan==1)
		{
			ReadVolt();
			scan=2;
		}
		else if(scan==2)
		{
			ReadCurrent();
			scan=3;
		}
		else if(scan==3)
		{
	 		
			TotalVolt=Volt1+Volt2+Volt3;
			if(TotalVolt >= 126)  //12.6V
			{
				LCD_Cursor(2,1);
				LCD_DisplayString(2,1,"Discharging battery");
				RELAY1_LOW;
				RELAY2_HIGH;
			}
			else if(TotalVolt < 111) //11.1 
			{
				LCD_Cursor(2,1);
				LCD_DisplayString(2,1,"Charging battery");
				RELAY2_LOW;
				RELAY1_HIGH;				

			}
		}

		Second1=0;
	
	}
	
		 		
}		  

}
	 
			
   	
	

		