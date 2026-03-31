#include <Wire.h>
#include <WiFi.h>
#include <ThingSpeak.h>
#include <Adafruit_INA219.h>

/* ------------ WiFi Credentials ------------ */
const char* ssid = "AirFiber-Rov1ne";
const char* password = "mahBeegahY9quo9O";

/* ------------ ThingSpeak Settings ---------- */
WiFiClient client;
unsigned long channelID = 3253601;
const char* writeAPIKey = "7RU99T6B0X2I5SOE";

/* ------------ INA219 Sensors --------------- */
Adafruit_INA219 inaSolar(0x40);   // A0=0, A1=0
Adafruit_INA219 inaWind(0x41);    // A0=1, A1=0
Adafruit_INA219 inaLoad(0x44);    // A0=0, A1=1

/* ------------ Timing Control --------------- */
unsigned long lastUpdate = 0;
const unsigned long updateInterval = 15000; // 15 sec (ThingSpeak free limit)

void setup() {
  Serial.begin(115200);

  /* I2C Init */
  Wire.begin(21, 22); // SDA, SCL

  /* INA219 Init */
  if (!inaSolar.begin()) {
    Serial.println("Solar INA219 not detected");
    while (1);
  }
  if (!inaWind.begin()) {
    Serial.println("Wind INA219 not detected");
    while (1);
  }
  if (!inaLoad.begin()) {
    Serial.println("Load INA219 not detected");
    while (1);
  }

  /* WiFi Init */
  WiFi.begin(ssid, password);
  Serial.print("Connecting to WiFi");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\nWiFi Connected");

  ThingSpeak.begin(client);
}

void loop() {

  if (millis() - lastUpdate >= updateInterval) {
    lastUpdate = millis();

    /* -------- Solar Measurements -------- */
    float solarVoltage = inaSolar.getBusVoltage_V();
    float solarCurrent = inaSolar.getCurrent_mA() / 1000.0; // A
    float solarPower   = solarVoltage * solarCurrent;

    /* -------- Wind Measurements -------- */
    float windVoltage = inaWind.getBusVoltage_V();
    float windCurrent = inaWind.getCurrent_mA() / 1000.0;   // A
    float windPower   = windVoltage * windCurrent;

    /* -------- Load Measurements -------- */
    float loadVoltage = inaLoad.getBusVoltage_V();
    float loadCurrent = inaLoad.getCurrent_mA() / 1000.0;   // A
    float loadPower   = loadVoltage * loadCurrent;

    /* -------- Serial Monitor -------- */
    Serial.println("===== SYSTEM STATUS =====");
    Serial.printf("Solar : %.2f V | %.2f A | %.2f W\n",
                  solarVoltage, solarCurrent, solarPower);
    Serial.printf("Wind  : %.2f V | %.2f A | %.2f W\n",
                  windVoltage, windCurrent, windPower);
    Serial.printf("Load  : %.2f V | %.2f A | %.2f W\n",
                  loadVoltage, loadCurrent, loadPower);
    Serial.println("=========================\n");

    /* -------- ThingSpeak Upload -------- */
    ThingSpeak.setField(1, solarVoltage);
    ThingSpeak.setField(2, solarCurrent);
    ThingSpeak.setField(3, windVoltage);
    ThingSpeak.setField(4, windCurrent);
    ThingSpeak.setField(5, loadVoltage);
    ThingSpeak.setField(6, loadCurrent);

    int response = ThingSpeak.writeFields(channelID, writeAPIKey);

    if (response == 200) {
      Serial.println("ThingSpeak update successful");
    } else {
      Serial.println("ThingSpeak update failed. Error: " + String(response));
    }
  }
}
