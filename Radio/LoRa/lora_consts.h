#pragma once


#ifdef USE_LORA

const u8 LORA_BUF_SIZE                    = 128;
const u8 LORA_VALID_DATA_LEN              = 100; // <=104 - with explicit header and with payload CRC. May be bigger with implicit header or withoud payload CRC.
const u8 LORA_DEFAULT_MAX_PAYLOAD_LENGTH  = 100; // should be not greater than LORA_VALID_DATA_LEN

const u8 LORA_MY_HEADER_SIZE              = 2;

#endif // USE_LORA
