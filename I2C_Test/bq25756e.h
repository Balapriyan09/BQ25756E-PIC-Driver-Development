#ifndef BQ25756E_H
#define BQ25756E_H

#include <stdint.h>
#include <stdbool.h>
#include "mcc_generated_files/system/system.h"

const uint8_t BQ25756E_ADDR = 0x6A ;
const uint8_t STATUS_REG1 =  0x21;
const uint8_t STATUS_REG2 =  0x22;
const uint8_t STATUS_REG3 =  0x23;
const uint8_t FAULT_REG   =  0x24;
const uint8_t ADC_REG = 0x2B;
const uint8_t ADC_CHANNEL_REG = 0x2C;
const uint8_t VAC_REG = 0x31;
const uint8_t IAC_REG = 0x2D;
const uint8_t VBAT_REG = 0x33;
const uint8_t IBAT_REG = 0x2F;
const uint8_t CHARGE_VOLTAGE_LIMIT =0x00;
const uint8_t CHARGE_CURRENT_LIMIT=0x02;
const uint8_t CHARGE_CONTROL_REG=0x17;

#define ADC_EN ((uint8_t)(1<<7))
#define ADC_RATE ((uint8_t)(1<<6))
#define ADC_SAMPLE ((uint8_t)(0<<4))
#define ADC_AVG ((uint8_t)(0<<3))

typedef enum { BQ25756E_OK = 0,  BQ25756E_ERROR = 1}BQ25756E_Status;

typedef struct {
    bool adc_done;
    bool iac_dpm;
    bool vac_dpm;
    bool watchdog_expired;
    uint8_t charge_phase;
} ChargerStatus1_t;

typedef struct {
    bool power_good;
    uint8_t ts_status;
    uint8_t max_power_status;
} ChargerStatus2_t;

typedef struct {
    uint8_t fsw_sync_status;
    bool cv_timer_status;
    bool reverse_status;
} ChargerStatus3_t;

typedef struct {
    bool vac_undervoltage;
    bool vac_overvoltage;
    bool ibat_overcurrent;
    bool vbat_overvoltage;
    bool thermal_shutdown;
    bool charge_timer_expired;
    bool drv_sup_fault;
} FaultStatus_t;

typedef struct
{
    uint16_t battery_voltage;
    uint16_t battery_current;
    uint16_t input_voltage;
    uint16_t input_current;
    uint16_t vfb;
    uint16_t ichrg;
    bool charger_enable;
    ChargerStatus1_t charge_status1;
    ChargerStatus2_t charge_status2;
    ChargerStatus3_t charge_status3;
    FaultStatus_t fault_status;        
} BQ25756E_t;

BQ25756E_t bq25756e;
extern BQ25756E_t bq25756e;

void BQ25756E_init(void);
bool AdcIntialise(void);
bool AdcChannelControlInitialise(void);
bool BQ25756E_WriteRegister(uint8_t *reg_addr, uint8_t length);
bool BQ25756E_ReadRegister(uint8_t reg_addr,uint8_t *read_data);
bool BQ25756E_GetInputVoltage(void);
bool BQ25756E_GetInputCurrent(void);
bool BQ25756E_GetBatteryVoltage(void);
bool BQ25756E_GetBatteryCurrent(void);
bool BQ25756E_ReadVFB(void);
bool BQ25756E_SetVFB(uint8_t v_fb);
BQ25756E_Status BQ25756E_ReadChargerStatus1(void);
BQ25756E_Status BQ25756E_ReadChargerStatus2(void);
BQ25756E_Status BQ25756E_ReadChargerStatus3(void);
BQ25756E_Status BQ25756E_ReadFaultStatus(void);
bool BQ25756_ReadICHG(void);
bool BQ25756E_ChargerEnable(bool en_chrg);
bool BQ25756_SetICHG(uint16_t current_mA);

#endif