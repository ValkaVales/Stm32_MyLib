#include "lcd.h"
#include "lcd_common_commands.h"
#include "Common/common.h"


#ifdef USE_ST7789_V2

void LcdAndTouch::init_St7789()
{
  // Software Reset
  //spi.sendCommand( CMD_SOFTWARE_RESET );
  //HAL_Delay( 150 );

  // Out of sleep mode
  spi.sendCommand( CMD_EXIT_SLEEP );
  HAL_Delay( 120 ); // 120?

  // Set Color Mode
  spi.sendCommand( CMD_PIXEL_FORMAT );
  {
    u8 data[] = { 0x55 }; // 16-bit color
    spi.sendDataArray( sizeof( data ), data );
  }

  //HAL_Delay( 10 );

  applyOrientation();
  //commandWithData( CMD_MEMORY_DISPLAY_CONTROL, 0x00 ); // MADCTL

  //spi.sendCommandAnd4BytesOfData( CMD_COLUMN_ADRESS_SET, _WORD_AS_2_BYTES_IN_LITTLE_ENDIAN( 0 ), _WORD_AS_2_BYTES_IN_LITTLE_ENDIAN( screen_size.width ) );
  //spi.sendCommandAnd4BytesOfData( CMD_ROW_ADRESS_SET   , _WORD_AS_2_BYTES_IN_LITTLE_ENDIAN( 0 ), _WORD_AS_2_BYTES_IN_LITTLE_ENDIAN( screen_size.height ) );


  spi.sendCommand( CMD_COLOR_INVERSION_ON ); // Inversion ON
  //HAL_Delay( 10 );

  spi.sendCommand( CMD_NORMAL_DISPLAY_ON ); // Normal Display on
  //HAL_Delay( 10 );

  spi.sendCommand( CMD_TURN_DISPLAY_ON ); // Main screen turned on
  //HAL_Delay( 10 );
}

#endif // USE_ST7789_V2
