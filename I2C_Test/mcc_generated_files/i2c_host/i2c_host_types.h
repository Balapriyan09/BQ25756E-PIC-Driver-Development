#ifndef I2C_HOST_TYPES_H
#define I2C_HOST_TYPES_H
typedef enum
{
    I2C_ERROR_NONE,
    I2C_ERROR_ADDR_NACK,
    I2C_ERROR_DATA_NACK,
    I2C_ERROR_BUS_COLLISION,
} i2c_host_error_t;

typedef struct i2c_transfer_setup
{
    uint32_t clkSpeed;
} i2c_host_transfer_setup_t;
#endif
