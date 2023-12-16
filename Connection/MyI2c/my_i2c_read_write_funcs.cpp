#include <Common/types.h>
#include <Common/common.h>
#include "Dbg/dbg.h"
#include "my_i2c.h"
#include "Timer/cur_time.h"


#define I2C_TIMEOUT_FLAG          35U         /*!< Timeout 35 ms             */
#define I2C_TIMEOUT_BUSY_FLAG     25U         /*!< Timeout 25 ms             */
#define I2C_TIMEOUT_STOP_FLAG     5U          /*!< Timeout 5 ms              */
#define I2C_NO_OPTION_FRAME       0xFFFF0000U /*!< XferOptions default value */


#define I2C_STATE_NONE            ((uint32_t)(HAL_I2C_MODE_NONE))


#define MY_LOCK \
  do {                                    \
    if ( i2c_hal->Lock == HAL_LOCKED )    \
    {                                     \
       return ERR_BUSY;                   \
    }                                     \
    else                                  \
    {                                     \
      i2c_hal->Lock = HAL_LOCKED;         \
    }                                     \
  } while ( false )

#define MY_UNLOCK \
  do {                                    \
    i2c_hal->Lock = HAL_UNLOCKED;         \
  }while (0U)

#define MY_CLEAR_FLAG(FLAG) (MY_I2C->SR1 = ~((FLAG) & I2C_FLAG_MASK))

#define MY_GET_FLAG(FLAG) ((((uint8_t)((FLAG) >> 16U)) == 0x01U) ? \
                                                  ((((MY_I2C->SR1) & ((FLAG) & I2C_FLAG_MASK)) == ((FLAG) & I2C_FLAG_MASK)) ? SET : RESET) : \
                                                  ((((MY_I2C->SR2) & ((FLAG) & I2C_FLAG_MASK)) == ((FLAG) & I2C_FLAG_MASK)) ? SET : RESET))

//#ifdef USE_I2C

#define MY_I2C i2c_hal->Instance


MyI2c::ErrType MyI2c::myMemRead( u8 device_address, u8 mem_address, u8 * data, u16 len, u32 timeout )
{
  // Init time_start for timeout management
  u32 time_start = HAL_GetTick(); // curMillisecond();

  if ( i2c_hal->State != HAL_I2C_STATE_READY )
    return ERR_BUSY;

  // Wait until BUSY flag is reset
  if ( waitOnFlagUntilTimeout( I2C_FLAG_BUSY, SET, I2C_TIMEOUT_BUSY_FLAG, time_start ) )
    return ERR_BUSY;

  // Lock Process
  MY_LOCK;

  // Disable Pos
  CLEAR_BIT( MY_I2C->CR1, I2C_CR1_POS );

  i2c_hal->State     = HAL_I2C_STATE_BUSY_RX;
  i2c_hal->Mode      = HAL_I2C_MODE_MEM;
  i2c_hal->ErrorCode = HAL_I2C_ERROR_NONE;

  // Prepare transfer parameters
  i2c_hal->pBuffPtr    = data;
  i2c_hal->XferCount   = len;
  i2c_hal->XferSize    = i2c_hal->XferCount;
  i2c_hal->XferOptions = I2C_NO_OPTION_FRAME;

  // Send Slave Address and Memory Address
  if ( requestMemoryRead( device_address, mem_address, timeout, time_start ) )
    return ERR_ERROR;

  if ( i2c_hal->XferSize == 0U )
  {
    // Clear ADDR flag
    __HAL_I2C_CLEAR_ADDRFLAG( i2c_hal );

    // Generate Stop
    SET_BIT( MY_I2C->CR1, I2C_CR1_STOP );
  } else
  if ( i2c_hal->XferSize == 1U )
  {
    // Disable Acknowledge
    CLEAR_BIT( MY_I2C->CR1, I2C_CR1_ACK );

    // Disable all active IRQs around ADDR clearing and STOP programming
    // because the EV6_3 software sequence must complete before the current byte end of transfer
    __disable_irq();

    // Clear ADDR flag
    __HAL_I2C_CLEAR_ADDRFLAG( i2c_hal );

    // Generate Stop
    SET_BIT( MY_I2C->CR1, I2C_CR1_STOP );

    // Re-enable IRQs
    __enable_irq();
  } else
  if ( i2c_hal->XferSize == 2U )
  {
    // Enable Pos
    SET_BIT( MY_I2C->CR1, I2C_CR1_POS );

    // Disable all active IRQs around ADDR clearing and STOP programming
    // because the EV6_3 software sequence must complete before the current byte end of transfer
    __disable_irq();

    // Clear ADDR flag
    __HAL_I2C_CLEAR_ADDRFLAG( i2c_hal );

    // Disable Acknowledge
    CLEAR_BIT( MY_I2C->CR1, I2C_CR1_ACK );

    // Re-enable IRQs
    __enable_irq();
  } else
  {
    // Enable Acknowledge
    SET_BIT( MY_I2C->CR1, I2C_CR1_ACK );

    // Clear ADDR flag
    __HAL_I2C_CLEAR_ADDRFLAG( i2c_hal );
  }

  while ( i2c_hal->XferSize > 0U )
  {
    if ( i2c_hal->XferSize <= 3U )
    {
      // One byte
      if ( i2c_hal->XferSize == 1U )
      {
        // Wait until RXNE flag is set
        if ( waitOnRXNE_FlagUntilTimeout( timeout, time_start ) )
          return ERR_ERROR;

        // Read data from DR
        *i2c_hal->pBuffPtr = (u8)MY_I2C->DR;

        // Increment Buffer pointer
        i2c_hal->pBuffPtr++;

        // Update counter
        i2c_hal->XferSize--;
        i2c_hal->XferCount--;
      } else
      // Two bytes
      if ( i2c_hal->XferSize == 2U )
      {
        // Wait until BTF flag is set
        if ( waitOnFlagUntilTimeout( I2C_FLAG_BTF, RESET, timeout, time_start ) )
          return ERR_ERROR;

        // Disable all active IRQs around ADDR clearing and STOP programming
        // because the EV6_3 software sequence must complete before the current byte end of transfer
        __disable_irq();

        // Generate Stop
        SET_BIT( MY_I2C->CR1, I2C_CR1_STOP );

        // Read data from DR
        *i2c_hal->pBuffPtr = (u8)MY_I2C->DR;

        // Increment Buffer pointer
        i2c_hal->pBuffPtr++;

        // Update counter
        i2c_hal->XferSize--;
        i2c_hal->XferCount--;

        // Re-enable IRQs
        __enable_irq();

        // Read data from DR
        *i2c_hal->pBuffPtr = (u8)MY_I2C->DR;

        // Increment Buffer pointer
        i2c_hal->pBuffPtr++;

        // Update counter
        i2c_hal->XferSize--;
        i2c_hal->XferCount--;
      } else
      // 3 Last bytes
      {
        // Wait until BTF flag is set
        if ( waitOnFlagUntilTimeout( I2C_FLAG_BTF, RESET, timeout, time_start ) )
          return ERR_ERROR;

        // Disable Acknowledge
        CLEAR_BIT( MY_I2C->CR1, I2C_CR1_ACK );

        // Disable all active IRQs around ADDR clearing and STOP programming
        // because the EV6_3 software sequence must complete before the current byte end of transfer
        __disable_irq();

        // Read data from DR
        *i2c_hal->pBuffPtr = (u8)MY_I2C->DR;

        // Increment Buffer pointer
        i2c_hal->pBuffPtr++;

        // Update counter
        i2c_hal->XferSize--;
        i2c_hal->XferCount--;

        // Wait until BTF flag is set
        if ( waitUntilBTF_flagIsSet() )
        {
          // Re-enable IRQs
          __enable_irq();

          // Unlock Process
          MY_UNLOCK;

          return ERR_ERROR;
        }

        // Generate Stop
        SET_BIT( MY_I2C->CR1, I2C_CR1_STOP );

        // Read data from DR
        *i2c_hal->pBuffPtr = (u8)MY_I2C->DR;

        // Increment Buffer pointer
        i2c_hal->pBuffPtr++;

        // Update counter
        i2c_hal->XferSize--;
        i2c_hal->XferCount--;

        // Re-enable IRQs
        __enable_irq();

        // Read data from DR
        *i2c_hal->pBuffPtr = (u8)MY_I2C->DR;

        // Increment Buffer pointer
        i2c_hal->pBuffPtr++;

        // Update counter
        i2c_hal->XferSize--;
        i2c_hal->XferCount--;
      }
    } else
    {
      // Wait until RXNE flag is set
      if ( waitOnRXNE_FlagUntilTimeout( timeout, time_start ) )
        return ERR_ERROR;

      // Read data from DR
      *i2c_hal->pBuffPtr = (u8)MY_I2C->DR;

      // Increment Buffer pointer
      i2c_hal->pBuffPtr++;

      // Update counter
      i2c_hal->XferSize--;
      i2c_hal->XferCount--;

      if ( MY_GET_FLAG( I2C_FLAG_BTF ) == SET )
      {
        // Read data from DR
        *i2c_hal->pBuffPtr = (u8)MY_I2C->DR;

        // Increment Buffer pointer
        i2c_hal->pBuffPtr++;

        // Update counter
        i2c_hal->XferSize--;
        i2c_hal->XferCount--;
      }
    }
  }

  i2c_hal->State = HAL_I2C_STATE_READY;
  i2c_hal->Mode = HAL_I2C_MODE_NONE;

  // Unlock Process
  MY_UNLOCK;

  return ERR_OK;
}


MyI2c::ErrType MyI2c::requestMemoryRead( u8 device_address, u8 mem_address, u32 timeout, u32 time_start )
{
  // Enable Acknowledge
  SET_BIT( MY_I2C->CR1, I2C_CR1_ACK );

  // Generate Start
  SET_BIT( MY_I2C->CR1, I2C_CR1_START );

  // Wait until SB flag is set
  if ( waitOnFlagUntilTimeout( I2C_FLAG_SB, RESET, timeout, time_start ) )
  {
    if ( READ_BIT( MY_I2C->CR1, I2C_CR1_START ) == I2C_CR1_START )
    {
      i2c_hal->ErrorCode = HAL_I2C_WRONG_START;
    }
    return ERR_TIMEOUT;
  }

  // Send slave address
  MY_I2C->DR = I2C_7BIT_ADD_WRITE( device_address );

  // Wait until ADDR flag is set
  if ( waitOnMasterAddressFlagUntilTimeout( I2C_FLAG_ADDR, timeout, time_start ) )
    return ERR_ERROR;

  // Clear ADDR flag
  __HAL_I2C_CLEAR_ADDRFLAG( i2c_hal );

  // Wait until TXE flag is set
  if ( waitOnTXE_flagUntilTimeout( timeout, time_start ) )
  {
    if ( i2c_hal->ErrorCode == HAL_I2C_ERROR_AF )
    {
      // Generate Stop
      SET_BIT( MY_I2C->CR1, I2C_CR1_STOP );
    }
    return ERR_ERROR;
  }

  // Send Memory Address
  MY_I2C->DR = I2C_MEM_ADD_LSB( mem_address );

  // Wait until TXE flag is set
  if ( waitOnTXE_flagUntilTimeout( timeout, time_start ) )
  {
    if ( i2c_hal->ErrorCode == HAL_I2C_ERROR_AF )
    {
      // Generate Stop
      SET_BIT( MY_I2C->CR1, I2C_CR1_STOP );
    }
    return ERR_ERROR;
  }

  // Generate Restart
  SET_BIT( MY_I2C->CR1, I2C_CR1_START );

  // Wait until SB flag is set
  if ( waitOnFlagUntilTimeout( I2C_FLAG_SB, RESET, timeout, time_start ) )
  {
    if ( READ_BIT( MY_I2C->CR1, I2C_CR1_START ) == I2C_CR1_START )
      i2c_hal->ErrorCode = HAL_I2C_WRONG_START;

    return ERR_TIMEOUT;
  }

  // Send slave address
  MY_I2C->DR = I2C_7BIT_ADD_READ( device_address );

  // Wait until ADDR flag is set
  if ( waitOnMasterAddressFlagUntilTimeout( I2C_FLAG_ADDR, timeout, time_start ) )
    return ERR_ERROR;

  return ERR_OK;
}


MyI2c::ErrType MyI2c::waitUntilBTF_flagIsSet()
{
  volatile u32 count = I2C_TIMEOUT_FLAG * (SystemCoreClock / 25U / 1000U);

  do
  {
    count--;
    if ( count == 0U )
    {
      i2c_hal->PreviousState       = I2C_STATE_NONE;
      i2c_hal->State               = HAL_I2C_STATE_READY;
      i2c_hal->Mode                = HAL_I2C_MODE_NONE;
      i2c_hal->ErrorCode           |= HAL_I2C_ERROR_TIMEOUT;

      return ERR_ERROR;
    }
  } while (MY_GET_FLAG( I2C_FLAG_BTF) == RESET);

  return ERR_OK;
}

MyI2c::ErrType MyI2c::waitOnFlagUntilTimeout( u32 Flag, FlagStatus Status, u32 timeout, u32 time_start)
{
  // Wait until flag is set
  while ( MY_GET_FLAG( Flag ) == Status )
  {
    // Check for the timeout
    if ( ((HAL_GetTick() - time_start) > timeout) || (timeout == 0U) )
    {
      if ( MY_GET_FLAG( Flag ) == Status )
      {
        i2c_hal->PreviousState     = I2C_STATE_NONE;
        i2c_hal->State             = HAL_I2C_STATE_READY;
        i2c_hal->Mode              = HAL_I2C_MODE_NONE;
        i2c_hal->ErrorCode         |= HAL_I2C_ERROR_TIMEOUT;

        // Unlock Process
        MY_UNLOCK;

        return ERR_ERROR;
      }
    }
  }
  return ERR_OK;
}

MyI2c::ErrType MyI2c::waitOnTXE_flagUntilTimeout( u32 timeout, u32 time_start )
{
  while ( MY_GET_FLAG( I2C_FLAG_TXE ) == RESET )
  {
    // Check if a NACK is detected
    if ( isAcknowledgeFailed() )
      return ERR_ERROR;

    // Check for the timeout
    if ( timeout != HAL_MAX_DELAY )
    {
      if ( ((HAL_GetTick() - time_start) > timeout) || (timeout == 0U))
      {
        if ( MY_GET_FLAG( I2C_FLAG_TXE ) == RESET )
        {
          i2c_hal->PreviousState       = I2C_STATE_NONE;
          i2c_hal->State               = HAL_I2C_STATE_READY;
          i2c_hal->Mode                = HAL_I2C_MODE_NONE;
          i2c_hal->ErrorCode           |= HAL_I2C_ERROR_TIMEOUT;

          // Unlock Process
          MY_UNLOCK;

          return ERR_ERROR;
        }
      }
    }
  }

  return ERR_OK;
}

MyI2c::ErrType MyI2c::isAcknowledgeFailed()
{
  if ( MY_GET_FLAG( I2C_FLAG_AF ) == SET )
  {
    // Clear NACKF Flag
    MY_CLEAR_FLAG( I2C_FLAG_AF );

    i2c_hal->PreviousState       = I2C_STATE_NONE;
    i2c_hal->State               = HAL_I2C_STATE_READY;
    i2c_hal->Mode                = HAL_I2C_MODE_NONE;
    i2c_hal->ErrorCode           |= HAL_I2C_ERROR_AF;

    // Unlock Process
    MY_UNLOCK;

    return ERR_ERROR;
  }
  return ERR_OK;
}

MyI2c::ErrType MyI2c::waitOnMasterAddressFlagUntilTimeout( u32 Flag, u32 timeout, u32 time_start )
{
  while ( MY_GET_FLAG( Flag ) == RESET )
  {
    if ( MY_GET_FLAG( I2C_FLAG_AF ) == SET )
    {
      // Generate Stop
      SET_BIT( MY_I2C->CR1, I2C_CR1_STOP );

      // Clear AF Flag
      MY_CLEAR_FLAG( I2C_FLAG_AF );

      i2c_hal->PreviousState       = I2C_STATE_NONE;
      i2c_hal->State               = HAL_I2C_STATE_READY;
      i2c_hal->Mode                = HAL_I2C_MODE_NONE;
      i2c_hal->ErrorCode           |= HAL_I2C_ERROR_AF;

      // Unlock Process
      MY_UNLOCK;

      return ERR_ERROR;
    }

    // Check for the timeout
    if ( timeout != HAL_MAX_DELAY )
    {
      if ( ((HAL_GetTick() - time_start) > timeout) || (timeout == 0U) )
      {
        if ( MY_GET_FLAG( Flag) == RESET )
        {
          i2c_hal->PreviousState       = I2C_STATE_NONE;
          i2c_hal->State               = HAL_I2C_STATE_READY;
          i2c_hal->Mode                = HAL_I2C_MODE_NONE;
          i2c_hal->ErrorCode           |= HAL_I2C_ERROR_TIMEOUT;

          // Unlock Process
          MY_UNLOCK;

          return ERR_ERROR;
        }
      }
    }
  }

  return ERR_OK;
}

MyI2c::ErrType MyI2c::waitOnRXNE_FlagUntilTimeout( u32 timeout, u32 time_start )
{
  while ( MY_GET_FLAG( I2C_FLAG_RXNE ) == RESET )
  {
    // Check if a STOPF is detected
    if ( MY_GET_FLAG( I2C_FLAG_STOPF ) == SET )
    {
      // Clear STOP Flag
      MY_CLEAR_FLAG( I2C_FLAG_STOPF );

      i2c_hal->PreviousState       = I2C_STATE_NONE;
      i2c_hal->State               = HAL_I2C_STATE_READY;
      i2c_hal->Mode                = HAL_I2C_MODE_NONE;
      i2c_hal->ErrorCode           |= HAL_I2C_ERROR_NONE;

      // Unlock Process
      MY_UNLOCK;

      return ERR_ERROR;
    }

    // Check for the timeout
    if ( ((HAL_GetTick() - time_start) > timeout) || (timeout == 0U) )
    {
      if ( MY_GET_FLAG( I2C_FLAG_RXNE ) == RESET )
      {
        i2c_hal->PreviousState       = I2C_STATE_NONE;
        i2c_hal->State               = HAL_I2C_STATE_READY;
        i2c_hal->Mode                = HAL_I2C_MODE_NONE;
        i2c_hal->ErrorCode           |= HAL_I2C_ERROR_TIMEOUT;

        // Unlock Process
        MY_UNLOCK;

        return ERR_ERROR;
      }
    }
  }

  return ERR_OK;
}

//#endif // USE_I2C
