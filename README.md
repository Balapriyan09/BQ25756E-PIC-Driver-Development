# BQ25756E PIC Driver Development

Firmware development for interfacing the **Texas Instruments BQ25756E battery charger controller** with a **Microchip PIC16LF18855**. The primary MPLAB X / MCC Melody workspace is under `I2C_Test/`.

> **Status:** Development and integration snapshot. This repository is not a production charger release. The source has not been rebuilt or hardware-validated as part of this repository preparation. Review the safety and validation notes before connecting a battery or power stage.

## Hardware and software

| Item | As supplied by the project |
|---|---|
| MCU | PIC16LF18855 |
| Charger IC | TI BQ25756E |
| Charger control bus | MSSP2 / I2C2; generated pin mapping uses RB1=SCL2 and RB2=SDA2 |
| Serial diagnostics | EUSART; RC6=TX and RC7=RX |
| Clock | 32 MHz internal HFINTOSC |
| I2C target address value | `0x6A` in the firmware (confirm address-pin configuration and 7-bit/8-bit API convention on the target) |
| Toolchain | MPLAB X / MCC Melody and XC8; project configuration selects PIC16LF18855 and PIC16F1xxxx DFP 1.26.410 |

## Repository structure

```text
.
├── README.md
├── docs/
│   ├── architecture.md
│   └── validation-checklist.md
├── I2C_Test/                     # Primary BQ25756E development workspace
│   ├── bq25756e.c / bq25756e.h   # Register-level driver
│   ├── newmain1.c                # Main application selected by MPLAB project metadata
│   ├── main.c                    # Alternate test/application iteration; not selected by active project config
│   ├── driver/                   # Alternate/earlier driver iteration; not selected by active project config
│   ├── mcc_generated_files/      # I2C2, EUSART, clock, pins and system support
│   ├── I2C_Master.mc3            # MCC Melody configuration
│   └── nbproject/                # MPLAB project metadata
└── archive/Project/              # Earlier project snapshots from the supplied archive
    ├── Charger.X/                # Earlier configuration snapshot; no application main.c supplied
    └── Charger2.X/               # Separate I2C EEPROM demonstration, not the BQ25756E application
```

The active MPLAB configuration lists `bq25756e.c`, `newmain1.c`, and the MCC-generated support sources. `I2C_Test/main.c` and `I2C_Test/driver/bq25756_driver.c` are retained as development iterations but are not the selected application sources in the supplied project configuration. The older `Charger2.X` snapshot is preserved for provenance and should not be confused with the active charger driver.

## What the firmware currently does

The driver source provides I2C register access, BQ25756E ADC setup, input/battery voltage and current reads, charge-voltage and charge-current register access, charger status/fault decoding, and charger enable control. The selected `newmain1.c` application initializes the PIC, initializes the driver, writes a charge-voltage feedback value, periodically requests charging/battery measurements, disables charging for a battery-only measurement, and then enables charging again.

See [docs/architecture.md](docs/architecture.md) for the data/control path and [docs/validation-checklist.md](docs/validation-checklist.md) for items that must be checked on the target hardware.

## Opening / building

1. Install MPLAB X IDE, a compatible XC8 compiler, the PIC16LF18855 device pack, and MCC Melody.
2. Open the `I2C_Test` MPLAB project folder (project metadata is in `I2C_Test/nbproject/`) or open `I2C_Test/I2C_Master.mc3` in MCC Melody to review/regenerate the configuration.
3. Confirm that the generated sources still match the saved project configuration before building.
4. Build for PIC16LF18855 using XC8. The container used to prepare this repository did not have MPLAB X or XC8, so no new compiler build is claimed.

## Safety and validation

This is experimental battery-charger control firmware. Do not connect it to a live battery pack or power stage solely on the basis of this source. Verify the BQ25756E datasheet register definitions, I2C address convention, measurement scaling, voltage/current limits, temperature-sense configuration, watchdog/fault behavior, power-stage protections, safe startup/shutdown, and charge-enable semantics. The application source includes a repeated charge-enable/disable sequence. Test first with a current-limited bench setup and no battery, then follow the hardware team's approved bring-up procedure.

No project-wide license was supplied. Review Microchip-generated source notices and the applicable third-party terms before redistributing or relicensing files.
