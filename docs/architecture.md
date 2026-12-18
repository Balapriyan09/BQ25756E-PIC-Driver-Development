# BQ25756E PIC firmware architecture

## System-level architecture

```mermaid
flowchart LR
    HOST[External serial host / debug terminal] <-->|EUSART\nRC7 RX / RC6 TX| MCU[PIC16LF18855\n32 MHz HFINTOSC]
    MCU --> APP[Application\nnewmain1.c]
    APP --> API[BQ25756E driver\nbq25756e.c / .h]
    API <-->|I2C2 / MSSP2\nRB1 SCL2, RB2 SDA2| IC[BQ25756E charger controller]
    IC --> PWR[External power stage\nand battery system]
    IC --> ADC[Internal ADC telemetry\nVAC / IAC / VBAT / IBAT]
    ADC --> API
    MCC[MCC-generated system,\nclock, pins, interrupts,\nI2C2 and EUSART drivers] --> MCU
```

The archive does not include the ePIC-side source or an explicit electrical interface specification. The diagram therefore labels the serial endpoint generically; it does not claim a verified ePIC protocol or pinout.

## Firmware responsibilities

1. **Startup:** `SYSTEM_Initialize()` configures the generated PIC system/peripheral drivers. The application enables global and peripheral interrupts and waits briefly before driver setup.
2. **Charger driver initialization:** `BQ25756E_init()` initializes the driver's software state and configures the BQ25756E ADC through I2C2.
3. **Configuration:** the selected application calls `BQ25756E_SetVFB(26)` after initialization.
4. **Telemetry:** driver helpers read 16-bit input/battery voltage and current registers, and status/fault functions decode charger state.
5. **Charge control:** the test loop requests repeated charging measurements, disables charging for a battery-only measurement, then enables charging again.
6. **Diagnostics:** the application uses EUSART print routines to expose values/status to a serial terminal or connected host.

## Source-of-truth notes

- The saved MPLAB project metadata selects `newmain1.c` as the application source. `main.c` and `driver/bq25756_driver.c` are alternative iterations, not active inputs in that saved configuration.
- The `.mc3` configuration and generated source map I2C2 to RB1/RB2 and EUSART to RC6/RC7.
- The target address value in the driver is `0x6A`. Confirm how the generated I2C host driver expects address arguments before changing it.
- This is a firmware/control-path diagram, not a full power-stage schematic. The external MOSFETs, inductors, current-sense path, protection circuitry and battery wiring are not described by the uploaded source archive.
