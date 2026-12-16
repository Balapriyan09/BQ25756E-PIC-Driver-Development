#ifndef I2C_HOST_INTERFACE_H
#define I2C_HOST_INTERFACE_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include "i2c_host_types.h"
typedef struct
{
    void (*Initialize)(void);
    void (*Deinitialize)(void);
    bool (*Write)(uint16_t address, uint8_t *data, size_t dataLength);
    bool (*Read)(uint16_t address, uint8_t *data, size_t dataLength);
    bool (*WriteRead)(uint16_t address, uint8_t *writeData, size_t writeLength, uint8_t *readData, size_t readLength);
    bool (*TransferSetup)(struct i2c_transfer_setup *setup, uint32_t srcClkFreq);
    i2c_host_error_t (*ErrorGet)(void);
    bool (*IsBusy)(void);
    void (*CallbackRegister)(void (*callback)(void));
    void (*Tasks)(void);
} i2c_host_interface_t;
#endif
