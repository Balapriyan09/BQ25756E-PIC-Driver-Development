#include "bq25756e.h"


BQ25756E_t bq25756e;

bool AdcIntialise();
bool AdcChannelControlInitialise();


void BQ25756E_init(void){
    bq25756e.battery_current = 0;
    bq25756e.battery_voltage = 0;
    bq25756e.input_voltage=0;
    bq25756e.input_current=0;
    bq25756e.vfb=30;
    bq25756e.ichrg=5000;
    AdcIntialise();
    AdcChannelControlInitialise(); 
}

bool IsError(){
    return (I2C2_ErrorGet());
}

bool BQ25756E_WriteRegister(uint8_t *reg_addr, uint8_t length) {
    if (!I2C2_Write(BQ25756E_ADDR, reg_addr, length)) {
        return false;
    }
    while(I2C2_IsBusy());
    if(IsError()){
        return false;
    }
    return true;
}

bool BQ25756E_ReadRegister(uint8_t reg_addr,uint8_t *read_data){
    while (I2C2_IsBusy());
    if(!BQ25756E_WriteRegister(&reg_addr, 1)){
        return false;
    }
    while (I2C2_IsBusy());
    if(IsError()) return false;
    if(!I2C2_Read(BQ25756E_ADDR,read_data, 1)) return false;
    while (I2C2_IsBusy());
    if(IsError()) return false;
    return true;
}

bool AdcIntialise(){
    uint8_t adc_config[2] = {0};
    adc_config[0]=ADC_REG;
    adc_config[1] = ADC_EN | ADC_RATE | ADC_SAMPLE | ADC_AVG;
    if(!BQ25756E_WriteRegister(adc_config, 2)){
        return false;
    }
    return true;
}

bool AdcChannelControlInitialise(){
    uint8_t adc_config[2] = {0};
    adc_config[0]=ADC_CHANNEL_REG;
    adc_config[1] |= (0 << 7); // IAC_ADC
    adc_config[1] |= (0 << 6); // IBAT_ADC
    adc_config[1] |= (0 << 5); // VAC_ADC
    adc_config[1] |= (0 << 4); // VBAT_ADC
    adc_config[1] |= (0 << 1);  //V_FB
    if(!BQ25756E_WriteRegister(adc_config, 2)){
        return false;
    }
    return true;
}

BQ25756E_Status BQ25756E_ReadChargerStatus1() {
    uint8_t reg_val;
    if (!BQ25756E_ReadRegister(STATUS_REG1, &reg_val)) {
        return BQ25756E_ERROR;
    }
    bq25756e.charge_status1.adc_done          = (reg_val >> 7) & 0x01;
    bq25756e.charge_status1.iac_dpm           = (reg_val >> 6) & 0x01;
    bq25756e.charge_status1.vac_dpm           = (reg_val >> 5) & 0x01;
    bq25756e.charge_status1.watchdog_expired  = (reg_val >> 3) & 0x01;
    bq25756e.charge_status1.charge_phase      = reg_val & 0x07;
    return BQ25756E_OK;
}

BQ25756E_Status BQ25756E_ReadChargerStatus2() {
    uint8_t reg_val;
    if (!BQ25756E_ReadRegister(STATUS_REG2, &reg_val)) {
        return BQ25756E_ERROR;
    }
    bq25756e.charge_status2.power_good       = (reg_val >> 7) & 0x01;
    bq25756e.charge_status2.ts_status        = (reg_val >> 4) & 0x07;
    bq25756e.charge_status2.max_power_status = reg_val & 0x03;

    return BQ25756E_OK;
}

BQ25756E_Status BQ25756E_ReadChargerStatus3() {
    uint8_t reg_val;
    if (!BQ25756E_ReadRegister(STATUS_REG3, &reg_val)) {
        return BQ25756E_ERROR;
    }
    bq25756e.charge_status3.fsw_sync_status  = (reg_val >> 4) & 0x03;
    bq25756e.charge_status3.cv_timer_status  = (reg_val >> 3) & 0x01;
    bq25756e.charge_status3.reverse_status   = (reg_val >> 2) & 0x01;

    return BQ25756E_OK;
}

BQ25756E_Status BQ25756E_ReadFaultStatus() {
    uint8_t reg_val;
    if (!BQ25756E_ReadRegister(FAULT_REG, &reg_val)) {
        return BQ25756E_ERROR;
    }
    bq25756e.fault_status.vac_undervoltage    = (reg_val >> 7) & 0x01;
    bq25756e.fault_status.vac_overvoltage     = (reg_val >> 6) & 0x01;
    bq25756e.fault_status.ibat_overcurrent    = (reg_val >> 5) & 0x01;
    bq25756e.fault_status.vbat_overvoltage    = (reg_val >> 4) & 0x01;
    bq25756e.fault_status.thermal_shutdown    = (reg_val >> 3) & 0x01;
    bq25756e.fault_status.charge_timer_expired= (reg_val >> 2) & 0x01;
    bq25756e.fault_status.drv_sup_fault       = (reg_val >> 1) & 0x01;

    return BQ25756E_OK;
}

bool BQ25756E_Read16(uint8_t reg, uint16_t *value) {
    uint8_t lsb = 0, msb = 0;
    if (!BQ25756E_ReadRegister(reg, &lsb)) {
        return false; 
    }
    if (!BQ25756E_ReadRegister(reg + 1, &msb)) {
        return false;
    }
    // Combine MSB and LSB into a 16-bit value
    *value = ((uint16_t)msb << 8) | lsb;
    return true; 
}

bool BQ25756E_GetInputVoltage() {
    uint16_t raw = 0;
    if (!BQ25756E_Read16(VAC_REG, &raw)) {
        return false;  // read failed
    }
    // Conversion factor (2 mV per bit)
    bq25756e.input_voltage = raw * 2;
    return true;
}

bool BQ25756E_GetInputCurrent(){
    uint16_t raw=0;
    if(!BQ25756E_Read16(IAC_REG,&raw)){
        return false;
    }
    // Conversion factor (0.8 mV per bit)
    bq25756e.input_current=(raw*8)/10;
    return true;
}

bool BQ25756E_GetBatteryVoltage(){
    uint16_t raw=0;
    if(!BQ25756E_Read16(VBAT_REG,&raw)){
        return false;
    }
    // Conversion factor (2 mV per bit)
    bq25756e.battery_voltage= raw*2;
    
    return true;
}

bool BQ25756E_GetBatteryCurrent(){
    uint16_t raw=0;
    if(!BQ25756E_Read16(IBAT_REG,&raw)){
        return false;
    }
    // Conversion factor (2 mV per bit)
    bq25756e.battery_current=raw*2;
    return true;
}

bool BQ25756E_ReadVFB(){
    uint8_t read_buf;
    if(!BQ25756E_ReadRegister(CHARGE_VOLTAGE_LIMIT,&read_buf)){
        return false;
    }
    bq25756e.vfb=read_buf;
    return true;
}

bool BQ25756E_SetVFB(uint8_t v_fb){
    if(v_fb>31){
        return false;
    }
    uint8_t reg_value[2]; // [0] is register address, [1] MSB, [2] LSB
    uint8_t read_buf =0;
    reg_value[0] = CHARGE_VOLTAGE_LIMIT; 
    BQ25756E_ReadRegister(CHARGE_VOLTAGE_LIMIT,&read_buf);
    reg_value[1] = (read_buf & 0xE0) | (v_fb & 0x1F); //
    if(!BQ25756E_WriteRegister(reg_value,2)){
        return false;
    }
    return true;
}

bool BQ25756_SetICHG(uint16_t current_mA){
    // Calculate bits for ICHG_REG
    uint16_t ichg_bits = current_mA / 50;

    // Clamp to allowed range (400 mA to 20000 mA)
    if (ichg_bits < 8) ichg_bits = 8;       // 400mA / 50 = 8
    if (ichg_bits > 0x190) ichg_bits = 0x190;  // max 20,000mA / 50 = 0x190 (400 decimal)

    // Shift bits into bits 10:2
    uint16_t reg_value = ichg_bits << 2;

    // Prepare buffer: [register addr][LSB][MSB]
    uint8_t buffer[3];
    buffer[0] = 0x02;                    // ICHG_REG address
    buffer[1] = reg_value & 0xFF;       // LSB
    buffer[2] = (reg_value >> 8) & 0xFF; // MSB

    // Call your write function
    if(!BQ25756E_WriteRegister(buffer, sizeof(buffer))){
        return false;
    }
    return true;
}

bool BQ25756_ReadICHG(){   
    uint8_t lsb = 0;
    uint8_t msb =0;
    if(!BQ25756E_ReadRegister(CHARGE_CURRENT_LIMIT,&lsb)){
        return false;
    }
    if(!BQ25756E_ReadRegister(CHARGE_CURRENT_LIMIT+1,&msb)){
        return false;
    }
    uint16_t reg_value = ((uint16_t)msb << 8) | lsb;
    uint16_t ichg_bits = (reg_value & 0x07FC) >> 2;
    bq25756e.ichrg= ichg_bits * 50;
    return true;
}

bool BQ25756E_ChargerEnable(bool en_chrg){
    uint8_t charger_control[2]={0};
    charger_control[0]=CHARGE_CONTROL_REG;
    charger_control[1] |= (1 << 7);     // Battery auto-recharge threshold
    charger_control[1] |= (1 << 6);     // Battery auto-recharge threshold
    charger_control[1] |= (0 << 5);     // Watchdog timer reset control
    charger_control[1] |= (0 << 3);     // Controls the EN_CHG bit when WATCHDOG expires
    charger_control[1] |= (0 << 2);     // HIZ mode enable
    charger_control[1] |= (0 << 1);     //Battery Load (IBAT_LOAD) Enable
    charger_control[1] |= (1 << 4);     //  /CE pin(hardware pin) function disable
    if(en_chrg){
    charger_control[1] |= 1;            // Charge enable control
    bq25756e.charger_enable=true;
    }
    else{
//    charger_control[1] |= (0 << 4);     //  /CE pin(hardware pin) function disable
    charger_control[1] |= 0;            // Charge enable control
    bq25756e.charger_enable=false;
    }
    if(!BQ25756E_WriteRegister(charger_control, 2)){
        return false;
    }
    return true;
}