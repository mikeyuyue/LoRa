#include <STM32L0.h>
#include "LoRaRadio.h"

void setup() {
  Serial.begin(115200);
  Serial.println("LoRa Receiver");

  LoRaRadio.begin(915000000);
  LoRaRadio.setFrequency(915000000);
  LoRaRadio.setTxPower(14);
  LoRaRadio.setBandwidth(LoRaRadio.BW_125);
  LoRaRadio.setSpreadingFactor(LoRaRadio.SF_7);
  LoRaRadio.setCodingRate(LoRaRadio.CR_4_5);
  LoRaRadio.setLnaBoost(true);

  LoRaRadio.receive(0); // continuous receive
}

void loop() {
  if (LoRaRadio.parsePacket()) {
    String received = "";

    while (LoRaRadio.available()) {
      received += (char)LoRaRadio.read();  // append characters into string
    }

    Serial.print("Received packet: ");
    Serial.println(received);

    Serial.print("RSSI: ");
    Serial.println(LoRaRadio.packetRssi());

    Serial.print("SNR: ");
    Serial.println(LoRaRadio.packetSnr());

    Serial.println("-----------------------------");
  }
}
