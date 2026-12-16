# I2C_Test firmware workspace

This folder contains the primary PIC16LF18855 / BQ25756E test application and driver source.

## Important files

- main.c — UART console, register configuration, voltage/current reads, charge-voltage setting, and status/fault reporting test flow.
- bq25756e.c / bq25756e.h — BQ25756E register-level driver and state structures.
- mcc_generated_files/system/ — clock, pin, interrupt, and system initialization.
- mcc_generated_files/i2c_host/ — MSSP2 I2C host driver.
- mcc_generated_files/uart/ — EUSART driver and UART interface.

## Configuration notes

The source targets PIC16LF18855 and configures the internal oscillator for 32 MHz. The I2C2 and EUSART peripherals are initialized through the MCC-generated system layer. The source uses BQ25756E address value 0x6A.

The original upload contained an MCC .mc3 configuration and MPLAB X nbproject metadata. Those project metadata files are not part of this GitHub snapshot, so create or regenerate the MPLAB X / MCC project using the device and peripheral settings in the generated source if you need a local IDE project. Use a compatible XC8 compiler and PIC16LF18855 device pack.

## Safety / validation

This is development code. Check all register addresses, bit positions, voltage/current conversion factors, ADC configuration, I2C error handling, and charger-enable logic against the current BQ25756E datasheet. Verify safe fault response, current/voltage limits, thermal behavior, watchdog behavior, and power-stage protections on a controlled test setup before connecting a battery.

The files were uploaded as a source snapshot; no target build or hardware test is claimed.
