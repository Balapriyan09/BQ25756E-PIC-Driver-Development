#ifndef UART_DRV_INTERFACE_H
#define UART_DRV_INTERFACE_H
#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>
#include "uart_types.h"
typedef struct {
    void (*Initialize)(void);
    void (*Deinitialize)(void);
    uint8_t (*Read)(void);
    void (*Write)(uint8_t);
    bool (*IsRxReady)(void);
    bool (*IsTxReady)(void);
    bool (*IsTxDone)(void);
    void (*TransmitEnable)(void);
    void (*TransmitDisable)(void);
    void (*AutoBaudSet)(bool enable);
    bool (*AutoBaudQuery)(void);
    bool (*AutoBaudEventEnableGet)(void);
    void (*BRGCountSet)(uint32_t brgValue);
    uint32_t (*BRGCountGet)(void);
    void (*BaudRateSet)(uint32_t baudRate);
    uint32_t (*BaudRateGet)(void);
    size_t (*ErrorGet)(void);
    void (*TxCompleteCallbackRegister)(void (*CallbackHandler)(void));
    void (*RxCompleteCallbackRegister)(void (*CallbackHandler)(void));
    void (*TxCollisionCallbackRegister)(void (*CallbackHandler)(void));
    void (*FramingErrorCallbackRegister)(void (*CallbackHandler)(void));
    void (*OverrunErrorCallbackRegister)(void (*CallbackHandler)(void));
    void (*ParityErrorCallbackRegister)(void (*CallbackHandler)(void));
    void (*EventCallbackRegister)(void (*CallbackHandler)(void));
} uart_drv_interface_t;
#endif
