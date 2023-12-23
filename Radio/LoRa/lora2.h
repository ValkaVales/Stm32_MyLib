#pragma once


class LoRa2
{
private:
  MySpi spi;

  i16 _frequency;
  i16 _packetIndex;
  i16 _implicitHeaderMode;

  void (*_onReceive)(i16);

public:
  LoRa2(
      SPI_HandleTypeDef * spi_hal,
      SpiPorts & spi_ports
      );
  ~LoRa2();

  i16 begin( i32 frequency );
  void end();

  i16 beginPacket( i16 implicit_header = false );
  i16 endPacket();

  i16 parsePacket(i16 size = 0);
  i16 packetRssi();
  float packetSnr();

  // from Print
  virtual size_t write(uint8_t byte);
  virtual size_t write(const uint8_t *buffer, size_t size);

  // from Stream
  virtual i16 available();
  virtual i16 read();
  virtual i16 peek();
  virtual void flush();

  void onReceive(void(*callback)(i16));

  void receive(i16 size = 0);
  void idle();
  void sleep();

  void setTxPower(i16 level, i16 outputPin = PA_OUTPUT_PA_BOOST_PIN);
  void setFrequency(i32 frequency);
  void setSpreadingFactor(i16 sf);
  void setSignalBandwidth(i32 sbw);
  void setCodingRate4(i16 denominator);
  void setPreambleLength(i32 length);
  void setSyncWord(i16 sw);
  void enableCrc();
  void disableCrc();

  // deprecated
  void crc() { enableCrc(); }
  void noCrc() { disableCrc(); }

  byte random();

  void setPins(i16 ss = LORA_DEFAULT_SS_PIN, i16 reset = LORA_DEFAULT_RESET_PIN, i16 dio0 = LORA_DEFAULT_DIO0_PIN);
  void setSPIFrequency(uint32_t frequency);

  void dumpRegisters(Stream& out);

private:
  void explicitHeaderMode();
  void implicitHeaderMode();

  void handleDio0Rise();

  uint8_t readRegister(uint8_t address);
  void writeRegister(uint8_t address, uint8_t value);
  uint8_t singleTransfer(uint8_t address, uint8_t value);

  static void onDio0Rise();
};

