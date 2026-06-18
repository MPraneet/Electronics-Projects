#include "Types.h"
#include "Global.h"

uint32 GlobalFlags;
uint32 SerialTimeoutTimer;

uint8 CHECKFLAG( uint32 Flag )
{
	if ( GlobalFlags & Flag )	
	{	return 1;		}
	else						
	{	return 0;	}
}

void SETFLAG( uint32 Flag )
{
	GlobalFlags |= Flag;
	return;	
}

void RESETFLAG( uint32 Flag )
{
	GlobalFlags &= ~Flag;
	return;	
}