#include "ds18b20.h"

#define DS18B20_PORT GPIOA
#define DS18B20_PIN GPIO_PIN_1

/*
u8 DS18B20_Start()
{
  Set_Pin_Output( DS18B20_PORT, DS18B20_PIN );   // set the pin as output
  HAL_GPIO_WritePin( DS18B20_PORT, DS18B20_PIN, 0 );  // pull the pin low
  delay( 480 );   // delay according to datasheet

  Set_Pin_Input( DS18B20_PORT, DS18B20_PIN );    // set the pin as input
  delay( 80 );    // delay according to datasheet

  GPIO_PinState ps = HAL_GPIO_ReadPin( DS18B20_PORT, DS18B20_PIN );

  u8 Response = ps ? -1 : 1; // if the pin is low i.e the presence pulse is detected => Response == 1

  delay( 400 ); // 480 us delay totally.
  return Response;
}

void DS18B20_Write( u8 data )
{
  Set_Pin_Output( DS18B20_PORT, DS18B20_PIN );  // set as output

  for ( i8 i=0; i<8; i++ )
  {
    if ( (data & (1<<i)) != 0 )  // if the bit is high
    {
      // write 1
      Set_Pin_Output( DS18B20_PORT, DS18B20_PIN );  // set as output
      HAL_GPIO_WritePin( DS18B20_PORT, DS18B20_PIN, 0 );  // pull the pin LOW
      delay( 1 );  // wait for 1 us

      Set_Pin_Input( DS18B20_PORT, DS18B20_PIN );  // set as input
      delay( 50 );  // wait for 50..60 us
    } else
    {
      // write 0
      Set_Pin_Output( DS18B20_PORT, DS18B20_PIN );
      HAL_GPIO_WritePin( DS18B20_PORT, DS18B20_PIN, 0 );  // pull the pin LOW
      delay (50);  // wait for 50..60 us

      Set_Pin_Input( DS18B20_PORT, DS18B20_PIN );
    }
  }
}

u8 DS18B20_Read()
{
  u8 value = 0;

  Set_Pin_Input( DS18B20_PORT, DS18B20_PIN );

  for ( i8 i=0; i<8; i++ )
  {
    Set_Pin_Output( DS18B20_PORT, DS18B20_PIN );   // set as output

    HAL_GPIO_WritePin( DS18B20_PORT, DS18B20_PIN, 0 );  // pull the data pin LOW
    delay( 1 );  // wait for > 1us

    Set_Pin_Input( DS18B20_PORT, DS18B20_PIN );  // set as input
    if ( HAL_GPIO_ReadPin( DS18B20_PORT, DS18B20_PIN ) )  // if the pin is HIGH
    {
      value |= 1<<i;  // read = 1
    }

    delay( 50 );  // wait for 50..60 us
  }

  return value;
}

float DS18B20_ReadTemperature()
{
  u8 res = DS18B20_Start();
  HAL_Delay( 1 );
  DS18B20_Write( 0xCC );  // skip ROM
  DS18B20_Write( 0x44 );  // convert t
  HAL_Delay( 800 );

  res = DS18B20_Start();
  HAL_Delay( 1 );
  DS18B20_Write( 0xCC );  // skip ROM
  DS18B20_Write( 0xBE );  // Read Scratch-pad

  u8 b1 = DS18B20_Read();
  u8 b2 = DS18B20_Read();
  u16 temp = (b2 << 8) | b1;

  return ((float)temp) / 16.0f;
}
*/

