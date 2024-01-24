#pragma once


#ifdef USE_LORA

const u8 LORA_BUF_SIZE  = 128;
const u8 VALID_DATA_LEN = 100;   // <=104 - with explicit header and with payload CRC. May be bigger with implicit header or withoud payload CRC.


//#define TRANSMIT_TIMEOUT    2000
//#define RECEIVE_TIMEOUT     2000

#endif // USE_LORA
