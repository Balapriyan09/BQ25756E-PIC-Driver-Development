/**
 * System Driver Source File
 * @file system.c
 * @ingroup systemdriver
 * @brief API implementation for the System driver.
 * @version Driver Version 2.0.3
 * @version Package Version 4.1.4
 */
/* Copyright [2025] Microchip Technology Inc. and its subsidiaries. */
#include "../system.h"
void SYSTEM_Initialize(void)
{
    CLOCK_Initialize();
    PIN_MANAGER_Initialize();
    EUSART_Initialize();
    I2C2_Initialize();
    INTERRUPT_Initialize();
}
