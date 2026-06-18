
#include "LPC214x.h"
#include "Types.h"
#include "Target.h"
#include "Irq.h"
#include "Global.h"
#include "Timer.h"
#include "Uart.h"

#define UART0_INT		6
#define	UART1_INT		7
#define RXCNT		5

#define CR     0x0D

//Uart Data Buffers
uint8 UART0Buffer[ UART_BUFSIZE ];
uint8 UART1Buffer[ UART_BUFSIZE ];

 extern uint8 RecBit,recBit,recBit1;
BYTE Uart1Count;

 extern BYTE RxFlag1,Rxcnt1;
BYTE Uart1Count;
char first=0;
uint32 Uart0Count;
DWORD UART0Status;
BYTE UART0TxEmpty = 1;
BYTE UART0Buffer[UART_BUFSIZE];
//DWORD UART0Count = 0;
DWORD UART1Status;
BYTE UART1TxEmpty = 1;
BYTE UART1Buffer[UART_BUFSIZE];
int UART1Count = 0;
 
/**
 ******************************************************************************
 **
 **	Function Name		: UART0Handler
 **
 **	Description			: UART0 interrupt handler 
 **
 **	Passed Parameters	: None
 **
 **	Modified Data		: None
 **
 **	Return Value		: None
 **
 ******************************************************************************
 */
void UART0Handler (void) __irq 
{
    uint8 IIRValue, LSRValue;
    uint8 Dummy;

    IENABLE;					/* handles nested interrupt */	
    IIRValue = U0IIR;
    
    IIRValue >>= 1;				/* skip pending bit in IIR */
    IIRValue &= 0x07;			/* check bit 1~3, interrupt identification */

	if ( IIRValue == IIR_RLS )	/* Receive Line Status */
    {
		LSRValue = U0LSR;
		
		/* Receive Line Status */
		if ( LSRValue & ( LSR_OE|LSR_PE|LSR_FE|LSR_RXFE|LSR_BI ))
		{
		    /* There are errors or break interrupt */
		    /* Read LSR will clear the interrupt */
		    Dummy = LSRValue;
		    Dummy = U0RBR;		/* Dummy read on RX to clear 
						interrupt, then bail out */
//		    IDISABLE;
		    VICVectAddr = 0;		/* Acknowledge Interrupt */
		    return;
		}
		if ( LSRValue & LSR_RDR )	/* Receive Data Ready */			
		{
	    /* If no error on RLS, normal ready, save into the data buffer. */
	    /* Note: read RBR will clear the interrupt */
	    //	UART0Buffer[UART0Count] = U0RBR;
		//	UART0Count++;
	    //	if(UART0Buffer[0]=='$')	UART0Count++;
		//	else 	UART0Count=0;
			//if(UART0Count >= 5 )
			//{
			//	if(!(UART0Buffer[5]=='C'))
			//		UART0Count=0;
			//}
	    	if ( Uart0Count == UART_BUFSIZE )
	    	{
				Uart0Count=0;
				//UART0Count = 0;		/* buffer overflow */
	    	}	
		}

    }
    else if ( IIRValue == IIR_RDA )	/* Receive Data Available */
    {
	/* Receive Data Available */
		UART0Buffer[Uart0Count] = U0RBR;
		Uart0Count++;
		RecBit=1;

		//UART0Send(UART0Count, 1);		
		//UART0Send(&UART0Buffer[UART0Count], 1);
		//if(UART0Buffer[0]=='$')	UART0Count++;
		//else 	UART0Count=0;
			//if(UART0Count >= 5 )
			//{
			//	if(!(UART0Buffer[5]=='C'))
			//		UART0Count=0;
			//}
		   	
		if ( Uart0Count == UART_BUFSIZE )
		{
		    Uart0Count = 0;		/* buffer overflow */
		}
    }
    else if ( IIRValue == IIR_CTI )	/* Character timeout indicator */
    {
	/* Character Time-out indicator */
	UART0Status |= 0x100;		/* Bit 9 as the CTI error */
    }
    else if ( IIRValue == IIR_THRE )	/* THRE, transmit holding register empty */
    {
	/* THRE interrupt */
	LSRValue = U0LSR;		/* Check status in the LSR to see if
					valid data in U0THR or not */
	if ( LSRValue & LSR_THRE )
	{
	    UART0TxEmpty = 1;
	}
	else
	{
	    UART0TxEmpty = 0;
	}
    }
    
    IDISABLE;

    VICVectAddr = 0;		/* Acknowledge Interrupt */	
}

/**
 ******************************************************************************
 **
 **	Function Name		: UART1Handler
 **
 **	Description			: UART0 interrupt handler 
 **
 **	Passed Parameters	: None
 **
 **	Modified Data		: None
 **
 **	Return Value		: None
 **
 ******************************************************************************
 */

/*****************************************************************************
** Function name:		UARTInit
**
** Descriptions:		Initialize UART0 port, setup pin select,
**				clock, parity, stop bits, FIFO, etc.
**
** parameters:			UART baudrate
** Returned value:		true or false, return false only if the 
**				interrupt handler can't be installed to the 
**				VIC table
** 
*****************************************************************************/
uint64 UART0Init( uint64 baudrate )
{
    uint64 Fdiv;

    PINSEL0 |= 0x00000005;       		/* Enable RxD1 and TxD1, RxD0 and TxD0 	*/

    U0LCR = 0x83;               		/* 8 bits, no Parity, 1 Stop bit    	*/
    Fdiv =( Fpclk / 16 ) / baudrate ;	/*baud rate 							*/
    U0DLM = Fdiv / 256;							
    U0DLL = Fdiv % 256;	
    U0LCR = 0x03;               		/* DLAB = 0                         	*/
    U0FCR = 0x07;						/* Enable and reset TX and RX FIFO. 	*/

    if( install_irq( UART0_INT,(void *)UART0Handler ) == FALSE )
    {
		return(FALSE);
    }
   
    //Initialize Count
//	Uart0Count = 0;
    
    U0IER = IER_RBR | IER_THRE | IER_RLS;	/* Enable UART0 interrupt */
    return(TRUE);
}

/*****************************************************************************
** Function name:		UART1Init
**
** Descriptions:		Initialize UART0 port, setup pin select,
**				clock, parity, stop bits, FIFO, etc.
**
** parameters:			UART baudrate
** Returned value:		true or false, return false only if the 
**				interrupt handler can't be installed to the 
**				VIC table
** 
*****************************************************************************/
uint64 UART1Init( uint64 baudrate )
{
    uint64 Fdiv;

    PINSEL0 |= 0x00050000;       		/* Enable RxD1 and TxD1, RxD0 and TxD0 	*/

    U1LCR = 0x83;               		/* 8 bits, no Parity, 1 Stop bit    	*/
    Fdiv =( Fpclk / 16 ) / baudrate ;	/*baud rate 							*/
    U1DLM = Fdiv / 256;							
    U1DLL = Fdiv % 256;	
    U1LCR = 0x03;               		/* DLAB = 0                         	*/
    U1FCR = 0x07;						/* Enable and reset TX and RX FIFO. 	*/

    if( install_irq( UART1_INT,(void *)UART1Handler ) == FALSE )
    {
		return(FALSE);
    }
	  
    //Initialize Count
	UART1Count = 0;
   
    U1IER =  IER_RBR |	IER_THRE | IER_RLS;	/* Enable UART0 interrupt 			*/
    return(TRUE);
}

/*****************************************************************************
** Function name:		UART0Send
**
** Descriptions:		Send a block of data to the UART 0 port based
**				on the data length
**
** parameters:			buffer pointer, and data length
** Returned value:		None
** 
*****************************************************************************/
void UART0Send(uint8 *BufferPtr, uint64 Length )
{
    //U0IER = IER_THRE | IER_RLS;				/* Disable RBR */
	while( Length != 0 )
    {
		while( !(U0LSR & LSR_THRE) );	/* THRE status, contain valid data */
		U0THR = *BufferPtr;
		BufferPtr++;
		Length--;
    }	
	//U0IER = IER_THRE | IER_RLS | IER_RBR;	/* Re-enable RBR */
    return;
}


/*****************************************************************************
** Function name:		UART1Send
**
** Descriptions:		Send a block of data to the UART 0 port based
**				on the data length
**
** parameters:			buffer pointer, and data length
** Returned value:		None
** 
*****************************************************************************/
void UART1Send(uint8 *BufferPtr, uint64 Length )
{
    U1IER = IER_THRE | IER_RLS;				/* Disable RBR */
	while( Length != 0 )
    {
		while( !(U1LSR & LSR_THRE) );	/* THRE status, contain valid data */		
		U1THR = *BufferPtr;
		BufferPtr++;
		Length--;
    }	
	U1IER = IER_THRE | IER_RLS | IER_RBR;	/* Re-enable RBR */
    return;
}





void UART1Handler (void) __irq 
{
    BYTE IIRValue, LSRValue;
    BYTE Dummy;

//    IENABLE;				/* handles nested interrupt */	
    IIRValue = U1IIR;
    
    IIRValue >>= 1;			/* skip pending bit in IIR */
    IIRValue &= 0x07;			/* check bit 1~3, interrupt identification */
    if ( IIRValue == IIR_RLS )		/* Receive Line Status */
    {
	LSRValue = U1LSR;
	/* Receive Line Status */
	if ( LSRValue & (LSR_OE|LSR_PE|LSR_FE|LSR_RXFE|LSR_BI) )
	{
	    /* There are errors or break interrupt */
	    /* Read LSR will clear the interrupt */
	    UART1Status = LSRValue;
	    Dummy = U1RBR;		/* Dummy read on RX to clear 
					interrupt, then bail out */
//	    IDISABLE;
	    VICVectAddr = 0;		/* Acknowledge Interrupt */
	    return;
	}
	if ( LSRValue & LSR_RDR )	/* Receive Data Ready */			
	{
	    /* If no error on RLS, normal ready, save into the data buffer. */
	    /* Note: read RBR will clear the interrupt */
//	    UART1Buffer[UART1Count] = U1RBR;
//	    UART1Count++;
	    if ( UART1Count == UART_BUFSIZE )
	    {
		UART1Count = 0;		/* buffer overflow */
	    }	
	}
    }
    else if ( IIRValue == IIR_RDA )	/* Receive Data Available */
    {
	/* Receive Data Available */
	UART1Buffer[UART1Count] = U1RBR;
		if(UART1Buffer[UART1Count]=='*')
			recBit1=1;
	
		if(recBit1==1)
		{	
			Rxcnt1 = RXCNT ;
			RxFlag1 = 1 ;
			UART1Count++;
		
		}
		if(UART1Count>=8)U1IER = 0;			
	if ( UART1Count >= UART_BUFSIZE )
	{
	    UART1Count = 0;		/* buffer overflow */
	}
    }
    else if ( IIRValue == IIR_CTI )	/* Character timeout indicator */
    {
	/* Character Time-out indicator */
	UART1Status |= 0x100;		/* Bit 9 as the CTI error */
    }
    else if ( IIRValue == IIR_THRE )	/* THRE, transmit holding register empty */
    {
	/* THRE interrupt */
	LSRValue = U1LSR;		/* Check status in the LSR to see if
					valid data in U1THR or not */
	if ( LSRValue & LSR_THRE )
	{
	    UART1TxEmpty = 1;
	}
	else
	{
	    UART1TxEmpty = 0;
	}
    }
    
//    IDISABLE;
    VICVectAddr = 0;		/* Acknowledge Interrupt */
}


/******************************************************************************
**                            End Of File
******************************************************************************/
void transnum1(unsigned int num, unsigned char stcol, unsigned char endcol, unsigned char dp)
{
	unsigned char i,str[16]; ;
	for(i = (endcol+1) ;i != stcol ; i--)
	{
		if(dp == (i-1))
			str[i-1] = '.' ;
		else
		{	 
			str[i-1] = ((num % 10) + '0') ;
			num /= 10 	;
		}	
		
	}
	for(i = stcol ; i <= endcol ; i++ )
	{
		UART1Send(&str[i], 1);
	}
	
}
void transnum0(unsigned int num, unsigned char stcol, unsigned char endcol, unsigned char dp)
{
	unsigned char i,str[16]; ;
	for(i = (endcol+1) ;i != stcol ; i--)
	{
		if(dp == (i-1))
			str[i-1] = '.' ;
		else
		{	 
			str[i-1] = ((num % 10) + '0') ;
			num /= 10 	;
		}	
		
	}
	for(i = stcol ; i <= endcol ; i++ )
	{
		UART0Send(&str[i], 1);
	}
	
}

void TransStr1(const unsigned char *s) 
{
	while(*s)
		{
			while( !(U1LSR & LSR_THRE) );	/* THRE status, contain valid data */
			U1THR = *s++;
		}

}
void sendchar0 (char ch)  {                 /* Write character to Serial Port    */

U0IER =0;// IER_THRE | IER_RLS;				/* Disable RBR */
  if (ch == '\n')  {
    while (!(U0LSR & 0x20));
    U0THR = CR;                          /* output CR */
  }
  while (!(U0LSR & 0x20));
  	U0THR = ch;
  	U0IER = 1;//IER_THRE | IER_RLS | IER_RBR;	/* Re-enable RBR */
  
}
void UART0Transmit(uint8 tByte) 
{
	while( !(U0LSR & LSR_THRE) );	/* THRE status, contain valid data */
		U0THR = tByte;
}

void UART1Transmit(uint8 tByte) 
{
	while( !(U1LSR & LSR_THRE) );	/* THRE status, contain valid data */
		U1THR = tByte;
}