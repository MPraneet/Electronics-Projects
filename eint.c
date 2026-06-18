/*****************************************************************************
 *   extint.c:  External interrupt API C file for NXP LPC23xx/24xx 
 *   Family Microprocessors
 *
 *   Copyright(C) 2006, NXP Semiconductor
 *   All rights reserved.
 *
 *   History
 *   2006.07.13  ver 1.00    Prelimnary version, first Release
 *
*****************************************************************************/
#include "LPC213x.h"                        /* LPC23xx/24xx definitions */
#include "types.h"
#include "irq.h"

#define TOUT  		100
char falseIntflag; 
char parityflag,WiegandDataFlag;
unsigned char rfcounter,tout;
unsigned long wiegand_data,wiegandnum,wno;

extern char icount1,icount2;

/*****************************************************************************
** Function name:		EINT0_Handler
**
** Descriptions:		external INT handler
**
** parameters:			None
** Returned value:		None
** 
*****************************************************************************/
void EINT0_Handler (void) __irq 
{
    
	
    IENABLE;	
			/* handles nested interrupt */

	icount1++;
    if(!parityflag)
		{
			parityflag = 1 ;
			rfcounter++ ;
		//Time=0;
			falseIntflag=1;
			tout=TOUT;		
		}
		else 
		{
			if(rfcounter < 25)      
			{
				wiegand_data <<= 1 ;
				wiegand_data &= 0xFFFFFFFE ;		
				rfcounter++ ;
			}
			else if(rfcounter >= 25) 
			{
				rfcounter = 0 ;
				parityflag = 0 ;
				wiegandnum = wiegand_data ;	
				wiegand_data = 0 ;
				WiegandDataFlag = 1 ;
				falseIntflag=0;
			}	
		}	    
	
    EXTINT |= 0x01;		/* clear interrupt */	
    IDISABLE;
	
    VICVectAddr = 0;		/* Acknowledge Interrupt */
}
void EINT2_Handler (void) __irq 
{
    
	
    IENABLE;			/* handles nested interrupt */
	
			icount2++;
	if(!parityflag)
			{
				parityflag = 1 ;
				rfcounter++ ;
				falseIntflag=1;
				tout=TOUT;		
			}
			else 
			{
				if(rfcounter < 25)      
				{
					wiegand_data <<= 1 ;
					wiegand_data |=0x00000001;	//&= 0xFFFFFFFE ;		
					rfcounter++ ;
				}
				else if(rfcounter >= 25) 
				{
					rfcounter = 0 ;
					parityflag = 0 ;
					wiegandnum = wiegand_data ;	
					wiegand_data = 0 ;
					WiegandDataFlag = 1 ;
					falseIntflag=0;
				}	
			}
    EXTINT |= 0x04;		/* clear interrupt */	
    IDISABLE;
	
    VICVectAddr = 0;		/* Acknowledge Interrupt */
}

/*****************************************************************************
** Function name:		EINTInit
**
** Descriptions:		Initialize external interrupt pin and
**				install interrupt handler
**
** parameters:			None
** Returned value:		true or false, return false if the interrupt
**				handler can't be installed to the VIC table.
** 
*****************************************************************************/
DWORD EINTInit( void )
{
	unsigned char i;
	IODIR0 &= ~(1<<15);
	IODIR0 &= ~(1<<16);
    PINSEL1 = (PINSEL1 | (1L<<0)) & ~(1L<<1);		
	PINSEL0 = (PINSEL0 | (1L<<31)) & ~(1L<<30);		
	//PINSEL1 |= 0x00000001;
	//PINSEL0 |= 0x80000000;	/* set P0.15 as EINT2 and*/
	//EXTINT |= 0x0f;		/* clear interrupt */	
	//EXTMODE = 0x00;	
	EXTMODE |= 0x05;	/*  level trigger */
	i=EXTPOLAR;
	i &= 0xfa;
    EXTPOLAR = i;	/* falling edge by default */

	VICVectAddr8 = (unsigned long)EINT0_Handler ;  
                       
  VICVectCntl8 = 0x20 | 14;
 
  VICIntEnable |= 0x4000;               	     // EINT0

	VICVectAddr9 = (unsigned long)EINT2_Handler ;  
                       
  VICVectCntl9 = 0x20 | 16;
 
  VICIntEnable |= 0x10000;               	     // EINT2

/*     
    if ( install_irq( EINT0_INT, (void *)EINT0_Handler ) == FALSE )
    {
		return (FALSE);
    }
    if ( install_irq( EINT2_INT, (void *)EINT2_Handler ) == FALSE )
    {
		return (FALSE);
    }
  */      
    return( TRUE );
}

/******************************************************************************
**                            End Of File
******************************************************************************/

