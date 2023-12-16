#pragma once


/*
#define INA226_ADDRESS  0x40

#define INA226_CALIB_VAL      1024
#define INA226_CURRENTLSB     0.5f // mA/bit
#define INA226_CURRENTLSB_INV (1.0f / INA226_CURRENTLSB) // bit/mA
#define INA226_POWERLSB_INV   (1.0f / (INA226_CURRENTLSB * 25.0f)) // bit/mW
#define INA226_I2CTIMEOUT     10

#define INA226_CONFIG     0x00 // Configuration Register (R/W)
#define INA226_SHUNTV     0x01 // Shunt Voltage (R)
#define INA226_BUSV       0x02 // Bus Voltage (R)
#define INA226_POWER      0x03 // Power (R)
#define INA226_CURRENT    0x04 // Current (R)
#define INA226_CALIB      0x05 // Calibration (R/W)
#define INA226_MASK       0x06 // Mask/Enable (R/W)
#define INA226_ALERTL     0x07 // Alert Limit (R/W)
#define INA226_MANUF_ID   0xFE // Manufacturer ID (R)
#define INA226_DIE_ID     0xFF // Die ID (R)

#define INA226_MODE_POWER_DOWN          (0<<0) // Power-Down
#define INA226_MODE_TRIG_SHUNT_VOLTAGE  (1<<0) // Shunt Voltage, Triggered
#define INA226_MODE_TRIG_BUS_VOLTAGE    (2<<0) // Bus Voltage, Triggered
#define INA226_MODE_TRIG_SHUNT_AND_BUS  (3<<0) // Shunt and Bus, Triggered
#define INA226_MODE_POWER_DOWN2         (4<<0) // Power-Down
#define INA226_MODE_CONT_SHUNT_VOLTAGE  (5<<0) // Shunt Voltage, Continuous
#define INA226_MODE_CONT_BUS_VOLTAGE    (6<<0) // Bus Voltage, Continuous
#define INA226_MODE_CONT_SHUNT_AND_BUS  (7<<0) // Shunt and Bus, Continuous

// Shunt Voltage Conversion Time
#define INA226_VSH_140uS      (0<<3)
#define INA226_VSH_204uS      (1<<3)
#define INA226_VSH_332uS      (2<<3)
#define INA226_VSH_588uS      (3<<3)
#define INA226_VSH_1100uS     (4<<3)
#define INA226_VSH_2116uS     (5<<3)
#define INA226_VSH_4156uS     (6<<3)
#define INA226_VSH_8244uS     (7<<3)

// Bus Voltage Conversion Time (VBUS CT Bit Settings[6-8])
#define INA226_VBUS_140uS       (0<<6)
#define INA226_VBUS_204uS       (1<<6)
#define INA226_VBUS_332uS       (2<<6)
#define INA226_VBUS_588uS       (3<<6)
#define INA226_VBUS_1100uS      (4<<6)
#define INA226_VBUS_2116uS      (5<<6)
#define INA226_VBUS_4156uS      (6<<6)
#define INA226_VBUS_8244uS      (7<<6)

// Averaging Mode (AVG Bit Settings[9-11])
#define INA226_AVG_1          (0<<9)
#define INA226_AVG_4          (1<<9)
#define INA226_AVG_16         (2<<9)
#define INA226_AVG_64         (3<<9)
#define INA226_AVG_128        (4<<9)
#define INA226_AVG_256        (5<<9)
#define INA226_AVG_512        (6<<9)
#define INA226_AVG_1024       (7<<9)

// Reset Bit (RST bit [15])
#define INA226_RESET_ACTIVE     (1<<15)
#define INA226_RESET_INACTIVE   (0<<15)

// Mask/Enable Register
#define INA226_MER_SOL        (1<<15) // Shunt Voltage Over-Voltage
#define INA226_MER_SUL        (1<<14) // Shunt Voltage Under-Voltage
#define INA226_MER_BOL        (1<<13) // Bus Voltage Over-Voltage
#define INA226_MER_BUL        (1<<12) // Bus Voltage Under-Voltage
#define INA226_MER_POL        (1<<11) // Power Over-Limit
#define INA226_MER_CNVR       (1<<10) // Conversion Ready
#define INA226_MER_AFF        (1<<4)  // Alert Function Flag
#define INA226_MER_CVRF       (1<<3)  // Conversion Ready Flag
#define INA226_MER_OVF        (1<<2)  // Math Overflow Flag
#define INA226_MER_APOL       (1<<1)  // Alert Polarity Bit
#define INA226_MER_LEN        (1<<0)  // Alert Latch Enable

#define INA226_MANUF_ID_DEFAULT 0x5449
#define INA226_DIE_ID_DEFAULT   0x2260
*/

// Registers
#define INA226_ADDRESS          0x40
#define INA226_CONF_REG         0x00 // Configuration Register
#define INA226_SHUNT_REG        0x01 // Shunt Voltage Register
#define INA226_BUS_REG          0x02 // Bus Voltage Register
#define INA226_PWR_REG          0x03 // Power Register
#define INA226_CURRENT_REG      0x04 // Current flowing through Shunt
#define INA226_CAL_REG          0x05 // Calibration Register
#define INA226_MASK_EN_REG      0x06 // Mask/Enable Register
#define INA226_ALERT_LIMIT_REG  0x07 // Alert Limit Register
#define INA226_MAN_ID_REG       0xFE // Contains Unique Manbufacturer Identification Number
#define INA226_ID_REG           0xFF // Contains unique ID

// parameters, bit flags
#define INA226_RST        0x8000 //Reset
#define INA226_AFF        0x0010 //Alert function flag
#define INA226_CVRF       0x0008 //Conversion ready flag
#define INA226_OVF        0x0004 //Overflow flags
#define INA226_ALERT_POL  0x0002 //Alert pin polarity - if set then active-high

//Latch enable - if set then alert flag remains until mask/enable register is read
//if not set then flag is cleared after next conversion within limits
#define INA226_LATCH_EN   0x0001

