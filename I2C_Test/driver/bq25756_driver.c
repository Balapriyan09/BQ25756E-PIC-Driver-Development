#include "mcc_generated_files/system/system.h"

/*************************/
/* UART Functions*/
/*************************/
void EUART_Ready(){
    while(!EUSART_IsTxReady() == true);
}
bool EUART_RxReady(){
    if(!EUSART_IsRxReady() == true){
        return false;
    }
    return true;
}
void PrintString(const char* str) {
    while (*str != '\0') {
        EUART_Ready();
        EUSART_Write(*str);  // Send each character
        str++;
    }
}
void PrintNumber(uint16_t num) {
    char buf[6]; // Max 5 digits for uint16_t + null
    uint8_t i = 0;

    if (num == 0) {
        EUART_Ready();
        EUSART_Write('0');
        return;
    }

    while (num > 0) {
        buf[i++] = (num % 10) + '0';
        num /= 10;
    }
    while (i > 0) {
        EUART_Ready();
        EUSART_Write(buf[--i]);
    }
}
void PrintStatus(const char* label, uint8_t condition, const char* trueMsg, const char* falseMsg) {
    PrintString(label);
    PrintString(": ");
    if(condition){
        PrintString(trueMsg);
    }
    else{
        PrintString(falseMsg);
    }
    PrintString("\r\n");
}
uint8_t ascii_to_uint8(const char *str, uint8_t *out) {
    uint8_t result = 0;

    while (*str != '\0') {
        if (*str >= '0' && *str <= '9') {
            uint8_t temp= result * 10;
            uint8_t temp2= (*str - '0');
            result =  temp+temp2;
        } else {
            return 0; // Non-digit found
        }
        str++;
    }

    if (result > 255) { // Or use 31 if needed
        return 0;
    }

    *out = result;
    return 1;
}
void EUART_ReadCharData(char* buffer, uint8_t maxLen) {
    uint8_t i = 0;
    // Read data from UART into buffer directly
    while (EUART_RxReady() && i < maxLen - 1) {
        buffer[i] = EUSART_Read();
        i++;
    }
    // Null-terminate the string
    buffer[i] = '\0';
    // Print the received string
    PrintString("Received Data: ");
    PrintString(buffer);
}
uint8_t EUART_ReadIntegerData(){
    char data[3]={0};
    int i=0;
    while( EUART_RxReady()){
    data[i]=EUSART_Read();
    i++;
    }
    data[i]='\0';
//    PrintString("Received Data: ");
//    PrintString(data);
   if (ascii_to_uint8(data, &value)) {
//    PrintString("Converted number: ");
//    PrintNumber(value);
    return value;
    }
   else {
    PrintString("Invalid input or out of range\r\n");
    return 1;

   }
}
/*************************/
/* End UART Functions*/
/*************************/


/*************************/
/* I2C Functions*/
/*************************/


#define BQ25756E_ADDR 0x6A
//#define CHRG_VOL     0x17
const uint8_t GET_CUR = 0x2F;
const uint8_t GET_VOL =0x33;
const uint8_t stat_reg1= 0x21;
const uint8_t stat_reg2=0x22;
const uint8_t stat_reg3=0x23;
const uint8_t adc_reg =0x2B;
const uint8_t fault_reg=0x24;
const uint8_t adc_control_reg=0x2C;
const uint8_t INPUT_VAC=0x31;
const uint8_t INPUT_IAC=0x2D;
const uint8_t CHARGE_LIMIT=0x00;
volatile uint8_t data=0;
uint8_t value=0;

bool IS_Error(){
    return I2C2_ErrorGet();
}

bool I2C_WriteRegister(uint8_t address, uint8_t *reg_addr, uint8_t length) {
    // &reg_addr was wrong ? it's already a pointer
    if (!I2C2_Write(address, reg_addr, length)) {
        return false;
    }
    while(I2C2_IsBusy());
    if(IS_Error){
        return false;
    }
    return true;
}
bool I2C_ReadRegister(uint8_t address, uint8_t reg_addr,uint8_t *read_data){
    while (I2C2_IsBusy());
    if(!I2C_WriteRegister(address, &reg_addr, 1)){
        return false;
    }
    while (I2C2_IsBusy());
    if(IS_Error()) return false;
    if(!I2C2_Read(address, read_data, 1)) return false;
    while (I2C2_IsBusy());
    if(IS_Error()) return false;
    return true;
}


/*************************/
/* End I2C Functions*/
/*************************/

/************************************/
    /* BQ25756E ADC Initialisers*/
/***********************************/
bool initialise_ADC_control_register(){
    uint8_t adc_config[2] = {0};
    adc_config[0]=adc_reg;
    adc_config[1] |= (1 << 7); // ADC_EN = 1
    adc_config[1] |= (1 << 6); // ADC_RATE = 0 (Continuous Conversion)
    adc_config[1] |= (0 << 4); // ADC_SAMPLE = 00 (15-bit resolution)
    adc_config[1] |= (0 << 3); // ADC_AVG = 0 (Single value)
    if(!I2C_WriteRegister(BQ25756E_ADDR, adc_config, 2)){
        return false;
    }
}
bool initialise_ADC_channel_control_register(){
    uint8_t adc_config[2] = {0};
    adc_config[0]=adc_control_reg;
    adc_config[1] |= (0 << 6); // IBAT_ADC
    adc_config[1] |= (0 << 4); // VBAT_ADC
    adc_config[1] |= (0 << 1);
    if(!I2C_WriteRegister(BQ25756E_ADDR, adc_config, 2)){
        return false;
    }
}

void BQ25756_ADCInitialise(){
    initialise_ADC_channel_control_register();
    initialise_ADC_control_register();
}
/************************************/
  /* End BQ25756E ADC Initialisers*/
/***********************************/

/************************************/
  /* BQ25756E Read Voltage and Current */
/***********************************/

bool BQ25756E_Read16(uint8_t reg, uint16_t *value) {
    uint8_t lsb = 0, msb = 0;

    // Read LSB from register 'reg'
    if (!I2C_ReadRegister(BQ25756E_ADDR, reg, &lsb)) {
        return false;  // Read failed
    }

    // Read MSB from register 'reg + 1'
    if (!I2C_ReadRegister(BQ25756E_ADDR, reg + 1, &msb)) {
        return false;  // Read failed
    }

    // Combine MSB and LSB into a 16-bit value
    *value = ((uint16_t)msb << 8) | lsb;
    return true;  // Read successful
}
uint16_t BQ25756E_Read16(uint8_t reg) {
    uint8_t lsb =0;    
    uint8_t msb =0;
    I2C_ReadRegister(BQ25756E_ADDR, reg,&lsb);
    I2C_ReadRegister(BQ25756E_ADDR, reg + 1,&msb);
    return ((uint16_t)msb << 8) | lsb;
}
uint16_t BQ25756E_GetBatteryVoltage(void) {
    return BQ25756E_Read16(GET_VOL) * 2;
}
uint16_t BQ25756E_GetBatteryCurrent(void) {
    return BQ25756E_Read16(GET_CUR) * 2;
}
uint16_t BQ25756E_GetInputVoltage(void) {
    return BQ25756E_Read16(INPUT_VAC) * 2;
}
uint16_t BQ25756E_GetInputCurrent(void) {
    return (BQ25756E_Read16(INPUT_IAC) * 8) / 10;
}

//uint16_t BQ25756E_ReadVoltage(){
//    uint8_t rx_data[2];
//    rx_data[0] = I2C_ReadRegister(BQ25756E_ADDR, GET_VOL);      // Read LSB
//    rx_data[1] = I2C_ReadRegister(BQ25756E_ADDR, GET_VOL+1);
//    uint16_t raw_voltage = ((uint16_t)rx_data[1] << 8) | rx_data[0];
//    uint16_t voltage=raw_voltage*2;
////    PrintString("\nBattery Voltage_read : ");
////    PrintNumber(voltage);
////    PrintString("\r\n"); 
//    return voltage
//}
//void BQ25756E_ReadCurrent(){
//    uint8_t rx_data[2];
//    rx_data[0] = I2C_ReadRegister(BQ25756E_ADDR, GET_CUR);      // Read LSB
//    rx_data[1] = I2C_ReadRegister(BQ25756E_ADDR, GET_CUR+1); 
//    uint16_t raw_current = ((uint16_t)rx_data[1] << 8) | rx_data[0];
//    uint16_t current=raw_current*2;
//    PrintString("Battery Current_read : ");
//    PrintNumber(current);
//    PrintString("\r\n");
//}
//void BQ25756E_InputVoltage(){
//    uint8_t rx_data[2];
//    rx_data[0] = I2C_ReadRegister(BQ25756E_ADDR, INPUT_VAC);      // Read LSB
//    rx_data[1] = I2C_ReadRegister(BQ25756E_ADDR, INPUT_VAC+1);
//    uint16_t raw_voltage = ((uint16_t)rx_data[1] << 8) | rx_data[0];
//    uint16_t voltage=raw_voltage*2;
//    PrintString("Input Voltage_read : ");
//    PrintNumber(voltage);
//    PrintString("\r\n");
//}
//void BQ25756E_InputCurrent(){
//    uint8_t rx_data[2];
//    rx_data[0] = I2C_ReadRegister(BQ25756E_ADDR, INPUT_IAC);      // Read LSB
//    rx_data[1] = I2C_ReadRegister(BQ25756E_ADDR, INPUT_IAC+1); 
//    uint16_t raw_current = ((uint16_t)rx_data[1] << 8) | rx_data[0];
//    uint16_t current=(raw_current* 8/10);
//    PrintString(" Input Current_read : ");
//    PrintNumber(current);
//    PrintString("\r\n");
//}
/************************************/
  /* End Read Voltage and Current */
/***********************************/

/************************************/
  /* Set and read Battery Voltage */
/***********************************/
uint8_t Read_VFB(){
    uint8_t read_buf=0;
    I2C_ReadRegister(BQ25756E_ADDR,CHARGE_LIMIT,&read_buf);
    return read_buf;
}
bool Set_VFB(uint8_t v_fb){
    uint8_t reg_value[2]; // [0] is register address, [1] MSB, [2] LSB
    uint8_t read_buf =0;
    reg_value[0] = CHARGE_LIMIT; 
    I2C_ReadRegister(BQ25756E_ADDR, CHARGE_LIMIT,&read_buf);
    reg_value[1] = (read_buf & 0xE0) | (v_fb & 0x1F); //
    if(!I2C_WriteRegister(BQ25756E_ADDR,reg_value,2)){
        return false;
    }
    return true;
}
/************************************/
  /* End Function */
/***********************************/

/************************************/
  /* Charger Status Functions */
/***********************************/

void decode_charger_status1() {
    uint8_t status_reg = I2C_ReadRegister(BQ25756E_ADDR, stat_reg1);
    PrintString("Charger Status Register 1: ");
    PrintNumber(status_reg);
    uint8_t adc_done     = (status_reg >> 7) & 0x01;
    uint8_t iac_dpm      = (status_reg >> 6) & 0x01;
    uint8_t vac_dpm      = (status_reg >> 5) & 0x01;
    uint8_t watchdog     = (status_reg >> 3) & 0x01;
    uint8_t charge_phase = status_reg & 0x07;
    PrintStatus("\nADC conversion status ", adc_done, "Yes" ,"No");
    PrintString("\r\n");
    PrintStatus("IAC DPM Active ", iac_dpm , "In Input Current regulation", "Normal");
    PrintString("\r\n");
    PrintStatus("VAC DPM Active", vac_dpm ,"In Input voltage regulation" , "Normal");
    PrintString("\r\n");
    PrintStatus("Watchdog Expired ", watchdog ,"Yes" , "No");
    PrintString("\r\n");
    PrintString("Charge Phase : ");
    switch (charge_phase) {
        case 0x0: PrintString("Not Charging\n"); break;
        case 0x1: PrintString("Trickle Charge\n"); break;
        case 0x2: PrintString("Pre-Charge\n"); break;
        case 0x3: PrintString("Fast Charge\n"); break;
        case 0x4: PrintString("Taper Charge\n"); break;
        case 0x6: PrintString("Top-off Timer Charge\n"); break;
        case 0x7: PrintString("Charge Termination Done\n"); break;
        default:  PrintString("Unknown Status\n"); break;
    }
    PrintString("\r\n");
}
void decode_charger_status2(){
    uint8_t status_reg= I2C_ReadRegister(BQ25756E_ADDR, stat_reg2);
    PrintString("Charger Status Register 2: ");
    PrintNumber(status_reg);
    uint8_t pg_stat = (status_reg>>7)& 0x01;
    uint8_t ts_stat = (status_reg>>4)&0x07;
    uint8_t Max_power_stat= status_reg &0x3;
    PrintStatus("\nPower Good status : ", pg_stat , "Yes" , "No");
    PrintString("\r\n");
    PrintString("TS status : ");
    switch (ts_stat) {
        case 0x0: PrintString("Normal \n"); break;
        case 0x1: PrintString("TS Warm\n"); break;
        case 0x2: PrintString("TS Cool \n"); break;
        case 0x3: PrintString("TS cold\n"); break;
        case 0x4: PrintString("TS Hot \n"); break;
        default:  PrintString("Unknown Status\n"); break;
    }
    PrintString("\r\n");
    PrintString("Max Power Status : ");
    switch (Max_power_stat) {
        case 0x0: PrintString("MPPT Disabled \n"); break;
        case 0x1: PrintString("MPPT Enabled, Not Running \n"); break;
        case 0x2: PrintString("Full Panel Sweep In Progress\n"); break;
        case 0x3: PrintString("Max Power Voltage Detected \n"); break;
        default:  PrintString("Unknown Status\n"); break;
    }
    PrintString("\r\n");
}
void decode_charger_status3(){
    uint8_t status_reg = I2C_ReadRegister(BQ25756E_ADDR, stat_reg3);
    PrintString("Charger Status Register 3: ");
    PrintNumber(status_reg);
    uint8_t FSW_sync_status = (status_reg>>4)& 0x03;
    uint8_t cv_tmr_status = (status_reg>>4)&0x01;
    uint8_t reverse_status = (status_reg>>2 )&0x1;
    
    PrintStatus("\nCV Timer status ", cv_tmr_status, "Yes","No");
    switch (FSW_sync_status) {
        case 0x0: PrintString("Normal No external clock detected   \n"); break;
        case 0x1: PrintString("valid, clock detected \n"); break;
//        case 0x3: print f("Full Panel Sweep In Progress\n"); break;
        case 0x2: PrintString("Pin fault, (frequency out-of-range)\n"); break;
        default:  PrintString("Unknown Status\n"); break;
    }
    PrintStatus("Reverse status : ", reverse_status ,"Yes" , "No");

}
void fault_status(){
    uint8_t status_reg2= I2C_ReadRegister(BQ25756E_ADDR, fault_reg);
    PrintString("Fault Register: ");
    PrintNumber(status_reg2);
    uint8_t vac_uv_stat     = (status_reg2 >> 7) & 0x01;  // Bit 7
    uint8_t vac_ov_stat     = (status_reg2 >> 6) & 0x01;  // Bit 6
    uint8_t ibat_ocp_stat   = (status_reg2 >> 5) & 0x01;  // Bit 5
    uint8_t vbat_ov_stat    = (status_reg2 >> 4) & 0x01;  // Bit 4
    uint8_t tshut_stat      = (status_reg2 >> 3) & 0x01;  // Bit 3
    uint8_t chg_tmr_stat    = (status_reg2 >> 2) & 0x01;  // Bit 2
    uint8_t drv_okz_stat    = (status_reg2 >> 1) & 0x01;  // Bit 1
    PrintStatus("\nInput Under-Voltage: ", vac_uv_stat ,"YES (Fault)" ,"Normal");
    PrintString("\r\n");
    PrintStatus("Input Over-Voltage: ", vac_ov_stat , "YES (Fault)" , "Normal");
    PrintString("\r\n");
    PrintStatus("Battery Over-Current: ", ibat_ocp_stat ,"YES (Fault)" , "Normal");
    PrintString("\r\n");
    PrintStatus("Battery Over-Voltage: ", vbat_ov_stat , "YES (Fault)" , "Normal");
    PrintString("\r\n");
    PrintStatus("Thermal Shutdown: ", tshut_stat , "YES (Fault)" , "Normal");
    PrintString("\r\n");
    PrintStatus("Charge Safety Timer Expired: ", chg_tmr_stat , "YES" , "Normal");
    PrintString("\r\n");
    PrintStatus("DRV_SUP Status (Pin voltage): ", drv_okz_stat , "Fault" , "Normal");
    PrintString("\r\n");
}
/************************************/
  /* End Charger Status Functions */
/***********************************/
int main(void)
{
    SYSTEM_Initialize();
    // Enable the Global Interrupts 
    INTERRUPT_GlobalInterruptEnable(); 
    INTERRUPT_PeripheralInterruptEnable();  
    __delay_ms(100);
    initialise_ADC_control_register();
    initialise_ADC_channel_control_register();
    PrintString("Main: \n");
    while(1)
    {
        if(EUART_RxReady()){
         data=  EUART_ReadData();
            __delay_ms(100);
            PrintString("\n Data Received: ");
            PrintNumber(data);
            SET_VOLTAGE(data);
            __delay_ms(10);
        }
        ReadSetVoltage();
        BQ25756E_ReadVoltage();
        decode_charger_status1();
        decode_charger_status2();
        decode_charger_status3();
        fault_status();

        BQ25756E_InputCurrent();
        BQ25756E_InputVoltage();

        BQ25756E_ReadCurrent();
        __delay_ms(1000);
        
        
    }    
}