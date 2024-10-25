#include <Common/types.h>
#include <Common/common.h>
#include "Dbg/dbg.h"
#include "my_i2c.h"
#include "Timer/cur_time.h"

#ifdef USE_I2C


#define I2C_TIMEOUT_FLAG          35U         // Timeout 35 ms
#define I2C_TIMEOUT_BUSY_FLAG     25U         // Timeout 25 ms
#define I2C_NO_OPTION_FRAME       0xFFFF0000U // XferOptions default value


#define I2C_STATE_NONE            ((uint32_t)(HAL_I2C_MODE_NONE))

#define MY_DISABLE_IRQ    //__disable_irq()
#define MY_ENABLE_IRQ     //__enable_irq()

#if 0
#define MY_LOCK
#define MY_UNLOCK
#else

#define MY_LOCK \
  do {                                  \
    if ( i2c_hal->Lock == HAL_LOCKED )  \
    {                                   \
      last_error = ErrType::I2C_BUSY;   \
      return false;                     \
    }                                   \
    i2c_hal->Lock = HAL_LOCKED;         \
  } while ( false )

#define MY_UNLOCK \
  do {                                  \
    i2c_hal->Lock = HAL_UNLOCKED;       \
  } while ( false )

#endif


#define MY_CLEAR_FLAG(FLAG) (MY_I2C->SR1 = ~((FLAG) & I2C_FLAG_MASK))

#define MY_GET_FLAG(FLAG) ((((u8)((FLAG) >> 16U)) == 0x01U)  \
                                                ? ((((MY_I2C->SR1) & ((FLAG) & I2C_FLAG_MASK)) == ((FLAG) & I2C_FLAG_MASK)) ? SET : RESET)  \
                                                : ((((MY_I2C->SR2) & ((FLAG) & I2C_FLAG_MASK)) == ((FLAG) & I2C_FLAG_MASK)) ? SET : RESET))

#define MY_I2C i2c_hal->Instance


bool MyI2c::myMemRead( u8 mem_address, u8 * data, u16 len, u32 timeout )
{
  // Init time_start for timeout management
  u32 time_start = HAL_GetTick(); // curMillisecond();

  //logg( "MyI2c::myMemRead( device_address %u, mem_address %u, len $u )   time_start $ul", device_address, mem_address, len, time_start );
  last_error = ErrType::I2C_OK;

  if ( i2c_hal->State != HAL_I2C_STATE_READY )
  {
    last_error = ErrType::I2C_BUSY;
    return false;
  }

  // Wait until BUSY flag is reset
  if ( !waitOnFlagUntilTimeout( I2C_FLAG_BUSY, SET, I2C_TIMEOUT_BUSY_FLAG, time_start ) )
    return false;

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
  if ( !requestMemoryRead( mem_address, timeout, time_start ) )
  {
    // Unlock Process
    MY_UNLOCK;

    return false;
  }

  // Disable all active IRQs around ADDR clearing and STOP programming
  // because the EV6_3 software sequence must complete before the current byte end of transfer
  MY_DISABLE_IRQ;


  // Disable Acknowledge
  //CLEAR_BIT( MY_I2C->CR1, I2C_CR1_ACK ); // !!!!

#if 1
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

    // Clear ADDR flag
    __HAL_I2C_CLEAR_ADDRFLAG( i2c_hal );

    // Generate Stop
    SET_BIT( MY_I2C->CR1, I2C_CR1_STOP );
  } else
  /*if ( i2c_hal->XferSize == 2U )
  {
    // Enable Pos
    SET_BIT( MY_I2C->CR1, I2C_CR1_POS );

    // Clear ADDR flag
    __HAL_I2C_CLEAR_ADDRFLAG( i2c_hal );

    // Disable Acknowledge
    CLEAR_BIT( MY_I2C->CR1, I2C_CR1_ACK );
  } else*/
  {
    // Enable Acknowledge
    SET_BIT( MY_I2C->CR1, I2C_CR1_ACK );

    // Clear ADDR flag
    __HAL_I2C_CLEAR_ADDRFLAG( i2c_hal );
  }
#endif

  while ( i2c_hal->XferSize > 0U )
  {
    //if ( i2c_hal->XferSize <= 3U )
    //{
      // One byte
      /*if ( i2c_hal->XferSize == 1U )
      {
        // Wait until RXNE flag is set
        if ( !waitOnRXNE_FlagUntilTimeout( timeout, time_start ) )
        {
          // Re-enable IRQs
          MY_ENABLE_IRQ;

          // Unlock Process
          MY_UNLOCK;

          return false;
        }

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
        if ( !waitOnFlagUntilTimeout( I2C_FLAG_BTF, RESET, timeout, time_start ) )
        {
          // Re-enable IRQs
          MY_ENABLE_IRQ;

          // Unlock Process
          MY_UNLOCK;

          return false;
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
        if ( !waitOnFlagUntilTimeout( I2C_FLAG_BTF, RESET, timeout, time_start ) )
        {
          // Re-enable IRQs
          MY_ENABLE_IRQ;

          // Unlock Process
          MY_UNLOCK;

          return false;
        }

        // Disable Acknowledge
        CLEAR_BIT( MY_I2C->CR1, I2C_CR1_ACK );

        // Read data from DR
        *i2c_hal->pBuffPtr = (u8)MY_I2C->DR;

        // Increment Buffer pointer
        i2c_hal->pBuffPtr++;

        // Update counter
        i2c_hal->XferSize--;
        i2c_hal->XferCount--;

        // Wait until BTF flag is set
        if ( !waitUntilBTF_flagIsSet() )
        {
          // Re-enable IRQs
          MY_ENABLE_IRQ;

          // Unlock Process
          MY_UNLOCK;

          return false;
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

        // Read data from DR
        *i2c_hal->pBuffPtr = (u8)MY_I2C->DR;

        // Increment Buffer pointer
        i2c_hal->pBuffPtr++;

        // Update counter
        i2c_hal->XferSize--;
        i2c_hal->XferCount--;
      }
    } else */
    {
      // Wait until RXNE flag is set
      if ( !waitOnRXNE_FlagUntilTimeout( timeout, time_start ) )
      {
        // Re-enable IRQs
        MY_ENABLE_IRQ;

        // Unlock Process
        MY_UNLOCK;

        return false;
      }

      // Read data from DR
      *i2c_hal->pBuffPtr = (u8)MY_I2C->DR;

      // Increment Buffer pointer
      i2c_hal->pBuffPtr++;

      // Update counter
      i2c_hal->XferSize--;
      i2c_hal->XferCount--;

      //logg( "   a byte is read.   XferSize %u", i2c_hal->XferSize );

      if ( i2c_hal->XferSize == 0u )
      {
        // Generate Stop
        SET_BIT( MY_I2C->CR1, I2C_CR1_STOP );
      }

      /*if ( MY_GET_FLAG( I2C_FLAG_BTF ) == SET )
      {
        if ( i2c_hal->XferSize == 3U )
        {
          // Disable Acknowledge
          CLEAR_BIT(hi2c->Instance->CR1, I2C_CR1_ACK);
        }

        // Read data from DR
        *i2c_hal->pBuffPtr = (u8)MY_I2C->DR;

        // Increment Buffer pointer
        i2c_hal->pBuffPtr++;

        // Update counter
        i2c_hal->XferSize--;
        i2c_hal->XferCount--;
      }*/
    }
  }

  // Re-enable IRQs
  MY_ENABLE_IRQ;

  i2c_hal->State = HAL_I2C_STATE_READY;
  i2c_hal->Mode = HAL_I2C_MODE_NONE;

  // Unlock Process
  MY_UNLOCK;

  //MyAssertRet( last_error == ErrType::I2C_OK );
  return true;
}


bool MyI2c::requestMemoryRead( u8 mem_address, u32 timeout, u32 time_start )
{
  //logg( "MyI2c::requestMemoryRead()" );
  // Enable Acknowledge
  //!!!SET_BIT( MY_I2C->CR1, I2C_CR1_ACK );

  //logg( "MyI2c::requestMemoryRead()" );

  // Generate Start
  SET_BIT( MY_I2C->CR1, I2C_CR1_START );

  // Wait until SB flag is set
  if ( !waitOnFlagUntilTimeout( I2C_FLAG_SB, RESET, timeout, time_start ) )
  {
    if ( READ_BIT( MY_I2C->CR1, I2C_CR1_START ) == I2C_CR1_START )
      i2c_hal->ErrorCode = HAL_I2C_WRONG_START;

    return false;
  }

  //logg( "   START generated" );

  // Send slave address
  MY_I2C->DR = I2C_7BIT_ADD_WRITE( device_address );

  // Wait until ADDR flag is set
  if ( !waitOnMasterAddressFlagUntilTimeout( I2C_FLAG_ADDR, timeout, time_start ) )
    return false;

  // Clear ADDR flag
  __HAL_I2C_CLEAR_ADDRFLAG( i2c_hal );

  //logg( "   slave address sent" );

  // Wait until TXE flag is set
  if ( !waitOnTXE_flagUntilTimeout( timeout, time_start ) )
  {
    if ( i2c_hal->ErrorCode == HAL_I2C_ERROR_AF )
      SET_BIT( MY_I2C->CR1, I2C_CR1_STOP ); // Generate Stop

    return false;
  }

  //logg( "   TXE waited to be SET" );

  // Send Memory Address
  MY_I2C->DR = I2C_MEM_ADD_LSB( mem_address );

  // Wait until TXE flag is set
  if ( !waitOnTXE_flagUntilTimeout( timeout, time_start ) )
  {
    if ( i2c_hal->ErrorCode == HAL_I2C_ERROR_AF )
      SET_BIT( MY_I2C->CR1, I2C_CR1_STOP ); // Generate Stop

    return false;
  }

  //logg( "   memory address sent, TXE waited to be SET" );

  // Generate Restart
  SET_BIT( MY_I2C->CR1, I2C_CR1_START );

  // Wait until SB flag is set
  if ( !waitOnFlagUntilTimeout( I2C_FLAG_SB, RESET, timeout, time_start ) )
  {
    if ( READ_BIT( MY_I2C->CR1, I2C_CR1_START ) == I2C_CR1_START )
      i2c_hal->ErrorCode = HAL_I2C_WRONG_START;

    return false;
  }

  (void) I2C2->SR1; // !!!

  //logg( "   restart is done" );

  // Send slave address (for reading now)
  MY_I2C->DR = I2C_7BIT_ADD_READ( device_address );

  // Wait until ADDR flag is set
  if ( !waitOnMasterAddressFlagUntilTimeout( I2C_FLAG_ADDR, timeout, time_start ) )
    return false;

  // Clear ADDR flag
  __HAL_I2C_CLEAR_ADDRFLAG( i2c_hal ); // !!!!

  //logg( "   slave address (for reading) sent" );

  return true;
}


bool MyI2c::waitUntilBTF_flagIsSet()
{
  volatile u32 count = I2C_TIMEOUT_FLAG * (SystemCoreClock / 25U / 1000U);

  //logg( "waitUntilBTF_flagIsSet()   count %ul", count );

  do
  {
    count--;
    if ( count == 0U )
    {
      i2c_hal->PreviousState       = I2C_STATE_NONE; // TODO: remove copy-paste
      i2c_hal->State               = HAL_I2C_STATE_READY;
      i2c_hal->Mode                = HAL_I2C_MODE_NONE;
      i2c_hal->ErrorCode           |= HAL_I2C_ERROR_TIMEOUT;

      last_error = ErrType::I2C_BTF_TIMEOUT;
      return false;
    }
  } while ( MY_GET_FLAG( I2C_FLAG_BTF ) == RESET );

  return true;
}

bool MyI2c::waitOnFlagUntilTimeout( u32 flag, FlagStatus status, u32 timeout, u32 time_start )
{
  // Wait until flag is set
  while ( true )
  {
    u16 f = MY_GET_FLAG( flag );
    //logg( "waitOnFlagUntilTimeout( status %u )   f %u", status, f );

    if ( f != status )
      break; // return true

    // Check for the timeout
    if ( timeout == HAL_MAX_DELAY )
      continue;

    if ( ((HAL_GetTick() - time_start) > timeout) || (timeout == 0U) )
    {
      //logg( "waitOnFlagUntilTimeout()   TimeOut!" );

      if ( MY_GET_FLAG( flag ) != status ) // Last check
        break;

      i2c_hal->PreviousState     = I2C_STATE_NONE; // TODO: remove copy-paste
      i2c_hal->State             = HAL_I2C_STATE_READY;
      i2c_hal->Mode              = HAL_I2C_MODE_NONE;
      i2c_hal->ErrorCode         |= HAL_I2C_ERROR_TIMEOUT;

      last_error = ErrType::I2C_TIMEOUT;
      return false;
    }
  }

  return true;
}

bool MyI2c::waitOnTXE_flagUntilTimeout( u32 timeout, u32 time_start )
{
  while ( MY_GET_FLAG( I2C_FLAG_TXE ) == RESET )
  {
    // Check if a NACK is detected
    if ( !isAcknowledgeSucceeded() )
      return false;

    // Check for the timeout
    if ( timeout == HAL_MAX_DELAY )
      continue;

    if ( ((HAL_GetTick() - time_start) > timeout) || (timeout == 0U) )
    {
      //logg( "waitOnTXE_flagUntilTimeout()   TimeOut!" );

      if ( MY_GET_FLAG( I2C_FLAG_TXE ) != RESET ) // Last check
        break;

      i2c_hal->PreviousState       = I2C_STATE_NONE; // TODO: remove copy-paste
      i2c_hal->State               = HAL_I2C_STATE_READY;
      i2c_hal->Mode                = HAL_I2C_MODE_NONE;
      i2c_hal->ErrorCode           |= HAL_I2C_ERROR_TIMEOUT;

      last_error = ErrType::I2C_TIMEOUT;
      return false;
    }
  }

  return true;
}

bool MyI2c::isAcknowledgeSucceeded()
{
  if ( MY_GET_FLAG( I2C_FLAG_AF ) == RESET )
    return true;

  //logg( "isAcknowledgeSucceeded()  Acknowledge failed" );

  // Clear NACKF flag
  MY_CLEAR_FLAG( I2C_FLAG_AF );

  i2c_hal->PreviousState       = I2C_STATE_NONE; // TODO: remove copy-paste
  i2c_hal->State               = HAL_I2C_STATE_READY;
  i2c_hal->Mode                = HAL_I2C_MODE_NONE;
  i2c_hal->ErrorCode           |= HAL_I2C_ERROR_AF;

  last_error = ErrType::I2C_ACKNOWLEDGE_FAILED;
  return false;
}

bool MyI2c::waitOnMasterAddressFlagUntilTimeout( u32 flag, u32 timeout, u32 time_start )
{
  while ( MY_GET_FLAG( flag ) == RESET )
  {
    if ( !isAcknowledgeSucceeded() )
    {
      // Generate Stop
      SET_BIT( MY_I2C->CR1, I2C_CR1_STOP );

      return false;
    }

    // Check for the timeout
    if ( timeout == HAL_MAX_DELAY )
      continue;

    if ( ((HAL_GetTick() - time_start) > timeout) || (timeout == 0U) )
    {
      //logg( "waitOnMasterAddressFlagUntilTimeout()   TimeOut!" );

      if ( MY_GET_FLAG( flag ) != RESET ) // Last check
        break;

      i2c_hal->PreviousState       = I2C_STATE_NONE; // TODO: remove copy-paste
      i2c_hal->State               = HAL_I2C_STATE_READY;
      i2c_hal->Mode                = HAL_I2C_MODE_NONE;
      i2c_hal->ErrorCode           |= HAL_I2C_ERROR_TIMEOUT;

      last_error = ErrType::I2C_TIMEOUT;
      return false;
    }
  }

  return true;
}

bool MyI2c::waitOnRXNE_FlagUntilTimeout( u32 timeout, u32 time_start )
{
  while ( MY_GET_FLAG( I2C_FLAG_RXNE ) == RESET )
  {
    // Check if a STOPF is detected
    if ( MY_GET_FLAG( I2C_FLAG_STOPF ) == SET )
    {
      //logg( "waitOnRXNE_FlagUntilTimeout()   StopF detected" );

      // Clear STOP flag
      MY_CLEAR_FLAG( I2C_FLAG_STOPF );

      i2c_hal->PreviousState       = I2C_STATE_NONE; // TODO: remove copy-paste
      i2c_hal->State               = HAL_I2C_STATE_READY;
      i2c_hal->Mode                = HAL_I2C_MODE_NONE;
      i2c_hal->ErrorCode           |= HAL_I2C_ERROR_NONE;

      last_error = ErrType::I2C_STOPF_DETECTED;
      return false;
    }

    // Check for the timeout
    if ( timeout == HAL_MAX_DELAY )
      continue;

    if ( ((HAL_GetTick() - time_start) > timeout) || (timeout == 0U) )
    {
      //logg( "waitOnRXNE_FlagUntilTimeout()   TimeOut!" );

      if ( MY_GET_FLAG( I2C_FLAG_RXNE ) != RESET ) // Last check
        break;

      i2c_hal->PreviousState       = I2C_STATE_NONE; // TODO: remove copy-paste
      i2c_hal->State               = HAL_I2C_STATE_READY;
      i2c_hal->Mode                = HAL_I2C_MODE_NONE;
      i2c_hal->ErrorCode           |= HAL_I2C_ERROR_TIMEOUT;

      last_error = ErrType::I2C_TIMEOUT;
      return false;
    }
  }

  return true;
}

#endif // USE_I2C
