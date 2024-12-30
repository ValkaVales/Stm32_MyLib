#include <Common/types.h>
#include <Common/common.h>
#include "Dbg/dbg.h"
#include "my_i2c.h"

#include "Sensor/MotionTracking/Combined/Mpu6050/mpu6050_consts.h"
#include "Sensor/MotionTracking/Accelerometer/Adxl345/adxl345_consts.h"
#include "Sensor/MotionTracking/Compass/Hmc5883/hmc5883_consts.h"
#include "Sensor/Distance/VL53L1/vl53l1_consts.h"
#include "Sensor/Pressure/Bmp180/bmp180_consts.h"
#include "Sensor/CurrentAndVoltage/Ina226/ina226_consts.h"
#include "Display/LcdAndTouch/lcd_common_commands.h"


#ifdef USE_I2C

void MyI2c::scanAllAdresses( vector<u8> & addresses )
{
  const u8 MIN_ADDR = 1;
  const u8 MAX_ADDR = 127;

  logg( "\r\n---------------------------------------------- MyI2c::scanAllAdresses()   device_address %u", device_address );

  u8 was_device_address = device_address;

  for ( u8 i = MIN_ADDR; i < MAX_ADDR; i++ )
  {
    device_address = i << 1;
    u8 byte = 0;

    bool res = readByte( 0x00, byte );
    if ( res )
    {
      char const * s = "Unknown";
      switch ( i )
      {
      case MPU6050_ADDRESS_AD0_LOW    : s = "Mpu6050"         ; break;
      case MPU6050_ADDRESS_AD0_HIGH   : s = "Mpu6050_high"    ; break;
      case VL53L1_I2C_DEVICE_ADDRESS  : s = "Vl53L1"          ; break;
      case HMC5883_MAG_I2C_ADDRESS    : s = "Hmc5883"         ; break;
      case ADXL345_I2C_ADDRESS        : s = "ADXL345"         ; break;
      case ADXL345_I2C_ADDRESS_2      : s = "ADXL345_2"       ; break;
      case SSD1306_I2C_ADDRESS        : s = "Ssd1306 LCD"     ; break;
      case BMP180_I2C_DEVICE_ADDRESS  : s = "Bmp180 or Bmp280"; break;
      case INA226_ADDRESS             : s = "Ina226"          ; break;
      }

      addresses.push_back( i );
      logg( "   i %u (0x%x)   addr %u (0x%x)   byte %u   res %s   Device: %s", i, i, device_address, device_address, byte, B2STR(res), s );
    }
  }

  device_address = was_device_address;
  logg( "----------------------------------------------\r\n" );
}

#endif // USE_I2C
