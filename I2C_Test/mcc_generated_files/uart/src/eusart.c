#include "../eusart.h"

const uart_drv_interface_t UART1 = {
    .Initialize = &EUSART_Initialize,
    .Deinitialize = &EUSART_Deinitialize,
    .Read = &EUSART_Read,
    .Write = &EUSART_Write,
    .IsRxReady = &EUSART_IsRxReady,
    .IsTxReady = &EUSART_IsTxReady,
    .IsTxDone = &EUSART_IsTxDone,
    .TransmitEnable = &EUSART_TransmitEnable,
    .TransmitDisable = &EUSART_TransmitDisable,
    .AutoBaudSet = &EUSART_AutoBaudSet,
    .AutoBaudQuery = &EUSART_AutoBaudQuery,
    .BRGCountSet = NULL,
    .BRGCountGet = NULL,
    .BaudRateSet = NULL,
    .BaudRateGet = NULL,
    .AutoBaudEventEnableGet = NULL,
    .ErrorGet = &EUSART_ErrorGet,
    .TxCompleteCallbackRegister = NULL,
    .RxCompleteCallbackRegister = NULL,
    .TxCollisionCallbackRegister = NULL,
    .FramingErrorCallbackRegister = &EUSART_FramingErrorCallbackRegister,
    .OverrunErrorCallbackRegister = &EUSART_OverrunErrorCallbackRegister,
    .ParityErrorCallbackRegister = NULL,
    .EventCallbackRegister = NULL,
};

static volatile eusart_status_t eusartRxLastError;
static void (*EUSART_FramingErrorHandler)(void) = NULL;
static void (*EUSART_OverrunErrorHandler)(void) = NULL;
static void EUSART_DefaultFramingErrorCallback(void);
static void EUSART_DefaultOverrunErrorCallback(void);

void EUSART_Initialize(void)
{
    BAUD1CON = 0x48;
    RC1STA = 0x90;
    TX1STA = 0x26;
    SP1BRGL = 0x40;
    SP1BRGH = 0x3;
    EUSART_FramingErrorCallbackRegister(EUSART_DefaultFramingErrorCallback);
    EUSART_OverrunErrorCallbackRegister(EUSART_DefaultOverrunErrorCallback);
    eusartRxLastError.status = 0;
}
void EUSART_Deinitialize(void)
{
    BAUD1CON = 0x00;
    RC1STA = 0x00;
    TX1STA = 0x00;
    SP1BRGL = 0x00;
    SP1BRGH = 0x00;
}
void EUSART_Enable(void) { RC1STAbits.SPEN = 1; }
void EUSART_Disable(void) { RC1STAbits.SPEN = 0; }
void EUSART_TransmitEnable(void) { TX1STAbits.TXEN = 1; }
void EUSART_TransmitDisable(void) { TX1STAbits.TXEN = 0; }
void EUSART_ReceiveEnable(void) { RC1STAbits.CREN = 1; }
void EUSART_ReceiveDisable(void) { RC1STAbits.CREN = 0; }
void EUSART_SendBreakControlEnable(void) { TX1STAbits.SENDB = 1; }
void EUSART_SendBreakControlDisable(void) { TX1STAbits.SENDB = 0; }
void EUSART_AutoBaudSet(bool enable)
{
    if(enable) BAUD1CONbits.ABDEN = 1;
    else BAUD1CONbits.ABDEN = 0;
}
bool EUSART_AutoBaudQuery(void) { return (bool)(!BAUD1CONbits.ABDEN); }
bool EUSART_IsAutoBaudDetectOverflow(void) { return (bool)BAUD1CONbits.ABDOVF; }
void EUSART_AutoBaudDetectOverflowReset(void) { BAUD1CONbits.ABDOVF = 0; }
bool EUSART_IsRxReady(void) { return (bool)(PIR3bits.RCIF); }
bool EUSART_IsTxReady(void) { return (bool)(PIR3bits.TXIF && TX1STAbits.TXEN); }
bool EUSART_IsTxDone(void) { return TX1STAbits.TRMT; }
size_t EUSART_ErrorGet(void) { return eusartRxLastError.status; }
uint8_t EUSART_Read(void)
{
    eusartRxLastError.status = 0;
    if(true == RC1STAbits.OERR)
    {
        eusartRxLastError.oerr = 1;
        if(NULL != EUSART_OverrunErrorHandler) EUSART_OverrunErrorHandler();
    }
    if(true == RC1STAbits.FERR)
    {
        eusartRxLastError.ferr = 1;
        if(NULL != EUSART_FramingErrorHandler) EUSART_FramingErrorHandler();
    }
    return RC1REG;
}
void EUSART_Write(uint8_t txData) { TX1REG = txData; }
static void EUSART_DefaultFramingErrorCallback(void) {}
static void EUSART_DefaultOverrunErrorCallback(void)
{
    RC1STAbits.CREN = 0;
    RC1STAbits.CREN = 1;
}
void EUSART_FramingErrorCallbackRegister(void (*callbackHandler)(void))
{
    if(NULL != callbackHandler) EUSART_FramingErrorHandler = callbackHandler;
}
void EUSART_OverrunErrorCallbackRegister(void (*callbackHandler)(void))
{
    if(NULL != callbackHandler) EUSART_OverrunErrorHandler = callbackHandler;
}
