#ifndef EUSART_H
#define EUSART_H
#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>
#include "../system/system.h"
#include "uart_drv_interface.h"

#define UART1_interface UART1
#define UART1_Initialize EUSART_Initialize
#define UART1_Deinitialize EUSART_Deinitialize
#define UART1_Write EUSART_Write
#define UART1_Read EUSART_Read
#define UART1__IsRxReady EUSART_IsRxReady
#define UART1_IsTxReady EUSART_IsTxReady
#define UART1_IsTxDone EUSART_IsTxDone
#define UART1_TransmitEnable EUSART_TransmitEnable
#define UART1_TransmitDisable EUSART_TransmitDisable
#define UART1_AutoBaudSet EUSART_AutoBaudSet
#define UART1_AutoBaudQuery EUSART_AutoBaudQuery
#define UART1_BRGCountSet (NULL)
#define UART1_BRGCountGet (NULL)
#define UART1_BaudRateSet (NULL)
#define UART1_BaudRateGet (NULL)
#define UART1__AutoBaudEventEnableGet (NULL)
#define UART1_ErrorGet EUSART_ErrorGet
#define UART1_TxCompleteCallbackRegister (NULL)
#define UART1_RxCompleteCallbackRegister (NULL)
#define UART1_TxCollisionCallbackRegister (NULL)
#define UART1_FramingErrorCallbackRegister EUSART_FramingErrorCallbackRegister
#define UART1_OverrunErrorCallbackRegister EUSART_OverrunErrorCallbackRegister
#define UART1_ParityErrorCallbackRegister (NULL)
#define UART1_EventCallbackRegister (NULL)

typedef union {
    struct {
        uint8_t perr : 1;
        uint8_t ferr : 1;
        uint8_t oerr : 1;
        uint8_t reserved : 5;
    };
    size_t status;
} eusart_status_t;

extern const uart_drv_interface_t UART1;
void EUSART_Initialize(void);
void EUSART_Deinitialize(void);
void EUSART_Enable(void);
void EUSART_Disable(void);
void EUSART_TransmitEnable(void);
void EUSART_TransmitDisable(void);
void EUSART_ReceiveEnable(void);
void EUSART_ReceiveDisable(void);
void EUSART_SendBreakControlEnable(void);
void EUSART_SendBreakControlDisable(void);
void EUSART_AutoBaudSet(bool enable);
bool EUSART_AutoBaudQuery(void);
bool EUSART_IsAutoBaudDetectOverflow(void);
void EUSART_AutoBaudDetectOverflowReset(void);
bool EUSART_IsRxReady(void);
bool EUSART_IsTxReady(void);
bool EUSART_IsTxDone(void);
size_t EUSART_ErrorGet(void);
uint8_t EUSART_Read(void);
void EUSART_Write(uint8_t txData);
void EUSART_FramingErrorCallbackRegister(void (*callbackHandler)(void));
void EUSART_OverrunErrorCallbackRegister(void (*callbackHandler)(void));
#endif
