#ifndef I2C_EVENT_TYPES_H
#define I2C_EVENT_TYPES_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include "i2c_host_types.h"
#define I2C_EVENTS (9)
typedef enum
{
    I2C_STATE_IDLE = 0,
    I2C_STATE_SEND_RD_ADDR,
    I2C_STATE_SEND_WR_ADDR,
    I2C_STATE_TX,
    I2C_STATE_RX,
    I2C_STATE_NACK,
    I2C_STATE_ERROR,
    I2C_STATE_STOP,
    I2C_STATE_RESET
} i2c_host_event_states_t;
typedef struct
{
    bool busy;
    uint16_t address;
    uint8_t *writePtr;
    size_t writeLength;
    uint8_t *readPtr;
    size_t readLength;
    bool switchToRead;
    i2c_host_error_t errorState;
    i2c_host_event_states_t state;
} i2c_host_event_status_t;
typedef i2c_host_event_states_t (*i2c2eventHandler)(void);
extern volatile i2c_host_event_status_t i2c2Status;
extern const i2c2eventHandler i2c2_eventTable[I2C_EVENTS];
#endif
