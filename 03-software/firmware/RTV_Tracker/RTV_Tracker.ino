/*
  VALDEX RETRIEVER  |  RTV-T flight tracker
  Valdex Rocketry, Dec 2026

  Board : Heltec WiFi LoRa 32 V4 (standard V4, NOT the V4-R8)
  GPS   : Heltec L76K GNSS module, plugged into the board's SH1.25 8-pin GNSS port
  Power : 1S LiPo 2000 mAh on the SH1.25 battery port, through a screw switch
  Radio : 902-928 MHz ISM band, LoRa SF9 / 500 kHz, about 27 dBm out. No license needed.

  BEFORE YOU FLASH: set RTV_CHANNEL below.
    'A' = 906.5 MHz  -> nose tracker
    'B' = 921.5 MHz  -> av bay tracker
  The ground unit on the same letter hears it. Two trackers, two channels, never the same letter twice in one rocket.

  Packet (text, 1 per second):
    RTV,<ch>,<seq>,<lat>,<lon>,<alt_m>,<sats>,<fix_age_s>,<vbat_mV>,<boot>
    fix_age_s = 9999 means "never had a fix since power-on".
    boot = 1 for the first 30 s after a reset (tells the ground a brownout happened).

  Libraries (Arduino Library Manager):
    RadioLib (Jan Gromes)
    TinyGPSPlus (Mikal Hart)
    ESP8266 and ESP32 OLED driver for SSD1306 displays (ThingPulse)
  Board package: esp32 by Espressif, board "Heltec WiFi LoRa 32(V3)" or "ESP32S3 Dev Module".
*/

#include <SPI.h>
#include <Wire.h>
#include <RadioLib.h>
#include <TinyGPSPlus.h>
#include <SSD1306Wire.h>
#include <Preferences.h>
#include <esp_task_wdt.h>

// ===================== SET THIS PER UNIT =====================
#define RTV_CHANNEL 'A'
// =============================================================

const float RF_FREQ_A = 906.5;
const float RF_FREQ_B = 921.5;
const float   RF_BW_KHZ    = 500.0;
const uint8_t RF_SF        = 9;
const uint8_t RF_CR        = 7;       // 4/7
const uint8_t RF_SYNC      = 0x2B;    // Retriever private sync word
const int8_t  RF_POWER_DBM = 17;      // SX1262 drive; the V4 front end adds ~10 dB
const uint16_t RF_PREAMBLE = 8;
const float   RF_TCXO_V    = 1.8;
const uint32_t TX_PERIOD_MS   = 1000;
const uint32_t OLED_ON_MS     = 120000;  // screen sleeps after 2 min; PRG wakes it
const uint32_t SAVE_PERIOD_MS = 10000;   // last fix saved to flash every 10 s

// ---------------- Heltec V4 pins (from Heltec / Meshtastic pin map) ----------------
const int PIN_LORA_NSS = 8, PIN_LORA_SCK = 9, PIN_LORA_MOSI = 10, PIN_LORA_MISO = 11;
const int PIN_LORA_RST = 12, PIN_LORA_BUSY = 13, PIN_LORA_DIO1 = 14;
const int PIN_FEM_POWER = 7, PIN_FEM_EN = 2, PIN_FEM_PA_42 = 46, PIN_FEM_LNA_43 = 5;
const int PIN_VEXT = 36, PIN_LED = 35, PIN_BUTTON = 0;
const int PIN_OLED_SDA = 17, PIN_OLED_SCL = 18, PIN_OLED_RST = 21;
const int PIN_GNSS_EN = 34;      // LOW = GNSS powered
const int PIN_GNSS_RST = 42;     // LOW = reset; hold HIGH
const int PIN_GNSS_WAKE = 40;    // HIGH = force awake
const int PIN_GNSS_TX = 38;      // ESP32 -> GNSS
const int PIN_GNSS_RX = 39;      // GNSS -> ESP32
const int PIN_VBAT_ADC = 1;
const int PIN_VBAT_CTRL = 37;    // HIGH = battery divider connected
const float VBAT_SCALE = 4.9 * 1.045;

SX1262 radio = new Module(PIN_LORA_NSS, PIN_LORA_DIO1, PIN_LORA_RST, PIN_LORA_BUSY, SPI);
TinyGPSPlus gps;
HardwareSerial GNSS(1);
SSD1306Wire display(0x3c, PIN_OLED_SDA, PIN_OLED_SCL, GEOMETRY_128_64);
Preferences prefs;

uint32_t seq = 0, lastTx = 0, lastSave = 0, oledOnAt = 0;
bool radioOk = false, oledOn = true;
uint8_t txFails = 0;

double lastLat = 0, lastLon = 0;
float lastAltM = 0;
uint32_t lastFixMs = 0;
bool fixThisBoot = false, savedFixExists = false;

float rfFreq() { return RTV_CHANNEL == 'B' ? RF_FREQ_B : RF_FREQ_A; }

// ------------------------------------------------------------------
void femInit() {
  pinMode(PIN_FEM_POWER, OUTPUT);  digitalWrite(PIN_FEM_POWER, HIGH);
  delay(5);
  pinMode(PIN_FEM_EN, OUTPUT);     digitalWrite(PIN_FEM_EN, HIGH);
  pinMode(PIN_FEM_PA_42, OUTPUT);  digitalWrite(PIN_FEM_PA_42, HIGH);   // V4.2: full PA
  pinMode(PIN_FEM_LNA_43, OUTPUT); digitalWrite(PIN_FEM_LNA_43, LOW);   // V4.3: LNA path
}

bool radioInit() {
  int s = radio.begin(rfFreq(), RF_BW_KHZ, RF_SF, RF_CR, RF_SYNC,
                      RF_POWER_DBM, RF_PREAMBLE, RF_TCXO_V, false);
  if (s != RADIOLIB_ERR_NONE) { Serial.printf("[RADIO] init failed %d\n", s); return false; }
  radio.setDio2AsRfSwitch(true);
  return true;
}

void gnssSend(const char* body) {          // wraps "PCAS04,7" as "$PCAS04,7*hh\r\n"
  uint8_t ck = 0;
  for (const char* p = body; *p; p++) ck ^= (uint8_t)*p;
  GNSS.printf("$%s*%02X\r\n", body, ck);
}

void gnssInit() {
  pinMode(PIN_GNSS_RST, OUTPUT);  digitalWrite(PIN_GNSS_RST, HIGH);
  pinMode(PIN_GNSS_WAKE, OUTPUT); digitalWrite(PIN_GNSS_WAKE, HIGH);
  pinMode(PIN_GNSS_EN, OUTPUT);   digitalWrite(PIN_GNSS_EN, LOW);
  GNSS.setRxBufferSize(1024);
  GNSS.begin(9600, SERIAL_8N1, PIN_GNSS_RX, PIN_GNSS_TX);
  delay(300);
  gnssSend("PCAS04,7");   // GPS + BeiDou + GLONASS
}

uint16_t readVbatMv() {
  digitalWrite(PIN_VBAT_CTRL, HIGH);
  delay(2);
  uint32_t mv = 0;
  for (int i = 0; i < 8; i++) mv += analogReadMilliVolts(PIN_VBAT_ADC);
  digitalWrite(PIN_VBAT_CTRL, LOW);
  return (uint16_t)((mv / 8) * VBAT_SCALE);
}

void wdtInit() {
#if ESP_ARDUINO_VERSION_MAJOR >= 3
  esp_task_wdt_config_t cfg = { 8000, 0, true };
  if (esp_task_wdt_reconfigure(&cfg) != ESP_OK) esp_task_wdt_init(&cfg);
#else
  esp_task_wdt_init(8, true);
#endif
  esp_task_wdt_add(NULL);
}

void oledInit() {
  pinMode(PIN_OLED_RST, OUTPUT);
  digitalWrite(PIN_OLED_RST, LOW);  delay(50);
  digitalWrite(PIN_OLED_RST, HIGH); delay(50);
  display.init();
  display.flipScreenVertically();
  display.setTextAlignment(TEXT_ALIGN_LEFT);
}

// ------------------------------------------------------------------
void setup() {
  Serial.begin(115200);
  delay(200);
  pinMode(PIN_VEXT, OUTPUT); digitalWrite(PIN_VEXT, LOW);
  pinMode(PIN_LED, OUTPUT);  digitalWrite(PIN_LED, LOW);
  pinMode(PIN_BUTTON, INPUT_PULLUP);
  pinMode(PIN_VBAT_CTRL, OUTPUT); digitalWrite(PIN_VBAT_CTRL, LOW);
  analogSetPinAttenuation(PIN_VBAT_ADC, ADC_2_5db);
  delay(100);

  oledInit();
  oledOnAt = millis();

  // A reset in flight comes back up reporting the last saved fix at once.
  prefs.begin("rtv", false);
  lastLat  = prefs.getDouble("lat", 0.0);
  lastLon  = prefs.getDouble("lon", 0.0);
  lastAltM = prefs.getFloat("alt", 0.0);
  savedFixExists = prefs.getBool("ok", false);

  gnssInit();
  femInit();
  SPI.begin(PIN_LORA_SCK, PIN_LORA_MISO, PIN_LORA_MOSI, PIN_LORA_NSS);
  radioOk = radioInit();
  wdtInit();
  Serial.printf("[RTV-T] channel %c  %.1f MHz  radio %s\n", RTV_CHANNEL, rfFreq(), radioOk ? "OK" : "FAILED");
}

// ------------------------------------------------------------------
void loop() {
  esp_task_wdt_reset();

  while (GNSS.available()) gps.encode(GNSS.read());
  if (gps.location.isUpdated() && gps.location.isValid()) {
    lastLat = gps.location.lat();
    lastLon = gps.location.lng();
    if (gps.altitude.isValid()) lastAltM = gps.altitude.meters();
    lastFixMs = millis();
    fixThisBoot = true;
  }
  if (fixThisBoot && millis() - lastSave > SAVE_PERIOD_MS && millis() - lastFixMs < 3000) {
    lastSave = millis();
    prefs.putDouble("lat", lastLat);
    prefs.putDouble("lon", lastLon);
    prefs.putFloat("alt", lastAltM);
    prefs.putBool("ok", true);
    savedFixExists = true;
  }

  if (digitalRead(PIN_BUTTON) == LOW && !oledOn) {
    display.displayOn(); oledOn = true; oledOnAt = millis();
  }
  if (oledOn && millis() - oledOnAt > OLED_ON_MS) { display.displayOff(); oledOn = false; }

  if (millis() - lastTx < TX_PERIOD_MS) return;
  lastTx = millis();

  if (!radioOk) {                       // keep trying to bring the radio back
    radioOk = radioInit();
    if (!radioOk) return;
  }

  uint8_t sats = gps.satellites.isValid() ? gps.satellites.value() : 0;
  uint32_t fixAgeS;
  if (fixThisBoot)         fixAgeS = (millis() - lastFixMs) / 1000;
  else if (savedFixExists) fixAgeS = 9998;   // position is from before the reset
  else                     fixAgeS = 9999;
  uint16_t vbat = readVbatMv();
  bool booting = millis() < 30000;

  char pkt[112];
  snprintf(pkt, sizeof(pkt), "RTV,%c,%lu,%.6f,%.6f,%.1f,%u,%lu,%u,%d",
           RTV_CHANNEL, (unsigned long)seq, lastLat, lastLon, lastAltM,
           sats, (unsigned long)fixAgeS, vbat, booting ? 1 : 0);

  digitalWrite(PIN_LED, HIGH);
  int s = radio.transmit((uint8_t*)pkt, strlen(pkt));
  digitalWrite(PIN_LED, LOW);
  if (s == RADIOLIB_ERR_NONE) txFails = 0;
  else if (++txFails >= 5) { radioOk = false; txFails = 0; }
  Serial.println(pkt);

  if (oledOn) {
    char l[5][32];
    snprintf(l[0], 32, "RETRIEVER %c  %.1f", RTV_CHANNEL, rfFreq());
    snprintf(l[1], 32, "TX #%lu %s", (unsigned long)seq, s == RADIOLIB_ERR_NONE ? "OK" : "FAIL");
    snprintf(l[2], 32, "SATS %u  %s", sats,
             fixAgeS <= 3 ? "FIX" : (fixAgeS < 9998 ? "STALE" : "NO FIX"));
    snprintf(l[3], 32, "%.5f %.5f", lastLat, lastLon);
    snprintf(l[4], 32, "BAT %.2f V  ALT %.0f ft", vbat / 1000.0, lastAltM * 3.28084);
    display.clear();
    display.setFont(ArialMT_Plain_10);
    for (int i = 0; i < 5; i++) display.drawString(0, i * 12, l[i]);
    display.display();
  }
  seq++;
}
