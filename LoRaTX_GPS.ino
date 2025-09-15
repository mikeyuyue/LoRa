#include <Adafruit_GPS.h>
#include <STM32L0.h>
#include "LoRaRadio.h"

// ---------------- GPS Setup ----------------
#define GPSSerial Serial1
Adafruit_GPS GPS(&GPSSerial);
#define GPSECHO false

uint32_t timer = millis();
String GPSReply;

// ---------------- LoRa Setup ----------------
const int ss = 10;
const int reset = 9;
const int dio0 = 2;

void setup() {
  // Serial monitor
  Serial.begin(115200);
  Serial.println("GPS + LoRa transmitter starting...");

  // -------- GPS Init --------
  GPS.begin(9600);
  GPS.sendCommand(PMTK_SET_NMEA_OUTPUT_RMCGGA);
  GPS.sendCommand(PMTK_SET_NMEA_UPDATE_1HZ);
  GPS.sendCommand(PGCMD_ANTENNA);
  delay(1000);
  GPSSerial.println(PMTK_Q_RELEASE);

  // -------- LoRa Init --------
  LoRaRadio.begin(915000000);
  pinMode(LED_BUILTIN, OUTPUT);
  LoRaRadio.setFrequency(915000000);
  LoRaRadio.setTxPower(14);
  LoRaRadio.setBandwidth(LoRaRadio.BW_125);
  LoRaRadio.setSpreadingFactor(LoRaRadio.SF_7);
  LoRaRadio.setCodingRate(LoRaRadio.CR_4_5);
  LoRaRadio.setLnaBoost(true);
}

void loop() {
  // ---------------- GPS Handling ----------------
  char c = GPS.read();
  if (GPSECHO && c) Serial.print(c);

  if (GPS.newNMEAreceived()) {
    if (!GPS.parse(GPS.lastNMEA())) return; 
  }

  if (millis() - timer > 2000) {  // every ~2 sec
    timer = millis();
    GPSReply = "";

    GPSReply = "Fix:" + String(GPS.fix) + " Q:" + String(GPS.fixquality);
    if (GPS.fix) {
      GPSReply += " Lat:" + String(GPS.latitude, 4) + GPS.lat;
      GPSReply += " Lon:" + String(GPS.longitude, 4) + GPS.lon;
      GPSReply += " Spd(kn):" + String(GPS.speed, 2);
      GPSReply += " Alt:" + String(GPS.altitude, 2);
    }

    Serial.println(GPSReply);

    // ---------------- LoRa Transmit ----------------
    digitalWrite(LED_BUILTIN, HIGH);
    delay(100);

    LoRaRadio.beginPacket();
    LoRaRadio.write((const uint8_t*)GPSReply.c_str(), GPSReply.length());
    LoRaRadio.endPacket();

    digitalWrite(LED_BUILTIN, LOW);
  }
}
