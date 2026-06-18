/* LPC21XX Peripheral Registers	*/
#include "LPC214x.h"
#include "Types.h"
#include "Target.h"
#include "Irq.h"
#include "Global.h"
#include "Timer.h"
#include "define.h"
//#define KDEB 200
char respBit=0;
extern unsigned char key,kcnt,keyrel;
extern int count1;
extern unsigned  char  kflag,AccReason,abc;
extern BYTE RxFlag,Rxcnt;
extern BYTE RxFlag1,Rxcnt1;
extern char respPul,com1,respChk,sflag;
unsigned int kcnt1;
extern unsigned char key,keyrel;
extern unsigned  char  kflag;
extern unsigned char PulChk,com,kflag1,Random,DispBit;
extern unsigned char ActPul;
extern unsigned int count;

extern  char falseIntflag; 
extern  char parityflag,WiegandDataFlag;
extern  unsigned char rfcounter,tout;
extern  unsigned long wiegand_data,wiegandnum,wno;




//extern  unsigned long wiegand_data,wiegandnum,wno;

uint64 MS_TIMER = 0;
volatile unsigned char Second1,Second2;
unsigned int delaycnt,MS_TIMER1=0;

/**
 ******************************************************************************
 **
 **	Function Name		: Timer0Handler
 **
 **	Description			: None 
 **
 **	Passed Parameters	: None
 **
 **	Modified Data		: None
 **
 **	Return Value		: None
 **
 ******************************************************************************
 */
void Timer0Handler( void ) __irq 
{  
	T0IR = 1;			/* clear interrupt flag */
    IENABLE;			/* handles nested interrupt */

	MS_TIMER++;
	MS_TIMER1++;
	if(MS_TIMER1 >= 1000){Second1++;MS_TIMER1=0;Second2++;}	
	delaycnt++;
	//UART0 Timeout
	if(RxFlag && Rxcnt)	Rxcnt--;
	if(RxFlag1 && Rxcnt1)	Rxcnt1--;
	
    IDISABLE;
    VICVectAddr = 0;    /* Acknowledge Interrupt */
}

/**
 ******************************************************************************
 **
 **	Function Name		: Timer1Handler
 **
 **	Description			: None 
 **
 **	Passed Parameters	: None
 **
 **	Modified Data		: None
 **
 **	Return Value		: None
 **
 ******************************************************************************
 */
void Timer1Handler( void ) __irq 
{  
    T1IR = 1;			/* clear interrupt flag */
    IENABLE;			/* handles nested interrupt */

    IDISABLE;
    VICVectAddr = 0;		/* Acknowledge Interrupt */
}

/**
 ******************************************************************************
 **
 **	Function Name		: enable_timer
 **
 **	Description			: None 
 **
 **	Passed Parameters	: None
 **
 **	Modified Data		: None
 **
 **	Return Value		: None
 **
 ******************************************************************************
 */
void enable_timer( uint8 timer_num )
{
    if ( timer_num == 0 )
    {
		T0TCR = 1;
    }
    else
    {
		T1TCR = 1;
    }
    return;
}

/**
 ******************************************************************************
 **
 **	Function Name		: disable_timer
 **
 **	Description			: None 
 **
 **	Passed Parameters	: None
 **
 **	Modified Data		: None
 **
 **	Return Value		: None
 **
 ******************************************************************************
 */
void disable_timer( uint8 timer_num )
{
    if ( timer_num == 0 )
    {
		T0TCR = 0;
    }
    else
    {
		T1TCR = 0;
    }
    return;
}

/**
 ******************************************************************************
 **
 **	Function Name		: reset_timer
 **
 **	Description			: None 
 **
 **	Passed Parameters	: None
 **
 **	Modified Data		: None
 **
 **	Return Value		: None
 **
 ******************************************************************************
 */
void reset_timer( uint8 timer_num )
{
    uint64 regVal;

    if ( timer_num == 0 )
    {
		regVal = T0TCR;
		regVal |= 0x02;
		T0TCR = regVal;
    }
    else
    {
		regVal = T1TCR;
		regVal |= 0x02;
		T1TCR = regVal;
    }
    return;
}

/**
 ******************************************************************************
 **
 **	Function Name		: init_timer0
 **
 **	Description			: None 
 **
 **	Passed Parameters	: None
 **
 **	Modified Data		: None
 **
 **	Return Value		: None
 **
 ******************************************************************************
 */
uint8 init_timer0( void ) 
{
    T0MR0 = INTERVAL_1MS;	/* 10mSec = 150.000-1 counts */
    T0MCR = 3;			/* Interrupt and Reset on MR0 */
    if ( install_irq( TIMER0_INT, (void *)Timer0Handler ) == FALSE )
    {
		return (FALSE);
    }
    else
    {
		return (TRUE);
    }
}

/**
 ******************************************************************************
 **
 **	Function Name		: init_timer1
 **
 **	Description			: None 
 **
 **	Passed Parameters	: None
 **
 **	Modified Data		: None
 **
 **	Return Value		: None
 **
 ******************************************************************************
 */
uint8 init_timer1( void ) 
{
    T1MR0 = INTERVAL_1MS;	/* 10mSec = 150.000-1 counts */
    T1MCR = 3;			/* Interrupt and Reset on MR0 */
    if ( install_irq( TIMER1_INT, (void *)Timer1Handler ) == FALSE )
    {
		return (FALSE);
    }
    else
    {
		return (TRUE);
    }
}

/**
 ******************************************************************************
 **
 **	Function Name		: Delay
 **
 **	Description			: None 
 **
 **	Passed Parameters	: None
 **
 **	Modified Data		: None
 **
 **	Return Value		: None
 **
 ******************************************************************************
 */
void Delay( uint64 Delaytime )
{
	uint64 Delay;
	
	Delay = Delaytime + delaycnt;
	while( Delay != delaycnt);
	
	return;
}