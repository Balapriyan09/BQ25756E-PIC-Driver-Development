# I2C_Test — primary BQ25756E PIC workspace

This folder is the primary firmware workspace from the supplied archive.

## Selected application build inputs

The saved MPLAB project configuration (`nbproject/configurations.xml`) selects:

- `newmain1.c` — application `main()` and the current measurement / charge enable-disable test loop.
- `bq25756e.c` and `bq25756e.h` — BQ25756E register driver and state definitions.
- `mcc_generated_files/` — PIC system, clock, pin, interrupt, I2C2/MSSP2 and EUSART support.

`main.c` and `driver/bq25756_driver.c` are retained alternate iterations and are not included in the selected source list in the archived MPLAB configuration. `newmain.c` is an empty starter stub retained from the archive.

## Key configuration from source

- Device: PIC16LF18855.
- Internal oscillator: 32 MHz HFINTOSC.
- MSSP2 mapping: RB1=SCL2, RB2=SDA2.
- EUSART mapping: RC6=TX, RC7=RX.
- MCC Melody I2C host configuration requests 400 kHz.
- Firmware address value: `0x6A`.

Confirm the bus speed, I2C address format expected by the generated MCC driver, and the target board's address pins against the hardware design before use.

## Build

Open this directory as the MPLAB X project, or use the saved `I2C_Master.mc3` configuration with MCC Melody. The saved `nbproject/configurations.xml` identifies XC8 and the PIC16LF18855 target. Build with a compatible XC8 compiler and device pack. Generated local make fragments and private IDE settings are intentionally excluded from version control.

## Important limitations

The current driver contains blocking I2C wait loops without an explicit software timeout. Review the error paths, register bit fields, measurement scaling and charge-enable control against the current BQ25756E datasheet. This source snapshot is not safety-certified and was not rebuilt or hardware-tested during repository preparation.
