#include "../pins.h"

void PIN_MANAGER_Initialize(void)
{
    LATA = 0x0;
    LATB = 0x6;
    LATC = 0x0;
    TRISA = 0xFF;
    TRISB = 0xF7;
    TRISC = 0xBF;
    ANSELA = 0xFF;
    ANSELB = 0xF1;
    ANSELC = 0x7F;
    WPUA = 0x0;
    WPUB = 0xE;
    WPUC = 0x0;
    WPUE = 0x0;
    ODCONA = 0x0;
    ODCONB = 0x0;
    ODCONC = 0x0;
    SLRCONA = 0xFF;
    SLRCONB = 0xFF;
    SLRCONC = 0xFF;
    INLVLA = 0xFF;
    INLVLB = 0xFF;
    INLVLC = 0xFF;
    INLVLE = 0x0;
    RXPPS = 0x17;
    RC6PPS = 0x10;
    SSP2CLKPPS = 0x9;
    RB1PPS = 0x16;
    SSP2DATPPS = 0xA;
    RB2PPS = 0x17;
    IOCAP = 0x0;
    IOCAN = 0x0;
    IOCAF = 0x0;
    IOCBP = 0x0;
    IOCBN = 0x0;
    IOCBF = 0x0;
    IOCCP = 0x0;
    IOCCN = 0x0;
    IOCCF = 0x0;
    IOCEP = 0x0;
    IOCEN = 0x0;
    IOCEF = 0x0;
}

void PIN_MANAGER_IOC(void)
{
}
