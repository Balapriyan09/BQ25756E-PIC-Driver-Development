//#include "mcc_generated_files/mcc.h"
//#include "mcc_generated_files/i2c1_master.h"
//
//#include "mcc_generated_files/examples/i2c1_master_example.h"
//
//#define BQ25756E_addr 0x6A
//#define CHRG_VOL     0x17
//uint16_t Set_mVolt=28000;
//uint8_t stat_reg1=0x21;
//uint8_t stat_reg2=0x22;
//uint8_t stat_reg3=0x23;
//uint8_t adc_reg =0x2B;
//uint8_t fault_reg=0x24;
//uint8_t adc_control_reg=0x2C;
////void PrintString(const char* str) {
////    while (*str != '\0') {
////        EUSART_Write(*str);  // Send each character
////        str++;
////    }
////}
////void PrintNumber(uint16_t num) {
////    char buf[6]; // Max 5 digits for uint16_t + null
////    uint8_t i = 0;
////
////    if (num == 0) {
////        EUSART_Write('0');
////        return;
////    }
////
////    while (num > 0) {
////        buf[i++] = (num % 10) + '0';
////        num /= 10;
////    }
////    while (i > 0) {
////        EUSART_Write(buf[--i]);
////    }
////}
//
//
//void I2C1_WriteNBytes1(i2c1_address_t address, uint8_t* data, size_t len){
//TRISBbits.TRISB1 = 1; // SDA as input
//TRISBbits.TRISB2 = 1; // SCL as input
//
//
//    I2C1_Open(address);
//    PIR3bits.SSP1IF = 0;
//    SSP1CON2bits.SEN = 1;
//    while(SSP1CON2bits.SEN);
//    
//    while (!PIR3bits.SSP1IF);  // Wait for flag
//
//    while(!I2C1_Open(address)); // sit here until we get the bus..
//    
//    
//    I2C1_SetBuffer(data,len);
//    I2C1_SetAddressNackCallback(NULL,NULL); //NACK polling?
//    
//    I2C1_MasterWrite();
//    PrintString("Write");
//    while(I2C1_BUSY == I2C1_Close()); // sit here until finished.
//}
//
//void I2C1_ReadNBytes1(i2c1_address_t address, uint8_t *data, size_t len){
//    while(!I2C1_Open(address)); // sit here until we get the bus..
//    I2C1_SetBuffer(data,len);
//    I2C1_MasterRead();
//    while(I2C1_BUSY == I2C1_Close()); // sit here until finished.
//}
//void PrintStatus(const char* label, uint8_t condition, const char* trueMsg, const char* falseMsg) {
//    PrintString(label);
//    PrintString(": ");
//    if(condition){
//        PrintString(trueMsg);
//    }
//    else{
//        PrintString(falseMsg);
//    }
//    PrintString("\r\n");
//}
//void decode_charger_status1() {
//    
//    uint8_t status_reg;
//    
////    //read i2c
//    I2C1_WriteNBytes1(BQ25756E_addr,&stat_reg1,sizeof(stat_reg1));
//    I2C1_ReadNBytes1(BQ25756E_addr,&status_reg,sizeof(status_reg));
//    
////    status_reg = I2C1_Read1ByteRegister(BQ25756E_addr,stat_reg1);
//    
//    
//    uint8_t adc_done     = (status_reg >> 7) & 0x01;
//    uint8_t iac_dpm      = (status_reg >> 6) & 0x01;
//    uint8_t vac_dpm      = (status_reg >> 5) & 0x01;
//    uint8_t watchdog     = (status_reg >> 3) & 0x01;
//    uint8_t charge_phase = status_reg & 0x07;
//
//    PrintStatus("ADC conversion status : ", adc_done, "Yes" ,"No");
//    PrintString("\r\n");
//    PrintStatus("IAC DPM Active: ", iac_dpm , "Normal", "In Input Current regulation");
//    PrintString("\r\n");
//    PrintStatus("VAC DPM Active: ", vac_dpm ,"Yes" , "No");
//    PrintString("\r\n");
//    PrintStatus("Watchdog Expired: ", watchdog ,"Yes" , "No");
//    PrintString("\r\n");
//
//    PrintString("Charge Phase: ");
//    switch (charge_phase) {
//        case 0x0: PrintString("Not Charging\n"); break;
//        case 0x1: PrintString("Trickle Charge\n"); break;
//        case 0x2: PrintString("Pre-Charge\n"); break;
//        case 0x3: PrintString("Fast Charge\n"); break;
//        case 0x4: PrintString("Taper Charge\n"); break;
//        case 0x6: PrintString("Top-off Timer Charge\n"); break;
//        case 0x7: PrintString("Charge Termination Done\n"); break;
//        default:  PrintString("Unknown Status\n"); break;
//    }
//    PrintString("\r\n");
//}
//
//
//void main(void){
//    SYSTEM_Initialize();
//    __delay_ms(100);
//    PrintString("Main\n");
//    while (1)
//    {
//        PrintString("Loop\n");
//        I2C1_TestStart();
////        for(uint16_t addr = 0x00; addr < 0x80; addr++) {
////        if(I2C1_Open(addr)) {
////        PrintString("Found device at: ");
////        PrintNumber(addr);
////        I2C1_Close();
////    }}
//
////        PrintNumber(I2C1_BUSY);
//        decode_charger_status1();
////        PrintString("Current_read : ");
////        PrintNumber(24);
////        PrintString("\r\n");
////        
////        PrintStatus("DRV_SUP Status (Pin voltage): ", 10 , "Normal" , "Fault");
//        // Your main loop code
//        
//        __delay_ms(1000);
//    }
//}


/**
\file
\addtogroup doc_driver_i2c_example
\brief This file contains sample source codes to demonstrate the I2C SIMPLE Foundation Services APIs.

The example works like this:
1. In this example, we will use I2C SIMPLE drivers to communicate with EEPROM 24LC256
2. First, we will write a block of data to EEPROM. Then we will read the data we wrote into it.
3. We will use UART/EUSART to display what we wrote and read from the EEPROM
    
Hardware Connections
1. Connect the 24LC256 EEPROM to the device:
    - Add Pull up resistors as per the 24LC256 data sheet recommendations
    - Have a common ground connected
    - Connect the appropriate SCL and SDA pins

For this example application to work the following needs to be done:
1. Configure SCL and SDA pins in pin manager (Connected to SCL and SDA of EEPROM 24LC256)
2. Add Delay Foundation Services library
3. Configure the I2C Clock frequency to 100 KHz
4. Add and configure the EUSART/UART module as follows:
    - Enable EUSART: ticked
    - Enable Transmit: ticked
    - Redirect STDIO to USART: ticked
    - Select TX and RX pins in Pin Manager Grid View.
5. Connect the board to a laptop serial port.
6. Open a serial port terminal application (i.e. PuTTY or TeraTerm)
7. Configure the serial port application to the following settings:
    - Baud Speed: same as the UART configuration
    - Data: same as the UART configuration
    - Parity: none
    - Stop bits: same as the UART configuration
    - Flow control: none
    - Receive: Carriage Return
    - Transmit: Carriage Return
    - Local Echo: On
8. Call I2CSIMPLE_example() in the main function.

\copyright (c) 2020 Microchip Technology Inc. and its subsidiaries.
\page License
    (c) 2020 Microchip Technology Inc. and its subsidiaries. You may use this
    software and any derivatives exclusively with Microchip products.

    THIS SOFTWARE IS SUPPLIED BY MICROCHIP "AS IS". NO WARRANTIES, WHETHER
    EXPRESS, IMPLIED OR STATUTORY, APPLY TO THIS SOFTWARE, INCLUDING ANY IMPLIED
    WARRANTIES OF NON-INFRINGEMENT, MERCHANTABILITY, AND FITNESS FOR A
    PARTICULAR PURPOSE, OR ITS INTERACTION WITH MICROCHIP PRODUCTS, COMBINATION
    WITH ANY OTHER PRODUCTS, OR USE IN ANY APPLICATION.

    IN NO EVENT WILL MICROCHIP BE LIABLE FOR ANY INDIRECT, SPECIAL, PUNITIVE,
    INCIDENTAL OR CONSEQUENTIAL LOSS, DAMAGE, COST OR EXPENSE OF ANY KIND
    WHATSOEVER RELATED TO THE SOFTWARE, HOWEVER CAUSED, EVEN IF MICROCHIP HAS
    BEEN ADVISED OF THE POSSIBILITY OR THE DAMAGES ARE FORESEEABLE. TO THE
    FULLEST EXTENT ALLOWED BY LAW, MICROCHIP'S TOTAL LIABILITY ON ALL CLAIMS IN
    ANY WAY RELATED TO THIS SOFTWARE WILL NOT EXCEED THE AMOUNT OF FEES, IF ANY,
    THAT YOU HAVE PAID DIRECTLY TO MICROCHIP FOR THIS SOFTWARE.

    MICROCHIP PROVIDES THIS SOFTWARE CONDITIONALLY UPON YOUR ACCEPTANCE OF THESE
    TERMS.
*/

#include "mcc_generated_files/mcc.h"
#include <stdio.h>

#define EEPROM_DEVICE_ADDRESS 0x50

/**
 *  \ingroup doc_driver_i2c_example
 *  \brief Call this function to run the example
 *  
 *  \param none
 *  
 *  \return none
 */
void main()
{
    // Note that the first 2 bytes of the data to be send will be EEPROM high and low Address respectively.
    // Since we are writing to locations starting from 0x0000, the first 2 bytes will be 0x00.
    // The actual data be written starts from 3rd index of the array
    uint8_t i=0;
    uint8_t sendData[17] = {0x00,0x00,0xA1,0xA2,0xA3,0xA4,0xA5,0xA6,0xA7,0xA8,0xA9,0xAA,0xAB,0xAC,0xAD,0xAE,0xAF};
    uint8_t receiveData[15];
	 
    i2c_writeNBytes(EEPROM_DEVICE_ADDRESS,sendData,sizeof(sendData)); // Writes sendData[] to EEPROM
    // Sent data is temporarily stored in the on-chip page buffer, and will be written into memory once the master has transmitted a Stop condition.
    // The delay is to make sure EEPROM gets enough time to write from on-chip page buffer to memory.
    __delay_ms(10); 
	
    //Before we start reading the EEPROM, we understand the EEPROM is currently pointing to the (last write location + 1).

    //For reading from EEPROM, we need to set the EEPROM address to the location we want to start reading from.
    // For this purpose, we will first send the EEPROM high and low address to point to the correct location.
    //For our example we are reading from 0x0000.
    i2c_writeNBytes(EEPROM_DEVICE_ADDRESS,sendData,2);

    //Once the eeprom address is set, we can simply start reading N number of bytes starting from that location.
    i2c_readNBytes(EEPROM_DEVICE_ADDRESS,receiveData,sizeof(receiveData));
	
    //Print data to serial terminal
    printf("EEPROM High Address:0x%x\n\r",sendData[0]);
    printf("EEPROM Low Address:0x%x\n\r",sendData[1]);
    printf("\nData to be written to EEPROM:\n\n\r");
    for(i=2;i<sizeof(sendData);i++)
    {
        printf("0x%x  ",sendData[i]);
        if((i%5)==1)
            printf("\n\r");
    }
    
    printf("\n\rEEPROM Read Data:\n\n\r");
    
    for(i=0;i<sizeof(receiveData);i++)
    {
        printf("0x%x  ",receiveData[i]);
        if(((i+1)%5)==0){
            printf("\n\r");
        }
    }
    printf("-----------------------------------------------\n\r");
    while (1){
        printf("loop");
    }
}
/**
 End of File
*/


