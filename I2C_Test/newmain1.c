#include "bq25756e.h"

void EUART_Ready(){
    while(!EUSART_IsTxReady() == true);
}
uint8_t value=0;
volatile uint8_t data=0;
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
uint8_t EUART_ReadData(){
    char data[3]={0};
    int i=0;
    
    while( EUART_RxReady()){
   
    data[i]=EUSART_Read();
    i++;
    }
    data[i]='\0';
    PrintString("Received Data: ");
    PrintString(data);
  
   if (ascii_to_uint8(data, &value)) {
    PrintString("Converted number: ");
    PrintNumber(value);
//    v_fb = value;  // Store the result
    return value;
} else {
    PrintString("Invalid input or out of range\r\n");
    return 1;

}
}



// CHARGER STATUS FUNCTIONS

void decode_charger_status1(){
   if(BQ25756E_ReadChargerStatus1()==BQ25756E_OK){
    PrintStatus("\nADC conversion status ", bq25756e.charge_status1.adc_done, "Yes" ,"No");
    PrintString("\r\n");
    PrintStatus("IAC DPM Active ", bq25756e.charge_status1.iac_dpm  , "In Input Current regulation", "Normal");
    PrintString("\r\n");
    PrintStatus("VAC DPM Active", bq25756e.charge_status1.vac_dpm ,"In Input voltage regulation" , "Normal");
    PrintString("\r\n");
    PrintStatus("Watchdog Expired ", bq25756e.charge_status1.watchdog_expired ,"Yes" , "No");
    PrintString("\r\n");
    PrintString("Charge Phase : ");
    switch (bq25756e.charge_status1.charge_phase) {
        case 0x0: PrintString("Not Charging\n"); break;
        case 0x1: PrintString("Trickle Charge\n"); break;
        case 0x2: PrintString("Pre-Charge\n"); break;
        case 0x3: PrintString("Fast Charge\n"); break;
        case 0x4: PrintString("Taper Charge\n"); break;
        case 0x6: PrintString("Top-off Timer Charge\n"); break;
        case 0x7: PrintString("Charge Termination Done\n"); break;
        default:  PrintString("Unknown Status\n"); break;
    }}
   else{
       PrintString("ERROR CHARGER STATUS 1");
   }
}

void decode_charger_status2(){
    if(BQ25756E_ReadChargerStatus2()==BQ25756E_OK){
    PrintStatus("\nPower Good status : ", bq25756e.charge_status2.power_good  , "Yes" , "No");
    PrintString("\r\n");
    PrintString("TS status : ");
    switch (bq25756e.charge_status2.ts_status) {
        case 0x0: PrintString("Normal \n"); break;
        case 0x1: PrintString("TS Warm\n"); break;
        case 0x2: PrintString("TS Cool \n"); break;
        case 0x3: PrintString("TS cold\n"); break;
        case 0x4: PrintString("TS Hot \n"); break;
        default:  PrintString("Unknown Status\n"); break;
    }
    PrintString("\r\n");
    PrintString("Max Power Status : ");
    switch (bq25756e.charge_status2.max_power_status) {
        case 0x0: PrintString("MPPT Disabled \n"); break;
        case 0x1: PrintString("MPPT Enabled, Not Running \n"); break;
        case 0x2: PrintString("Full Panel Sweep In Progress\n"); break;
        case 0x3: PrintString("Max Power Voltage Detected \n"); break;
        default:  PrintString("Unknown Status\n"); break;
    }
    PrintString("\r\n");
    }
    
   else{
       PrintString("ERROR CHARGER STATUS 2");
   }
}

void decode_charger_status3(){
 if(BQ25756E_ReadChargerStatus1()==BQ25756E_OK){
    PrintStatus("\nCV Timer status ",bq25756e.charge_status3.cv_timer_status, "Yes","No");
    switch (bq25756e.charge_status3.fsw_sync_status) {
        case 0x0: PrintString("Normal No external clock detected   \n"); break;
        case 0x1: PrintString("valid, clock detected \n"); break;
        case 0x2: PrintString("Pin fault, (frequency out-of-range)\n"); break;
        default:  PrintString("Unknown Status\n"); break;
    }
    PrintStatus("Reverse status : ", bq25756e.charge_status3.reverse_status ,"Yes" , "No");
    
    }
 else{
       PrintString("ERROR CHARGER STATUS 3");
   }
}

void fault_status(){
    if(BQ25756E_ReadFaultStatus()==BQ25756E_OK){
    PrintStatus("\nInput Under-Voltage: ", bq25756e.fault_status.vac_undervoltage ,"YES (Fault)" ,"Normal");
    PrintString("\r\n");
    PrintStatus("Input Over-Voltage: ", bq25756e.fault_status.vac_overvoltage , "YES (Fault)" , "Normal");
    PrintString("\r\n");
    PrintStatus("Battery Over-Current: ", bq25756e.fault_status.ibat_overcurrent ,"YES (Fault)" , "Normal");
    PrintString("\r\n");
    PrintStatus("Battery Over-Voltage: ", bq25756e.fault_status.vbat_overvoltage , "YES (Fault)" , "Normal");
    PrintString("\r\n");
    PrintStatus("Thermal Shutdown: ", bq25756e.fault_status.thermal_shutdown , "YES (Fault)" , "Normal");
    PrintString("\r\n");
    PrintStatus("Charge Safety Timer Expired: ", bq25756e.fault_status.charge_timer_expired , "YES" , "Normal");
    PrintString("\r\n");
    PrintStatus("DRV_SUP Status (Pin voltage): ", bq25756e.fault_status.drv_sup_fault , "Fault" , "Normal");
    PrintString("\r\n");
    
    }
    
 else{
       PrintString("ERROR FAULT STATUS ");
   }
}
void intialise_adc(){
        if(!AdcIntialise()){
            PrintString("NOT updated");
        }
       if(!AdcChannelControlInitialise()){
            PrintString("NOT updated");
        }
}


//void getparameter(){
//         intialise_adc();
//         BQ25756E_GetBatteryVoltage();
//         BQ25756E_GetBatteryCurrent();
//         BQ25756E_GetInputCurrent();
//         BQ25756E_GetInputVoltage();
//         PrintString("\nINPUT VOLTAGE: ");
//         PrintNumber(bq25756e.input_voltage);
//         PrintString("\nINPUT CURRENT: ");
//         PrintNumber(bq25756e.input_current);
//         PrintString("\nBATTERY VOLTAGE: ");
//         PrintNumber(bq25756e.battery_voltage);
//         PrintString("\nBATTERY CURRENT: ");
//         PrintNumber(bq25756e.battery_current);
//    
////         PrintString("\nVFB Voltage");
////         PrintNumber(bq25756e.vfb);
////         PrintString("\nICHRG CURRENT");
////         PrintNumber(bq25756e.ichrg);
//         PrintString("Charger Enable Status: ");
//         PrintNumber(bq25756e.charger_enable);
//         PrintString("\r\n");
//}



void getparameter(bool data){
    
    if(data){
        intialise_adc();
        __delay_ms(24);
        PrintString("\n<----CHARGING ON---->");
         
         BQ25756E_GetInputCurrent();
         BQ25756E_GetBatteryVoltage();
         BQ25756E_GetBatteryCurrent();
         BQ25756E_GetInputVoltage();
        __delay_ms(2); 
         BQ25756E_GetBatteryVoltage();
         BQ25756E_GetBatteryCurrent();
         PrintString("\nINPUT VOLTAGE: ");
         PrintNumber(bq25756e.input_voltage);
         PrintString("\nINPUT CURRENT: ");
         PrintNumber(bq25756e.input_current);
         PrintString("\nCHARGING VOLTAGE: ");
         PrintNumber(bq25756e.battery_voltage);
         PrintString("\nCHARGING CURRENT: ");
         PrintNumber(bq25756e.battery_current);
//         PrintString("Charger Enable Status: ");
//         PrintNumber(bq25756e.charger_enable);
    }
    
    else{
        intialise_adc();
        __delay_ms(24);
         PrintString("\n<----CHARGING OFF---->");
         
         BQ25756E_GetBatteryVoltage();
         BQ25756E_GetBatteryCurrent();
         __delay_ms(2); 
         BQ25756E_GetBatteryVoltage();
         BQ25756E_GetBatteryCurrent();
         PrintString("\nBATTERY VOLTAGE: ");
         PrintNumber(bq25756e.battery_voltage);
         PrintString("\nBATTERY CURRENT: ");
         PrintNumber(bq25756e.battery_current);
//         PrintString("Charger Enable Status: ");
//         PrintNumber(bq25756e.charger_enable);
    }
    PrintString("\n\n");
}

int main(void){
    SYSTEM_Initialize();
    INTERRUPT_GlobalInterruptEnable(); 
    INTERRUPT_PeripheralInterruptEnable();  
    __delay_ms(100);
    BQ25756E_init();
    BQ25756E_SetVFB(26);
    PrintString("Main: \n");
    while(1){
//         if(EUART_RxReady()){
//         data=  EUART_ReadData();
//         __delay_ms(10);
//         PrintString("\n Data Received: ");
//         PrintNumber(data);
//         BQ25756E_ChargerEnable(data);
//         if(data){

//         BQ25756_SetICHG(2000);
//         }
//         else{
//         BQ25756E_SetVFB(0);
//         BQ25756_SetICHG(0);
//         }
//         
//         BQ25756E_ReadVFB();
//         BQ25756_ReadICHG();
//         __delay_ms(10);
//         }
//         PrintString("\n<----CHARGING ON---->");
//         BQ25756E_ChargerEnable(1);
//         __delay_ms(1000);
//         getparameter();
//         
//         PrintString("\n\n");
//         PrintString("\n<----CHARGING OFF---->");
//         BQ25756E_ChargerEnable(0);
//         __delay_ms(20);
//         getparameter();
//         
//         PrintString("\n\n");
//         decode_charger_status1();
//         decode_charger_status2();
//         decode_charger_status3();
//         fault_status();
//         __delay_ms(1000);
        
         
//         PrintString("\n<----CHARGING ON---->");
//         
//         BQ25756E_ChargerEnable(1);
//         intialise_adc();
//         BQ25756E_GetInputVoltage();
//         BQ25756E_GetInputCurrent();
//         BQ25756E_GetBatteryVoltage();
//         BQ25756E_GetBatteryCurrent();
//         PrintString("\nCHARGING VOLTAGE: ");
//         PrintNumber(bq25756e.battery_voltage);
//         PrintString("\nCHARGING CURRENT: ");
//         PrintNumber(bq25756e.battery_current);
//         PrintString("\nINPUT VOLTAGE: ");
//         PrintNumber(bq25756e.input_voltage);
//         PrintString("\nINPUT CURRENT: ");
//         PrintNumber(bq25756e.input_current);
//         PrintString("\n\n");
//         
//        
//         __delay_ms(20);
//         PrintString("\n<----CHARGING OFF---->");
//         BQ25756E_ChargerEnable(0);
//         intialise_adc();
//         BQ25756E_GetBatteryVoltage();
//         BQ25756E_GetBatteryCurrent();
//         PrintString("\nBATTERY VOLTAGE: ");
//         PrintNumber(bq25756e.battery_voltage);
//         PrintString("\nBATTERY CURRENT: ");
//         PrintNumber(bq25756e.battery_current);
//         PrintString("\n\n");
//         __delay_ms(1000);

        //charger off
        //20 ms delay
        
        
        for(int i=0;i<10;i++)
        {
            getparameter(1);  //Charging data
            __delay_ms(1000);
        }
      
        
        
        BQ25756E_ChargerEnable(0); //Disable
        __delay_ms(10);
        getparameter(0); //Battery data
        BQ25756E_ChargerEnable(1);
        
        
         //enable charge
         //100ms delay
        
         //900ms delay
         
    }
    
}
