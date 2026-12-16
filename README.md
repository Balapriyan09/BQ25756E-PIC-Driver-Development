# BQ25756E PIC Charger Driver

PIC firmware work for interfacing a Texas Instruments BQ25756E battery charger controller with a Microchip PIC16LF18855 over I2C, with UART diagnostics.

> Status: Development / test snapshot. This repository is not a certified charger firmware release and has not been independently built or validated on hardware during this upload.

## Repository layout

- I2C_Test/ — primary firmware workspace: BQ25756E register driver, UART/I2C test application, and the required MCC-generated system, I2C2, and EUSART support sources.
- I2C_Test/README.md — project notes, setup context, and validation cautions.

The uploaded archive also contained older project snapshots under Project/Charger.X/ and Project/Charger2.X/. They are not included in this primary repository snapshot: the first is an earlier configuration-only project, while the second contains an I2C EEPROM demonstration rather than the BQ25756E charger application. Generated build outputs, local IDE-private settings, and bundled unrelated archives were also excluded.

## Hardware / software context

- Charger IC: TI BQ25756E
- MCU: PIC16LF18855
- Bus: I2C2
- Diagnostic interface: EUSART / UART
- I2C address value used by the driver: 0x6A (verify against the board's address-pin configuration).

## Main driver functions

The driver source includes I2C register read/write helpers, ADC configuration, input and battery voltage/current reads, charge-voltage and charge-current register routines, status/fault decoding, and charger enable control.

The repository preserves development code. Register scaling, bit fields, I2C sequencing, error handling, charge-enable behavior, limits, and startup/shutdown safety must be checked against the BQ25756E datasheet and the actual board.

## Build and validation

The MCC-generated support source files are included. The full MPLAB X project metadata / MCC configuration is not included in this repository snapshot, so it may be necessary to create a PIC16LF18855 MPLAB X project, select the matching MCC Melody components, and add the source files before building with XC8.

No claim is made that the present snapshot compiles or passes hardware validation. Do not connect it to a live battery pack or power stage until the charger protections and all firmware limits have been reviewed and tested in a controlled setup.

## License

No project-wide license was supplied. Do not assume this repository grants permission to reuse all content. Review the applicable Microchip-generated code terms and add an explicit project license only after ownership and redistribution rights are confirmed.
