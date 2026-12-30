/*
  VALDEX GROUND  |  VDX-G handheld + Mission Control receiver
  Valdex Rocketry, Rev H, Dec 2026

  Hears both the Retriever (RTV) and Valdex Telemetry (VDX) packets on its channel.
  Works alone as a handheld finder, or on USB-C to a Mac running Valdex Mission Control.
  Channel A = 906.5 MHz (nose, B.2).  Channel B = 921.5 MHz (av bay, B.1).

  USB serial (115200), one line each, for Mission Control:
    RX,<ms>,<rssi_dbm>,<snr_db>,<packet exactly as received>
    GS,<ms>,<fix 0/1>,<lat>,<lon>,<alt_m>,<sats>,<speed_mps>,<course_deg>,<ch>,<ground_mV>   (once per second)

  Board : Heltec WiFi LoRa 32 V4 (standard V4, NOT the V4-R8)
  GPS   : Heltec L76K GNSS module on the GNSS port (gives YOUR position for distance + bearing)
  Power : 1S LiPo 2000 mAh through a slide switch; charges over USB-C

  Screen 1 (default): distance and bearing to the rocket, with an arrow.
    Walking (GPS speed > 0.6 m/s): arrow points where to go, relative to the way you walk.
    Standing still: arrow is north-up, "N-UP" shows in the corner.
  Screen 2: rocket lat/lon, max altitude, both batteries, signal.
  PRG button: short press = next screen.  Hold 2 s = switch channel A <-> B (saved).

  The rocket's last known position is saved per channel and survives a reset or a dead battery.
  USB serial prints a CSV line + Google Maps link for every packet.

  Libraries: RadioLib, TinyGPSPlus, ThingPulse SSD1306 (same as the tracker).
*/

#include <SPI.h>
#include <Wire.h>
#include <RadioLib.h>
#include <TinyGPSPlus.h>
#include <SSD1306Wire.h>
#include <Preferences.h>
#include <esp_task_wdt.h>

// ===================== DEFAULT CHANNEL FOR THIS UNIT =====================
#define RTV_DEFAULT_CHANNEL 'A'
// ========================================================================

const float RF_FREQ_A = 906.5;
const float RF_FREQ_B = 921.5;
const float   RF_BW_KHZ    = 500.0;
const uint8_t RF_SF        = 9;
const uint8_t RF_CR        = 7;
const uint8_t RF_SYNC      = 0x2B;
const int8_t  RF_POWER_DBM = 10;      // ground only listens
const uint16_t RF_PREAMBLE = 8;
const float   RF_TCXO_V    = 1.8;

const int PIN_LORA_NSS = 8, PIN_LORA_SCK = 9, PIN_LORA_MOSI = 10, PIN_LORA_MISO = 11;
const int PIN_LORA_RST = 12, PIN_LORA_BUSY = 13, PIN_LORA_DIO1 = 14;
const int PIN_FEM_POWER = 7, PIN_FEM_EN = 2, PIN_FEM_PA_42 = 46, PIN_FEM_LNA_43 = 5;
const int PIN_VEXT = 36, PIN_LED = 35, PIN_BUTTON = 0;
const int PIN_OLED_SDA = 17, PIN_OLED_SCL = 18, PIN_OLED_RST = 21;
const int PIN_GNSS_EN = 34, PIN_GNSS_RST = 42, PIN_GNSS_WAKE = 40;
const int PIN_GNSS_TX = 38, PIN_GNSS_RX = 39;
const int PIN_VBAT_ADC = 1, PIN_VBAT_CTRL = 37;
const float VBAT_SCALE = 4.9 * 1.045;

SX1262 radio = new Module(PIN_LORA_NSS, PIN_LORA_DIO1, PIN_LORA_RST, PIN_LORA_BUSY, SPI);
TinyGPSPlus gps;
HardwareSerial GNSS(1);
SSD1306Wire display(0x3c, PIN_OLED_SDA, PIN_OLED_SCL, GEOMETRY_128_64);
Preferences prefs;

volatile bool packetFlag = false;
bool radioOk = false;
char channel = RTV_DEFAULT_CHANNEL;
uint8_t screen = 0;

// Rocket
double rLat = 0, rLon = 0;
float rAltM = 0, rssi = 0, snr = 0;
int rSats = 0, rBoot = 0, rState = -1;
float rAglM = 0, rVz = 0, rMaxAglM = 0;
bool rIsVdx = false;
const char* STATE_NAME[] = {"PAD", "ASCENT", "DROGUE", "MAIN", "LANDED"};
long rFixAge = 9999;
unsigned long rSeq = 0;
uint16_t rVbat = 0;
uint32_t lastRxMs = 0, saveCount = 0;
bool haveData = false, haveRocketPos = false;
float padAltM = 0, maxAglFt = 0;
bool padSet = false;

void IRAM_ATTR onPacket() { packetFlag = true; }
float rfFreq() { return channel == 'B' ? RF_FREQ_B : RF_FREQ_A; }

// ------------------------------------------------------------------
void femInit() {
  pinMode(PIN_FEM_POWER, OUTPUT);  digitalWrite(PIN_FEM_POWER, HIGH);
  delay(5);
  pinMode(PIN_FEM_EN, OUTPUT);     digitalWrite(PIN_FEM_EN, HIGH);
  pinMode(PIN_FEM_PA_42, OUTPUT);  digitalWrite(PIN_FEM_PA_42, HIGH);
  pinMode(PIN_FEM_LNA_43, OUTPUT); digitalWrite(PIN_FEM_LNA_43, LOW);   // RX LNA on (V4.3)
}

bool radioStart() {
  int s = radio.begin(rfFreq(), RF_BW_KHZ, RF_SF, RF_CR, RF_SYNC,
                      RF_POWER_DBM, RF_PREAMBLE, RF_TCXO_V, false);
  if (s != RADIOLIB_ERR_NONE) { Serial.printf("[RADIO] init failed %d\n", s); return false; }
  radio.setDio2AsRfSwitch(true);
  radio.setDio1Action(onPacket);
  return radio.startReceive() == RADIOLIB_ERR_NONE;
}

void gnssSend(const char* body) {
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
  gnssSend("PCAS04,7");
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

void loadLastKnown() {
  char k[6];
  snprintf(k, sizeof(k), "lat%c", channel); rLat = prefs.getDouble(k, 0.0);
  snprintf(k, sizeof(k), "lon%c", channel); rLon = prefs.getDouble(k, 0.0);
  snprintf(k, sizeof(k), "alt%c", channel); rAltM = prefs.getFloat(k, 0.0);
  haveRocketPos = (rLat != 0.0 || rLon != 0.0);
  haveData = false; padSet = false; maxAglFt = 0;
}

void saveLastKnown() {
  char k[6];
  snprintf(k, sizeof(k), "lat%c", channel); prefs.putDouble(k, rLat);
  snprintf(k, sizeof(k), "lon%c", channel); prefs.putDouble(k, rLon);
  snprintf(k, sizeof(k), "alt%c", channel); prefs.putFloat(k, rAltM);
}

// RTV,<ch>,<seq>,<lat>,<lon>,<alt_m>,<sats>,<fix_age_s>,<vbat_mV>,<boot>
// VDX,<ch>,<seq>,<t_ms>,<lat>,<lon>,<gps_alt_m>,<sats>,<fix_age_s>,<agl_m>,<vz>,<state>,<max_agl_m>,<vbat_mV>,<boot>
bool parsePacket(char* s) {
  char* f[16];
  int n = 0;
  char* save = nullptr;
  char* tok = strtok_r(s, ",", &save);
  while (tok && n < 16) { f[n++] = tok; tok = strtok_r(nullptr, ",", &save); }
  if (n < 2 || f[1][0] != channel) return false;
  int iLat, iSats;
  if (n == 10 && strcmp(f[0], "RTV") == 0) {
    rIsVdx = false; iLat = 3; iSats = 6;
    rFixAge = atol(f[7]); rVbat = (uint16_t)atoi(f[8]); rBoot = atoi(f[9]);
  } else if (n == 15 && strcmp(f[0], "VDX") == 0) {
    rIsVdx = true; iLat = 4; iSats = 7;
    rFixAge = atol(f[8]);
    rAglM = atof(f[9]); rVz = atof(f[10]); rState = atoi(f[11]); rMaxAglM = atof(f[12]);
    rVbat = (uint16_t)atoi(f[13]); rBoot = atoi(f[14]);
  } else return false;
  rSeq  = strtoul(f[2], nullptr, 10);
  rSats = atoi(f[iSats]);
  if (rFixAge < 9999) {
    rLat  = atof(f[iLat]);
    rLon  = atof(f[iLat + 1]);
    rAltM = atof(f[iLat + 2]);
    haveRocketPos = true;
  }
  return true;
}

// ------------------------------------------------------------------
const char* compass8(double deg) {
  static const char* names[8] = {"N", "NE", "E", "SE", "S", "SW", "W", "NW"};
  int i = (int)((deg + 22.5) / 45.0) & 7;
  return names[i];
}

void drawArrow(int cx, int cy, int r, double deg) {
  double a = deg * DEG_TO_RAD;
  int tx = cx + (int)(r * sin(a)), ty = cy - (int)(r * cos(a));
  int bx = cx - (int)(r * sin(a)), by = cy + (int)(r * cos(a));
  display.drawLine(bx, by, tx, ty);
  double l = a + 2.6, rr = a - 2.6;
  display.drawLine(tx, ty, tx + (int)(r * 0.5 * sin(l)), ty - (int)(r * 0.5 * cos(l)));
  display.drawLine(tx, ty, tx + (int)(r * 0.5 * sin(rr)), ty - (int)(r * 0.5 * cos(rr)));
  display.drawCircle(cx, cy, r + 2);
}

void drawFindScreen() {
  char buf[32];
  uint32_t ageS = haveData ? (millis() - lastRxMs) / 1000 : 0;
  bool meFix = gps.location.isValid() && gps.location.age() < 3000;

  display.setFont(ArialMT_Plain_10);
  if (haveData) snprintf(buf, 32, "CH %c  %lus ago%s", channel, (unsigned long)ageS, ageS > 10 ? " LOST" : "");
  else          snprintf(buf, 32, "CH %c  %.1f  LISTENING", channel, rfFreq());
  display.drawString(0, 0, buf);

  if (!haveRocketPos) {
    display.drawString(0, 20, "No rocket position yet");
    display.drawString(0, 34, "Tracker on? Same channel?");
    return;
  }
  if (!meFix) {
    display.drawString(0, 16, "Waiting for YOUR GPS fix");
    snprintf(buf, 32, "R %.5f", rLat);  display.drawString(0, 30, buf);
    snprintf(buf, 32, "  %.5f", rLon);  display.drawString(0, 42, buf);
    return;
  }

  double meLat = gps.location.lat(), meLon = gps.location.lng();
  double distM = TinyGPSPlus::distanceBetween(meLat, meLon, rLat, rLon);
  double brg   = TinyGPSPlus::courseTo(meLat, meLon, rLat, rLon);
  bool walking = gps.speed.isValid() && gps.speed.mps() > 0.6 && gps.course.isValid();

  double distFt = distM * 3.28084;
  if (distFt < 2000) snprintf(buf, 32, "%.0f ft", distFt);
  else               snprintf(buf, 32, "%.2f mi", distM / 1609.34);
  display.setFont(ArialMT_Plain_24);
  display.drawString(0, 14, buf);

  display.setFont(ArialMT_Plain_10);
  snprintf(buf, 32, "BRG %03.0f %s", brg, compass8(brg));
  display.drawString(0, 42, buf);

  double arrowDeg = brg;
  if (walking) {
    double rel = brg - gps.course.deg();
    while (rel > 180) rel -= 360;
    while (rel < -180) rel += 360;
    arrowDeg = rel;
    if (fabs(rel) < 15)  snprintf(buf, 32, "STRAIGHT");
    else                 snprintf(buf, 32, "TURN %s %.0f", rel > 0 ? "R" : "L", fabs(rel));
  } else {
    snprintf(buf, 32, "N-UP");
  }
  display.drawString(0, 53, buf);
  drawArrow(104, 38, 16, arrowDeg);
}

void drawInfoScreen() {
  char l[5][32];
  float aglFt = rIsVdx ? rAglM * 3.28084 : (padSet ? (rAltM - padAltM) * 3.28084 : 0);
  float maxFt = rIsVdx ? rMaxAglM * 3.28084 : maxAglFt;
  if (rIsVdx && rState >= 0 && rState <= 4)
    snprintf(l[0], 32, "CH %c %s SAT %d", channel, STATE_NAME[rState], rSats);
  else
    snprintf(l[0], 32, "CH %c  #%lu  SAT %d", channel, rSeq, rSats);
  snprintf(l[1], 32, "LAT %.6f", rLat);
  snprintf(l[2], 32, "LON %.6f", rLon);
  snprintf(l[3], 32, "AGL %.0f MAX %.0f ft", aglFt, maxFt);
  snprintf(l[4], 32, "R %.2fV G %.2fV %.0fdBm%s", rVbat / 1000.0, readVbatMv() / 1000.0, rssi,
           rBoot ? " RST" : "");
  display.setFont(ArialMT_Plain_10);
  for (int i = 0; i < 5; i++) display.drawString(0, i * 12, l[i]);
}

void drawScreen() {
  display.clear();
  if (screen == 0) drawFindScreen(); else drawInfoScreen();
  display.display();
}

void switchChannel() {
  channel = (channel == 'A') ? 'B' : 'A';
  prefs.putChar("ch", channel);
  loadLastKnown();
  radioOk = radioStart();
  Serial.printf("[CH] now %c %.1f MHz\n", channel, rfFreq());
}

void handleButton() {
  static uint32_t downAt = 0;
  static bool down = false, longDone = false;
  bool pressed = digitalRead(PIN_BUTTON) == LOW;
  if (pressed && !down) { down = true; downAt = millis(); longDone = false; }
  if (pressed && down && !longDone && millis() - downAt > 2000) { longDone = true; switchChannel(); }
  if (!pressed && down) {
    down = false;
    if (!longDone && millis() - downAt > 40) screen = (screen + 1) % 2;
  }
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

  pinMode(PIN_OLED_RST, OUTPUT);
  digitalWrite(PIN_OLED_RST, LOW);  delay(50);
  digitalWrite(PIN_OLED_RST, HIGH); delay(50);
  display.init();
  display.flipScreenVertically();
  display.setTextAlignment(TEXT_ALIGN_LEFT);

  prefs.begin("rtvg", false);
  channel = prefs.getChar("ch", RTV_DEFAULT_CHANNEL);
  if (channel != 'A' && channel != 'B') channel = 'A';
  loadLastKnown();
  if (haveRocketPos) Serial.printf("[BOOT] Last known %c: https://maps.google.com/?q=%.6f,%.6f\n", channel, rLat, rLon);

  gnssInit();
  femInit();
  SPI.begin(PIN_LORA_SCK, PIN_LORA_MISO, PIN_LORA_MOSI, PIN_LORA_NSS);
  radioOk = radioStart();
  wdtInit();
  Serial.printf("[VDX-G] channel %c %.1f MHz radio %s\n", channel, rfFreq(), radioOk ? "OK" : "FAILED");
}

// ------------------------------------------------------------------
void loop() {
  esp_task_wdt_reset();
  while (GNSS.available()) gps.encode(GNSS.read());
  handleButton();

  if (!radioOk) {
    static uint32_t retry = 0;
    if (millis() - retry > 2000) { retry = millis(); radioOk = radioStart(); }
  }

  if (packetFlag) {
    packetFlag = false;
    uint8_t buf[128];
    size_t len = radio.getPacketLength();
    if (len > sizeof(buf) - 1) len = sizeof(buf) - 1;
    int s = radio.readData(buf, len);
    buf[len] = 0;

    char raw[128];
    memcpy(raw, buf, len + 1);                // parsePacket cuts buf apart; keep the original
    if (s == RADIOLIB_ERR_NONE && parsePacket((char*)buf)) {
      rssi = radio.getRSSI();
      snr  = radio.getSNR();
      lastRxMs = millis();
      haveData = true;
      bool fresh = rFixAge <= 3;
      if (fresh && !padSet) { padAltM = rAltM; padSet = true; }
      if (fresh && padSet) {
        float agl = (rAltM - padAltM) * 3.28084;
        if (agl > maxAglFt) maxAglFt = agl;
      }
      if (fresh && (++saveCount % 5 == 0)) saveLastKnown();
      digitalWrite(PIN_LED, HIGH); delay(15); digitalWrite(PIN_LED, LOW);
      Serial.printf("RX,%lu,%.1f,%.1f,%s\n", (unsigned long)millis(), rssi, snr, raw);
    }
    radio.startReceive();
  }

  static uint32_t lastGs = 0;
  if (millis() - lastGs > 1000) {
    lastGs = millis();
    bool fix = gps.location.isValid() && gps.location.age() < 3000;
    Serial.printf("GS,%lu,%d,%.6f,%.6f,%.1f,%u,%.2f,%.1f,%c,%u\n", (unsigned long)millis(), fix ? 1 : 0,
                  fix ? gps.location.lat() : 0.0, fix ? gps.location.lng() : 0.0,
                  gps.altitude.isValid() ? gps.altitude.meters() : 0.0,
                  gps.satellites.isValid() ? (unsigned)gps.satellites.value() : 0u,
                  gps.speed.isValid() ? gps.speed.mps() : 0.0, gps.course.isValid() ? gps.course.deg() : 0.0,
                  channel, readVbatMv());
  }

  static uint32_t lastDraw = 0;
  if (millis() - lastDraw > 400) { lastDraw = millis(); drawScreen(); }
}
