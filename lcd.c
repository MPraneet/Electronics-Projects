#include "LPC213x.H"
#include "Types.h"
#include "Lcd.h"
#include "Timer.h"
#include <string.h>
#include "Lcd.h"
//*************change*****************
#define D4 (1<<17)
#define D5 (1<<18)
#define D6 (1<<19)
#define D7 (1<<20)

#define LCDRS (1<<13)
#define LCDEN (1<<16)

#define D4_HIGH {IOSET0 |= D4;}
#define D5_HIGH {IOSET0 |= D5;}
#define D6_HIGH {IOSET0 |= D6;}
#define D7_HIGH {IOSET0 |= D7;}

#define D4_LOW {IOCLR0 |= D4;}
#define D5_LOW {IOCLR0 |= D5;}
#define D6_LOW {IOCLR0 |= D6;}
#define D7_LOW {IOCLR0 |= D7;}

#define LCDRS_HIGH {IOSET0 |= LCDRS;}
#define LCDEN_HIGH {IOSET0 |= LCDEN;}

#define LCDRS_LOW {IOCLR0 |= LCDRS;}
#define LCDEN_LOW {IOCLR0 |= LCDEN;}

void initLCDIO()
{
	IODIR0 |=D4;
	IODIR0 |=D5;
	IODIR0 |=D6;
	IODIR0 |=D7;

	IODIR0 |=LCDRS;
	IODIR0 |=LCDEN;
}

//*************change end*****************
//*** Macros to be changed in case of architecture change */
static void SET_DATA_DIR( void );
static void LCD_ENABLE_HIGH( void );
static void LCD_ENABLE_LOW( void );
static void LCD_RS_LOW( void );
static void LCD_RS_HIGH( void );
static void LCD_DELAY( uint64 Delaytime );
/*** Local( Module-Level) Function Prototypes */
static void LCD_WriteControl( uint8 command);
static void LCD_WriteData( uint8 lcddata );

extern uint64 MS_TIMER;


/**********************************************************/
/*** LCD_Init: Initialize the LCD. 						  */
/**********************************************************/
void LCD_Init(void)
{
//	IODIR0 |= 0x1E600000;	
	initLCDIO();
				
	//Init Top 2 Lines
	LCD_WriteInit(0x30);
	LCD_DELAY(16);	
	LCD_WriteInit(0x30);	
	LCD_DELAY(16);	
	LCD_WriteInit(0x30);
	LCD_DELAY(16);	
	LCD_WriteInit(0x20);		
	LCD_DELAY(16);	
	LCD_WriteControl(0x28);  
	LCD_DELAY(16);	
	LCD_WriteControl(0x08);  //4
	LCD_DELAY(16);	
	LCD_WriteControl(0x0C);		//85		
	LCD_DELAY(10);	
	LCD_WriteControl(0x06);	
	LCD_DELAY(10);	
	LCD_WriteControl(0x01);	
	LCD_DELAY(10);	

	Delay(100000);
	return;
}

/**********************************************************/
/*** LCD_Clear: Clear the LCD screen( also homes cursor). */
/**********************************************************/
void LCD_Clear( void)
{
	LCD_WriteControl(0x01);
	return;
}

/**********************************************************/
/*** LCD_Home: Position the LCD cursor at row 1, col 1.   */
/**********************************************************/
void LCD_Home( void)
{
	LCD_WriteControl(0x02);
	return;
}

/**********************************************************/
/*** LCD_DisplayCharacter: Display a single character,at the ***/
/*	 current cursor location. 							  */
/**********************************************************/
void LCD_DisplayCharacter(uint8 a_char)
{
	LCD_WriteData(a_char);
	return;
}

/**********************************************************/
/*** LCD_DisplayString: Display a string at the specified***/ 
/*   row and column.	  								  */
/**********************************************************/
void LCD_DisplayString( uint8 row, uint8 column, uint8 *string )
{
	uint8 Count;
	Count = 0;

	LCD_Cursor( row, column );
	
	while( *string && Count<16 )
	{
		LCD_DisplayCharacter( *string++ );
		Count++;		
	}
	return;
}
void LCD_Clear(void);
/**********************************************************/
/*** LCD_Cursor: Position the LCD cursor at "row","column"*/
/**********************************************************/
void LCD_Cursor( uint8 row, uint8 column)
{
	switch( row) {
		case 1: LCD_WriteControl(0x80 + column - 1 ); 	break;
		case 2: LCD_WriteControl(0xc0 + column - 1 ); 	break;		
				
		default: 
		break;
	}
	return;
}

/*** LCD_DisplayScreen: Display an entire screen( 80 characters). */
void LCD_DisplayScreen( uint8 *ptr)
{
	LCD_DisplayRow( 1,ptr+ 0  );
	LCD_DisplayRow( 2,ptr+ 16 );
}

/*** LCD_DisplayRow: Display a string at the specified row. */
void LCD_DisplayRow( uint8 row, uint8 *string)
{
	uint8 i;

	LCD_Cursor( row, 1 );
	for( i=0; i<16; i++)
	{
		LCD_DisplayCharacter(*string++);
	}
}

/*** LCD_CursorLeft: Move the cursor left by one character. */
void LCD_CursorLeft( void )
{
	LCD_WriteControl( 0x10 );
}

/*** LCD_CursorRight: Move the cursor right by one character. */
void LCD_CursorRight( void)
{
	LCD_WriteControl( 0x14 );
}

/*** LCD_CursorOn: Turn the cursor on. */
void LCD_CursorOn( void)
{
	LCD_WriteControl( 0x0d );
}

/*** LCD_CursorOff: Turn the cursor off. */
void LCD_CursorOff( void)
{
	LCD_WriteControl( 0x0c );
}

/*** LCD_DisplayOff: Turn Off LCD. */
void LCD_DisplayOff( void)
{
	LCD_WriteControl( 0x08 );
}

/*** LCD_DisplayOn: Turn On LCD. */
void LCD_DisplayOn( void)
{
	LCD_WriteControl( 0x0c );
}

/*** LCD_DefineCharacter: Define dot pattern for user-defined character.
     inputs: address = address of character( 0x00-0x07)
     pattern = pointer to 8-byte array containing the dot pattern */
void LCD_DefineChar( uint8 address, const uint8 *pattern)
{
	uint8 i;
	LCD_WriteControl(0x40 +( address << 3));
	for( i=0; i<8; i++) 
	{
		LCD_WriteData(*pattern++);
	}
}

void LCD_WriteInit(uint8 lcddata)
{
	if(lcddata & 0x80)	{	D7_HIGH	}
	else				{	D7_LOW	}

	if(lcddata & 0x40)	{	D6_HIGH	}
	else				{	D6_LOW	}

	if(lcddata & 0x20)	{	D5_HIGH	}
	else				{	D5_LOW	}

	if(lcddata & 0x10)	{	D4_HIGH	}
	else				{	D4_LOW	}

	LCD_RS_LOW( );
	LCD_ENABLE_HIGH( );
	LCD_DELAY(100000);
	LCD_ENABLE_LOW( );
	LCD_DELAY(100000);	
}

static void LCD_WriteControl( uint8 command )
{
    if(command & 0x80)	{	D7_HIGH	}
	else				{	D7_LOW	}

	if(command & 0x40)	{	D6_HIGH	}
	else				{	D6_LOW	}

	if(command & 0x20)	{	D5_HIGH	}
	else				{	D5_LOW	}

	if(command & 0x10)	{	D4_HIGH	}
	else				{	D4_LOW	}

	LCD_RS_LOW( );
	LCD_ENABLE_HIGH( );
	LCD_DELAY(1);
	LCD_ENABLE_LOW( );
	LCD_DELAY(1);
    
    if(command & 0x08)	{	D7_HIGH	}
	else				{	D7_LOW	}

	if(command & 0x04)	{	D6_HIGH	}
	else				{	D6_LOW	}

	if(command & 0x02)	{	D5_HIGH	}
	else				{	D5_LOW	}

	if(command & 0x01)	{	D4_HIGH	}
	else				{	D4_LOW	}

	LCD_RS_LOW( );
	LCD_ENABLE_HIGH( );
	LCD_DELAY(1);
	LCD_ENABLE_LOW( );
	LCD_DELAY(1);
	return;
}

void LCD_WriteData( uint8 lcddata )
{
    if(lcddata & 0x80)	{	D7_HIGH	}
	else				{	D7_LOW	}

	if(lcddata & 0x40)	{	D6_HIGH	}
	else				{	D6_LOW	}

	if(lcddata & 0x20)	{	D5_HIGH	}
	else				{	D5_LOW	}

	if(lcddata & 0x10)	{	D4_HIGH	}
	else				{	D4_LOW	}

	LCD_RS_HIGH( );
	LCD_ENABLE_HIGH( );
	LCD_DELAY(1);
	LCD_ENABLE_LOW( );
	LCD_DELAY(1);

    if(lcddata & 0x08)	{	D7_HIGH	}
	else				{	D7_LOW	}

	if(lcddata & 0x04)	{	D6_HIGH	}
	else				{	D6_LOW	}

	if(lcddata & 0x02)	{	D5_HIGH	}
	else				{	D5_LOW	}

	if(lcddata & 0x01)	{	D4_HIGH	}
	else				{	D4_LOW	}
    
	LCD_RS_HIGH( );
	LCD_ENABLE_HIGH( );
	LCD_DELAY(1);
	LCD_ENABLE_LOW( );
	LCD_DELAY(1);
	return;
}

/* --------------------- Low-Level LCD Routines ------------------------ */
static void SET_DATA_DIR( void )
{
	IODIR0 |= 0x1E600000;	

	return;
}
static void LCD_ENABLE_HIGH( void )
{
	LCDEN_HIGH; //LCD_EN = 1;	
	return;
}

static void LCD_ENABLE_LOW( void )
{
	LCDEN_LOW; //LCD_EN = 0;	
	return;
}

static void LCD_RS_LOW( void )
{
	LCDRS_LOW; //LCD_RS = 0 
	return;
}

static void LCD_RS_HIGH( void )
{
	LCDRS_HIGH; //LCD_RS = 0 
	return;
}
static void LCD_DELAY( uint64 Delaytime )
{
	uint64 t;
	t = Delaytime + MS_TIMER;
	while(t > MS_TIMER);
	return;
}


														
void dispnum(unsigned int num, unsigned char stcol, unsigned char endcol, unsigned char dp, unsigned char lineno)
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
	LCD_Cursor(lineno,stcol);
	for(i = stcol ; i <= endcol ; i++ )
	{
		LCD_DisplayCharacter(str[i]) ;	 
	}
	
}
