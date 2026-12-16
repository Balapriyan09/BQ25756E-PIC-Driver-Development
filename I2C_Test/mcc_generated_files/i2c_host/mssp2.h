#ifndef MSSP2_H
#define MSSP2_H
#include <stdint.h>
#include <stdbool.h>
#include "i2c_host_event_types.h"
#include "i2c_host_interface.h"
#define i2c2_host_host_interface I2C2_Host
#define I2C2_Host_Initialize I2C2_Initialize
#define I2C2_Host_Deinitialize I2C2_Deinitialize
#define I2C2_Host_Write I2C2_Write
#define I2C2_Host_Read I2C2_Read
#define I2C2_Host_WriteRead I2C2_WriteRead
#define I2C2_Host_ErrorGet I2C2_ErrorGet
#define I2C2_Host_CallbackRegister I2C2_CallbackRegister
#define I2C2_Host_IsBusy I2C2_IsBusy
extern const i2c_host_interface_t I2C2_Host;
void I2C2_Initialize(void);
void I2C2_Deinitialize(void);
bool I2C2_Write(uint16_t address, uint8_t *data, size_t dataLength);
bool I2C2_Read(uint16_t address, uint8_t *data, size_t dataLength);
bool I2C2_WriteRead(uint16_t address, uint8_t *writeData, size_t writeLength, uint8_t *readData, size_t readLength);
i2c_host_error_t I2C2_ErrorGet(void);
bool I2C2_IsBusy(void);
void I2C2_CallbackRegister(void (*callbackHandler)(void));
void I2C2_ISR(void);
void I2C2_ERROR_ISR(void);
#endif
