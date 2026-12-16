/**
 * System Driver Header File
 * @file system.h
 * @defgroup systemdriver System Driver
 * @brief API prototype for the System Driver.
 * @version Driver Version 2.0.3
 * @version Package Version 4.1.4
 */
/* Copyright [2025] Microchip Technology Inc. and its subsidiaries.
 * Microchip software may be used exclusively with Microchip products.
 * See the original file in the source archive for the complete terms.
 */
#ifndef SYSTEM_H
#define SYSTEM_H
#include <xc.h>
#include <stdint.h>
#include <stdbool.h>
#include "config_bits.h"
#include "../system/pins.h"
#include "../uart/eusart.h"
#include "../i2c_host/mssp2.h"
#include "../system/interrupt.h"
#include "../system/clock.h"
void SYSTEM_Initialize(void);
#endif /* SYSTEM_H */
/* End of File */
