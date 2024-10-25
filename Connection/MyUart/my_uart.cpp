#include "my_uart.h"

const u32 MY_UART_TIMEOUT = 100;


MyUart::MyUart( UART_HandleTypeDef * uart_hal )
  : uart_hal ( uart_hal )
{
}

MyUart::~MyUart()
{
}

u8 MyUart::readByteSimple()
{
  u8 res = 0;
  if ( HAL_OK == HAL_UART_Receive( uart_hal, &res, 1, MY_UART_TIMEOUT ) )
    return res;

  return 0;
}

bool MyUart::readByte( u8 & data )
{
  if ( HAL_OK == HAL_UART_Receive( uart_hal, &data, 1, MY_UART_TIMEOUT ) )
    return true;

  return false;
}

bool MyUart::readBytes( u8 * data, u8 len )
{
  if ( HAL_OK == HAL_UART_Receive( uart_hal, data, len, MY_UART_TIMEOUT ) )
    return true;

  return false;
}

bool MyUart::writeByte( u8 data )
{
  if ( HAL_OK == HAL_UART_Transmit( uart_hal, &data, 1, MY_UART_TIMEOUT ) )
    return true;

  return false;
}

bool MyUart::writeBytes( u8 const * data, u8 len )
{
  if ( HAL_OK == HAL_UART_Transmit( uart_hal, data, len, MY_UART_TIMEOUT ) )
    return true;

  return false;
}

