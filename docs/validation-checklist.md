# Hardware validation checklist — BQ25756E PIC firmware

This list records review points visible from the supplied source; it is not a test report.

- [ ] Confirm PIC16LF18855 package, board pin mapping, supply rails and oscillator setup.
- [ ] Confirm RB1/RB2 I2C2 mapping, pull-ups, bus speed, and the generated driver's address convention for `0x6A`.
- [ ] Verify every BQ25756E register address, writable bit, reserved bit and bit-field interpretation against the current datasheet.
- [ ] Verify the ADC enable/channel configuration and all conversion factors / displayed units.
- [ ] Test I2C NACK, bus-stuck, timeout and recovery paths. Current busy-wait loops need a bounded timeout strategy before production use.
- [ ] Confirm charge-voltage and charge-current limits, read-modify-write behavior, and rejected input handling.
- [ ] Validate charge enable/disable sequencing, watchdog configuration, TS/temperature behavior, fault response and restart policy.
- [ ] Verify the selected application's repeated charge enable/disable loop is suitable for the intended system workflow.
- [ ] Perform bench bring-up with a current-limited supply and no battery first; use the approved hardware validation procedure before attaching a battery.
- [ ] Record actual hardware test conditions and measured results separately; none are asserted by this repository update.
