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


#define ADC_EN ((uint8_t)(1<<7))    // ADC_EN = 1
#define ADC_RATE ((uint8_t)(1<<6))  // ADC_RATE = 0 (Continuous Conversion)
#define ADC_SAMPLE ((uint8_t)(0<<4)) // ADC_SAMPLE = 00 (15-bit resolution)
#define ADC_AVG ((uint8_t)(0<<3))    // ADC_AVG = 0 (Single value)

typedef enum { BQ25756E_OK = 0,  BQ25756E_ERROR = 1}BQ25756E_Status;

// Status 1 
typedef struct {
    bool adc_done;
    bool iac_dpm;
    bool vac_dpm;
    bool watchdog_expired;
    uint8_t charge_phase;
} ChargerStatus1_t;

// Status 2 
typedef struct {
    bool power_good;
    uint8_t ts_status;
    uint8_t max_power_status;
} ChargerStatus2_t;

// Status 3 
typedef struct {
    uint8_t fsw_sync_status;
    bool cv_timer_status;
    bool reverse_status;
} ChargerStatus3_t;

// Fault status 
typedef struct {
    bool vac_undervoltage;
    bool vac_overvoltage;
    bool ibat_overcurrent;
    bool vbat_overvoltage;
    bool thermal_shutdown;
    bool charge_timer_expired;
    bool drv_sup_fault;
} FaultStatus_t;

//BQ25756E Structures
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
    
}BQ25756E_t;
BQ25756E_t bq25756e;
extern BQ25756E_t bq25756e;



/**************************************************************************/
/*!
 * \brief Initialize the BQ25756E driver
 *
 * This function performs all necessary initialization for the BQ25756E,
 * including clearing internal data structures and initializing the ADC
 * and its channel control settings.
 *
 * - Intialises the input and battery voltages and current to default zero
 * - Initializes the ADC peripheral for measurement and sets the conversion mode,
 *  resolution, and averaging parameters.
 * - Configures which ADC channels are enabled for input measurement. 
 * - Channels such as IAC, IBAT, VAC, VBAT, and V_FB can be enabled 
 *  or disabled by setting the corresponding bits.
 *  0-Enable
 *  1-Disable
 *
 * \param[in]  None
 * \param[out] None
 *
 * \return None
 */
/**************************************************************************/

void BQ25756E_init();
bool AdcIntialise();
bool AdcChannelControlInitialise();
/**************************************************************************/
/*!
 * \brief Write data to a register
 *
 * This function writes one or more bytes to a specified register
 * of BQ25756E.
 *
 * \param[in]  reg_addr   Pointer to the register address and data buffer
 * \param[in]  length     Number of bytes to write
 *
 * \return true  - if write is successful  
 * \return false - if write fails
 *
 */
/**************************************************************************/


bool BQ25756E_WriteRegister(uint8_t *reg_addr, uint8_t length);

/**************************************************************************/
/*!
 * \brief Read data from a register
 *
 * This function reads a single byte from a specified register 
 * address of BQ25756E.
 *
 * \param[in]  reg_addr    Register address to read from
 * \param[out] read_data   Pointer to store the received data
 *
 * \return true  - if read is successful  
 * \return false - if read fails
 *
 */
/**************************************************************************/


bool BQ25756E_ReadRegister( uint8_t reg_addr,uint8_t *read_data);


/**************************************************************************/
/*!
 * \brief Read and update input voltage from BQ25756E
 *
 * This function reads the input voltage register (VAC_REG) from the 
 * BQ25756E charger IC. It then converts the raw 
 * 16-bit value to millivolts based on the conversion factor 
 * (2 mV per LSB), and stores the result in the global 
 * bq25756e.input_voltage variable.
 *
 * \param[in]  None
 * \param[out] None
 *
 * \return true  - if the voltage read and conversion were successful  
 * \return false - if the read operation failed
 *
 */
/**************************************************************************/


bool BQ25756E_GetInputVoltage();

/**************************************************************************/
/*!
 * \brief Read and update input current from BQ25756E
 *
 * This function reads the input Current register (IAC_REG) from the 
 * BQ25756E charger IC. It then converts the raw 
 * 16-bit value to milliamps based on the conversion factor 
 * (0.8 mA per LSB), and stores the result in the global 
 * bq25756e.input_current variable.
 *
 * \param[in]  None
 * \param[out] None
 *
 * \return true  - if the current read and conversion were successful  
 * \return false - if the read operation failed
 *
 */
/**************************************************************************/

bool BQ25756E_GetInputCurrent();

/**************************************************************************/
/*!
 * \brief Read and update battery voltage from BQ25756E
 *
 * This function reads the input voltage register (VBAT_REG) from the 
 * BQ25756E charger IC. It then converts the raw 
 * 16-bit value to millivolts based on the conversion factor 
 * (2 mV per LSB), and stores the result in the global 
 * bq25756e.battery_voltage variable.
 *
 * \param[in]  None
 * \param[out] None
 *
 * \return true  - if the voltage read and conversion were successful  
 * \return false - if the read operation failed
 *
 */
/**************************************************************************/

bool BQ25756E_GetBatteryVoltage();

/**************************************************************************/
/*!
 * \brief Read and update battery current from BQ25756E
 *
 * This function reads the input Current register (IBAT_REG) from the 
 * BQ25756E charger IC. It then converts the raw 
 * 16-bit value to milliamps based on the conversion factor 
 * (2mA per LSB), and stores the result in the global 
 * bq25756e.input_current variable.
 *
 * \param[in]  None
 * \param[out] None
 *
 * \return true  - if the current read and conversion were successful  
 * \return false - if the read operation failed
 *
 */
/**************************************************************************/

bool BQ25756E_GetBatteryCurrent();

/**************************************************************************/
/*!
 * \brief Read V_FB (Feedback Voltage) Register
 *
 * This function reads the V_FB register from BQ25756E
 *
 * \param[in]  None  
 * \param[out] None  
 *
 * \return true  - if the read operation was successful
 * \return false - if the read operation failed
 */
/**************************************************************************/

bool BQ25756E_ReadVFB();


/**************************************************************************/
/*!
 * \brief Write to V_FB (Feedback Voltage) Register
 *
 * This function writes the given value to the V_FB register via I2C.
 *
 * \param[in] v_fb  The value to write to the V_FB register
 *  It takes values ranges from 0 to 31
 *
 * \return true  - if the write operation was successful and voltage is set
 * \return false - if the write operation failed
 */
/**************************************************************************/

bool BQ25756E_SetVFB(uint8_t v_fb);

/**************************************************************************/
/*!
 * \brief Read Charger Status Register 1 from BQ25756E
 *
 * This function reads the STATUS_REG1 register from the BQ25756E charger IC 
 * The extracted bits are stored in the global `bq25756e.charge_status1` 
 * structure for later use.
 *
 * \param[in]  None  
 * \param[out] None  
 *
 * \return BQ25756E_OK     - If the register was read and parsed successfully  
 * \return BQ25756E_ERROR  - If the I2C read operation failed
 *
 */
/**************************************************************************/


BQ25756E_Status BQ25756E_ReadChargerStatus1();

/**************************************************************************/
/*!
 * \brief Read Charger Status Register 2 from BQ25756E
 *
 * This function reads the STATUS_REG2 register from the BQ25756E charger IC 
 * The extracted bits are stored in the global `bq25756e.charge_status2` 
 * structure for later use.
 *
 * \param[in]  None  
 * \param[out] None  
 *
 * \return BQ25756E_OK     - If the register was read and parsed successfully  
 * \return BQ25756E_ERROR  - If the I2C read operation failed
 *
 */
/**************************************************************************/

BQ25756E_Status BQ25756E_ReadChargerStatus2();

/**************************************************************************/
/*!
 * \brief Read Charger Status Register 3 from BQ25756E
 *
 * This function reads the STATUS_REG3 register from the BQ25756E charger IC 
 * The extracted bits are stored in the global `bq25756e.charge_status3` 
 * structure for later use.
 *
 * \param[in]  None  
 * \param[out] None  
 *
 * \return BQ25756E_OK     - If the register was read and parsed successfully  
 * \return BQ25756E_ERROR  - If the I2C read operation failed
 *
 */
/**************************************************************************/

BQ25756E_Status BQ25756E_ReadChargerStatus3();

/**************************************************************************/
/*!
 * \brief Read Fault Status Register from BQ25756E
 *
 * This function reads the FAULT_REG Register from the BQ25756E charger IC 
 * The extracted bits are stored in the global `bq25756e.fault_status` 
 * structure for later use.
 *
 * \param[in]  None  
 * \param[out] None  
 *
 * \return BQ25756E_OK     - If the register was read and parsed successfully  
 * \return BQ25756E_ERROR  - If the I2C read operation failed
 *
 */
/**************************************************************************/

BQ25756E_Status BQ25756E_ReadFaultStatus();
bool BQ25756_ReadICHG();
bool BQ25756E_ChargerEnable(bool en_chrg);
bool BQ25756_SetICHG(uint16_t current_mA);


#endif 