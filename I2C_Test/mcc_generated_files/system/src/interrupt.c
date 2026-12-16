#include "../../system/interrupt.h"
#include "../../system/system.h"
#include "../pins.h"

void (*INT_InterruptHandler)(void);

void INTERRUPT_Initialize(void)
{
    EXT_INT_InterruptFlagClear();
    EXT_INT_risingEdgeSet();
    INT_SetInterruptHandler(INT_DefaultInterruptHandler);
}

void __interrupt() INTERRUPT_InterruptManager(void)
{
    if(INTCONbits.PEIE == 1)
    {
        if(PIE3bits.BCL2IE == 1 && PIR3bits.BCL2IF == 1)
        {
            I2C2_ERROR_ISR();
        }
        else if(PIE3bits.SSP2IE == 1 && PIR3bits.SSP2IF == 1)
        {
            I2C2_ISR();
        }
    }
}

void INT_ISR(void)
{
    EXT_INT_InterruptFlagClear();
    INT_CallBack();
}

void INT_CallBack(void)
{
    if(INT_InterruptHandler)
    {
        INT_InterruptHandler();
    }
}

void INT_SetInterruptHandler(void (*InterruptHandler)(void))
{
    INT_InterruptHandler = InterruptHandler;
}

void INT_DefaultInterruptHandler(void)
{
}
