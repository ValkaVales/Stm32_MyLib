#include "mpu6050.h"
#include "mpu6050_consts.h"


#ifdef USE_MPU6050

// ==================================================================================================
// ======== UNDOCUMENTED/DMP REGISTERS/METHODS ========

// ================================================================================================== XG_OFFS_TC register

u8 Mpu6050::getOTPBankValid()
{
  return i2c.readBitFromByte( device_address, MPU6050_RA_XG_OFFS_TC, MPU6050_TC_OTP_BNK_VLD_BIT );
}

void Mpu6050::setOTPBankValid( bool enabled )
{
  i2c.writeBitToByte( device_address, MPU6050_RA_XG_OFFS_TC, MPU6050_TC_OTP_BNK_VLD_BIT, enabled );
}


i8 Mpu6050::getXGyroOffsetTC()
{
  return i2c.readBitsFromByte( device_address, MPU6050_RA_XG_OFFS_TC, MPU6050_TC_OFFSET_BIT, MPU6050_TC_OFFSET_LENGTH );
}

void Mpu6050::setXGyroOffsetTC( i8 offset )
{
  i2c.writeBitsToByte( device_address, MPU6050_RA_XG_OFFS_TC, MPU6050_TC_OFFSET_BIT, MPU6050_TC_OFFSET_LENGTH, offset );
}

// ================================================================================================== YG_OFFS_TC register

i8 Mpu6050::getYGyroOffsetTC()
{
  return i2c.readBitsFromByte( device_address, MPU6050_RA_YG_OFFS_TC, MPU6050_TC_OFFSET_BIT, MPU6050_TC_OFFSET_LENGTH );
}

void Mpu6050::setYGyroOffsetTC( i8 offset )
{
  i2c.writeBitsToByte( device_address, MPU6050_RA_YG_OFFS_TC, MPU6050_TC_OFFSET_BIT, MPU6050_TC_OFFSET_LENGTH, offset );
}

// ================================================================================================== ZG_OFFS_TC register

i8 Mpu6050::getZGyroOffsetTC()
{
  return i2c.readBitsFromByte( device_address, MPU6050_RA_ZG_OFFS_TC, MPU6050_TC_OFFSET_BIT, MPU6050_TC_OFFSET_LENGTH );
}

void Mpu6050::setZGyroOffsetTC( i8 offset )
{
  i2c.writeBitsToByte( device_address, MPU6050_RA_ZG_OFFS_TC, MPU6050_TC_OFFSET_BIT, MPU6050_TC_OFFSET_LENGTH, offset );
}

// ================================================================================================== X_FINE_GAIN register

i8 Mpu6050::getXFineGain()
{
  return i2c.readByteSimple( device_address, MPU6050_RA_X_FINE_GAIN );
}

void Mpu6050::setXFineGain( i8 gain )
{
  i2c.writeByte( device_address, MPU6050_RA_X_FINE_GAIN, gain );
}

// ================================================================================================== Y_FINE_GAIN register

i8 Mpu6050::getYFineGain()
{
  return i2c.readByteSimple(device_address, MPU6050_RA_Y_FINE_GAIN );
}

void Mpu6050::setYFineGain( i8 gain )
{
  i2c.writeByte( device_address, MPU6050_RA_Y_FINE_GAIN, gain );
}

// ================================================================================================== Z_FINE_GAIN register

i8 Mpu6050::getZFineGain()
{
  return i2c.readByteSimple(device_address, MPU6050_RA_Z_FINE_GAIN );
}

void Mpu6050::setZFineGain( i8 gain )
{
  i2c.writeByte( device_address, MPU6050_RA_Z_FINE_GAIN, gain );
}

// ================================================================================================== *A_OFFS_* registers

void Mpu6050::getAccelOffsets( i16 &x_accel_offset, i16 &y_accel_offset, i16 &z_accel_offset )
{
  i2c.readBytes( device_address, MPU6050_RA_XA_OFFS_H, buffer, 9 );

  x_accel_offset = (((i16)buffer[0]) << 8) | buffer[1];
  y_accel_offset = (((i16)buffer[3]) << 8) | buffer[4];
  z_accel_offset = (((i16)buffer[6]) << 8) | buffer[7];
}

void Mpu6050::setXAccelOffset( i16 offset )
{
  i2c.writeWord( device_address, MPU6050_RA_XA_OFFS_H, offset );
}

void Mpu6050::setYAccelOffset( i16 offset )
{
  i2c.writeWord( device_address, MPU6050_RA_YA_OFFS_H, offset );
}

void Mpu6050::setZAccelOffset( i16 offset )
{
  i2c.writeWord( device_address, MPU6050_RA_ZA_OFFS_H, offset );
}

// ================================================================================================== *G_OFFS_USR* registers

void Mpu6050::getGyroOffsets( i16 &x_gyro_offset, i16 &y_gyro_offset, i16 &z_gyro_offset )
{
  i2c.readBytes( device_address, MPU6050_RA_XG_OFFS_USRH, buffer, 2 );

  x_gyro_offset = (((i16)buffer[0]) << 8) | buffer[1];
  y_gyro_offset = (((i16)buffer[2]) << 8) | buffer[3];
  z_gyro_offset = (((i16)buffer[4]) << 8) | buffer[5];
}

void Mpu6050::setXGyroOffset( i16 offset )
{
  i2c.writeWord( device_address, MPU6050_RA_XG_OFFS_USRH, offset );
}

void Mpu6050::setYGyroOffset( i16 offset )
{
  i2c.writeWord( device_address, MPU6050_RA_YG_OFFS_USRH, offset );
}

void Mpu6050::setZGyroOffset( i16 offset )
{
  i2c.writeWord( device_address, MPU6050_RA_ZG_OFFS_USRH, offset );
}


/*
// ================================================================================================== INT_ENABLE register (DMP functions)

bool Mpu6050::getIntPLLReadyEnabled()
{
  return i2c.readBitFromByte( device_address, MPU6050_RA_INT_ENABLE, MPU6050_INTERRUPT_PLL_RDY_INT_BIT );
}

void Mpu6050::setIntPLLReadyEnabled( bool enabled )
{
  i2c.writeBitToByte( device_address, MPU6050_RA_INT_ENABLE, MPU6050_INTERRUPT_PLL_RDY_INT_BIT, enabled );
}

bool Mpu6050::getIntDMPEnabled()
{
  return i2c.readBitFromByte( device_address, MPU6050_RA_INT_ENABLE, MPU6050_INTERRUPT_DMP_INT_BIT );
}

void Mpu6050::setIntDMPEnabled( bool enabled )
{
  i2c.writeBitToByte( device_address, MPU6050_RA_INT_ENABLE, MPU6050_INTERRUPT_DMP_INT_BIT, enabled );
}

// DMP_INT_STATUS

bool Mpu6050::getDMPInt5Status()
{
  return i2c.readBitFromByte( device_address, MPU6050_RA_DMP_INT_STATUS, MPU6050_DMPINT_5_BIT );
}

bool Mpu6050::getDMPInt4Status()
{
  return i2c.readBitFromByte( device_address, MPU6050_RA_DMP_INT_STATUS, MPU6050_DMPINT_4_BIT );
}

bool Mpu6050::getDMPInt3Status()
{
  return i2c.readBitFromByte( device_address, MPU6050_RA_DMP_INT_STATUS, MPU6050_DMPINT_3_BIT );
}

bool Mpu6050::getDMPInt2Status()
{
  return i2c.readBitFromByte( device_address, MPU6050_RA_DMP_INT_STATUS, MPU6050_DMPINT_2_BIT );
}

bool Mpu6050::getDMPInt1Status()
{
  return i2c.readBitFromByte( device_address, MPU6050_RA_DMP_INT_STATUS, MPU6050_DMPINT_1_BIT );
}

bool Mpu6050::getDMPInt0Status()
{
  return i2c.readBitFromByte( device_address, MPU6050_RA_DMP_INT_STATUS, MPU6050_DMPINT_0_BIT );
}

// ================================================================================================== INT_STATUS register (DMP functions)

bool Mpu6050::getIntPLLReadyStatus()
{
  return i2c.readBitFromByte( device_address, MPU6050_RA_INT_STATUS, MPU6050_INTERRUPT_PLL_RDY_INT_BIT );
}

bool Mpu6050::getIntDMPStatus()
{
  return i2c.readBitFromByte( device_address, MPU6050_RA_INT_STATUS, MPU6050_INTERRUPT_DMP_INT_BIT );
}
*/

// ================================================================================================== USER_CTRL register (DMP functions)

bool Mpu6050::getDMPEnabled()
{
  return i2c.readBitFromByte( device_address, MPU6050_RA_USER_CTRL, MPU6050_USERCTRL_DMP_EN_BIT );
}

void Mpu6050::setDMPEnabled( bool enabled )
{
  i2c.writeBitToByte( device_address, MPU6050_RA_USER_CTRL, MPU6050_USERCTRL_DMP_EN_BIT, enabled );
}

void Mpu6050::resetDMP()
{
  i2c.writeBitToByte( device_address, MPU6050_RA_USER_CTRL, MPU6050_USERCTRL_DMP_RESET_BIT, true );
}

/*

// ================================================================================================== DMP_CFG_1 register

u8 Mpu6050::getDMPConfig1()
{
  i2c.readByte(device_address, MPU6050_RA_DMP_CFG_1, buffer, 0 );
  return buffer[0];
}

void Mpu6050::setDMPConfig1( u8 config )
{
  i2c.writeByte( device_address, MPU6050_RA_DMP_CFG_1, config );
}

// ================================================================================================== DMP_CFG_2 register

u8 Mpu6050::getDMPConfig2()
{
  i2c.readByte(device_address, MPU6050_RA_DMP_CFG_2, buffer, 0 );
  return buffer[0];
}

void Mpu6050::setDMPConfig2( u8 config )
{
  i2c.writeByte( device_address, MPU6050_RA_DMP_CFG_2, config );
}
*/

#endif // USE_MPU6050
