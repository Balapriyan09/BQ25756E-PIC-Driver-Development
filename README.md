# BQ25756E PIC Driver Development

Firmware development and I2C integration experiments for interfacing a **TI BQ25756E battery charger controller** with a **Microchip PIC16LF18855**.

> **Project status:** Development snapshot. The source reflects multiple iterations and test code. It has not been independently built or validated on hardware as part of this upload. Review the register configuration, scaling, and safety behavior against the BQ25756E datasheet and the target board before using it with a battery.

## Repository layout

| Path | Contents |
|---|---|
| `I2C_Test/` | Main development workspace in this archive: BQ25756E register access, ADC setup, measurement helpers, charge-limit/control routines, status and fault decoding, UART diagnostics, and MCC-generated PIC support files. |
| `Project/Charger.X/` | Earlier MPLAB X / MCC project configuration snapshot. The uploaded folder does not contain an application `main.c`. |
| `Project/Charger2.X/` | Another MCC-generated I2C project snapshot and generated support/examples. Its included `main.c` is the Microchip 24LC256 EEPROM demonstration, not the BQ25756E charger application. |

## Hardware and software context

- Charger IC: Texas Instruments BQ25756E
- MCU: Microchip PIC16LF18855
- Interface: I2C
- Debug interface in the test workspace: EUSART/UART
- Configuration and generated support: MPLAB Code Configurator (MCC) / MPLAB X project files

The I2C test sources use the 7-bit BQ25756E address value `0x6A`. Confirm the target board's address-pin configuration and the driver's transaction conventions before connecting hardware.

## Main development areas

- I2C register reads and writes.
- ADC enable and ADC channel configuration.
- Battery/input voltage and current measurement helpers.
- Charge-voltage and charge-current register routines.
- Charger status and fault-register decoding.
- UART-based debug output and test interaction.

These are capabilities represented in the checked-in source; this README does not claim that every routine is complete, correct, or validated.

## Opening the project

1. Open `I2C_Test/I2C_Master.mc3` with a compatible MPLAB X / MCC environment, or open the associated MPLAB X project from the `I2C_Test/` folder.
2. Verify the installed device pack, MCC component versions, and XC8 toolchain required by the project configuration.
3. Inspect the active `main.c` and driver integration before building. The archive contains experimental/test code and multiple driver iterations.
4. Validate register addresses, bit fields, units, ADC scaling, I2C error handling, and charge enable/disable behavior against the BQ25756E datasheet and hardware.

Generated `build/` and `dist/` outputs, machine-local MPLAB private settings, and unrelated bundled archives were omitted from version control. Vendor datasheet PDFs were also left out of the repository; obtain the current documents from the respective manufacturers.

## Safety note

This is battery-charging control firmware. Do not connect it to a battery pack or charging power stage based only on these source files. Confirm hardware protections, current/voltage limits, thermal behavior, watchdog/fault handling, and safe startup/shutdown behavior on a controlled test setup.

## License

No project license was specified in the uploaded files. Unless a license is added, the repository should be treated as having all rights reserved. Review the licenses/notices included with generated Microchip code before redistributing derivative copies.
