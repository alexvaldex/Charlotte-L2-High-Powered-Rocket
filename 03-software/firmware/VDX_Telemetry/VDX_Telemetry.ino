/*
  VALDEX TELEMETRY  |  VDX-T  (system B.1, av bay)
  Valdex Rocketry, Rev H, Dec 2026

  Built on the Retriever tracker. Adds a BMP280 for barometric height, a flight-phase
  state machine, 2 Hz packets in flight, and an on-board 20 Hz flight log.

  Board : Heltec WiFi LoRa 32 V4 (standard V4, not V4-R8)
  GPS   : Heltec L76K on the 8-pin GNSS port
  Baro  : BMP280 breakout on header JP5: 3V3, GND, SDA = GPIO4, SCL = GPIO6
          (GPIO5 and GPIO7 drive the LoRa front end: never use them)
  Power : protected 1S 1100 mAh on the battery port. No switch: plug in at the prep table.
  Radio : channel B = 921.5 MHz. The nose Retriever (RTV-A) stays on channel A = 906.5 MHz.

  TELEMETRY ONLY. This board has no connection to either recovery altimeter.

  Packet (text):
    VDX,<ch>,<seq>,<t_ms>,<lat>,<lon>,<gps_alt_m>,<sats>,<fix_age_s>,<agl_m>,<vz_mps>,<state>,<max_agl_m>,<vbat_mV>,<boot>
    state: 0 PAD, 1 ASCENT, 2 DROGUE (descent after apogee), 3 MAIN, 4 LANDED
    fix_age_s: 9998 = position saved before a reset, 9999 = no fix yet
    Rate: 1 Hz on the pad and after landing, 2 Hz in flight.

  Flight log: LittleFS file /f<NNN>.csv, opened at launch with the 2 s before it.
  20 Hz rows: t_ms,agl_m,vz_mps,state,lat,lon,gps_alt_m,sats
  USB serial commands (115200): LIST, DUMP <n>, ERASE

  Libraries: RadioLib, TinyGPSPlus, ThingPulse SSD1306, Adafruit BMP280 (+ Adafruit Unified Sensor)
*/

#include <SPI.h>
#include <Wire.h>
#include <RadioLib.h>
#include <TinyGPSPlus.h>
#include <SSD1306Wire.h>
#include <Preferences.h>
#include <Adafruit_BMP280.h>
#include <LittleFS.h>
#include <esp_task_wdt.h>
#include <math.h>

#define VDX_CHANNEL 'B'

const float RF_FREQ_A = 906.5, RF_FREQ_B = 921.5;
const float   RF_BW_KHZ = 500.0;
const uint8_t RF_SF = 9, RF_CR = 7, RF_SYNC = 0x2B;
const int8_t  RF_POWER_DBM = 17;
const uint16_t RF_PREAMBLE = 8;
const float   RF_TCXO_V = 1.8;

const uint32_t TX_SLOW_MS = 1000, TX_FAST_MS = 500;
const uint32_t BARO_MS = 50;            // 20 Hz
const uint32_t OLED_ON_MS = 120000, SAVE_PERIOD_MS = 10000;

// Heltec V4 pins
const int PIN_LORA_NSS = 8, PIN_LORA_SCK = 9, PIN_LORA_MOSI = 10, PIN_LORA_MISO = 11;
const int PIN_LORA_RST = 12, PIN_LORA_BUSY = 13, PIN_LORA_DIO1 = 14;
const int PIN_FEM_POWER = 7, PIN_FEM_EN = 2, PIN_FEM_PA_42 = 46, PIN_FEM_LNA_43 = 5;
const int PIN_VEXT = 36, PIN_LED = 35, PIN_BUTTON = 0;
const int PIN_OLED_SDA = 17, PIN_OLED_SCL = 18, PIN_OLED_RST = 21;
const int PIN_GNSS_EN = 34, PIN_GNSS_RST = 42, PIN_GNSS_WAKE = 40, PIN_GNSS_TX = 38, PIN_GNSS_RX = 39;
const int PIN_VBAT_ADC = 1, PIN_VBAT_CTRL = 37;
const int PIN_BARO_SDA = 4, PIN_BARO_SCL = 6;
const float VBAT_SCALE = 4.9 * 1.045;

SX1262 radio = new Module(PIN_LORA_NSS, PIN_LORA_DIO1, PIN_LORA_RST, PIN_LORA_BUSY, SPI);
TinyGPSPlus gps;
HardwareSerial GNSS(1);
SSD1306Wire display(0x3c, PIN_OLED_SDA, PIN_OLED_SCL, GEOMETRY_128_64);
Preferences prefs;
Adafruit_BMP280 bmp(&Wire1);

enum State : uint8_t { PAD = 0, ASCENT = 1, DROGUE = 2, MAIN = 3, LANDED = 4 };
const char* STATE_NAME[] = {"PAD", "ASCENT", "DROGUE", "MAIN", "LANDED"};

// ---------- general ----------
uint32_t seq = 0, lastTx = 0, lastSave = 0, oledOnAt = 0, lastBaro = 0;
bool radioOk = false, oledOn = true, baroOk = false, fsOk = false;
uint8_t txFails = 0;

// ---------- GPS ----------
double lastLat = 0, lastLon = 0;
float lastAltM = 0;
uint32_t lastFixMs = 0;
bool fixThisBoot = false, savedFixExists = false;

// ---------- baro + flight ----------
float padAltM = 0;          // pressure altitude of the pad (std atmosphere)
bool padSet = false;
float hEst = 0, vEst = 0;   // alpha-beta filter, AGL metres and m/s
float maxAgl = 0;
State state = PAD;
uint32_t launchMs = 0, apogeeMs = 0;
uint16_t cntLaunch = 0, cntApogee = 0, cntMain = 0, cntStill = 0;

// ---------- log ----------
struct Row { uint32_t t; float agl, vz; uint8_t st; };
const int PRE = 40;          // 2 s at 20 Hz
Row ring[PRE];
int ringHead = 0, ringCount = 0;
File logFile;
uint32_t lastFlush = 0, landedAt = 0;
bool logging = false;

float rfFreq() { return VDX_CHANNEL == 'B' ? RF_FREQ_B : RF_FREQ_A; }

// ------------------------------------------------------------------
void femInit() {
  pinMode(PIN_FEM_POWER, OUTPUT);  digitalWrite(PIN_FEM_POWER, HIGH);
  delay(5);
  pinMode(PIN_FEM_EN, OUTPUT);     digitalWrite(PIN_FEM_EN, HIGH);
  pinMode(PIN_FEM_PA_42, OUTPUT);  digitalWrite(PIN_FEM_PA_42, HIGH);
  pinMode(PIN_FEM_LNA_43, OUTPUT); digitalWrite(PIN_FEM_LNA_43, LOW);
}

bool radioInit() {
  int s = radio.begin(rfFreq(), RF_BW_KHZ, RF_SF, RF_CR, RF_SYNC, RF_POWER_DBM, RF_PREAMBLE, RF_TCXO_V, false);
  if (s != RADIOLIB_ERR_NONE) { Serial.printf("[RADIO] init failed %d\n", s); return false; }
  radio.setDio2AsRfSwitch(true);
  return true;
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

bool baroInit() {
  Wire1.begin(PIN_BARO_SDA, PIN_BARO_SCL, 400000);
  bool ok = bmp.begin(0x76) || bmp.begin(0x77);
  if (!ok) { Serial.println("[BARO] BMP280 not found at 0x76 or 0x77"); return false; }
  bmp.setSampling(Adafruit_BMP280::MODE_NORMAL, Adafruit_BMP280::SAMPLING_X2,
                  Adafruit_BMP280::SAMPLING_X16, Adafruit_BMP280::FILTER_X4,
                  Adafruit_BMP280::STANDBY_MS_1);
  return true;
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
// Flight log
void logOpen() {
  if (!fsOk || logging) return;
  uint16_t n = prefs.getUShort("fnum", 0) + 1;
  prefs.putUShort("fnum", n);
  char name[16];
  snprintf(name, sizeof(name), "/f%03u.csv", n);
  logFile = LittleFS.open(name, FILE_WRITE);
  if (!logFile) { Serial.println("[LOG] open failed"); return; }
  logFile.println("t_ms,agl_m,vz_mps,state,lat,lon,gps_alt_m,sats");
  int start = (ringHead - ringCount + PRE) % PRE;     // 2 s before launch
  for (int i = 0; i < ringCount; i++) {
    const Row& r = ring[(start + i) % PRE];
    logFile.printf("%lu,%.2f,%.2f,%u,,,,\n", (unsigned long)r.t, r.agl, r.vz, r.st);
  }
  logging = true;
  lastFlush = millis();
  Serial.printf("[LOG] recording %s\n", name);
}

void logRow(uint32_t t) {
  ring[ringHead] = { t, hEst, vEst, (uint8_t)state };
  ringHead = (ringHead + 1) % PRE;
  if (ringCount < PRE) ringCount++;
  if (!logging) return;
  bool fresh = fixThisBoot && millis() - lastFixMs < 2000;
  if (fresh)
    logFile.printf("%lu,%.2f,%.2f,%u,%.6f,%.6f,%.1f,%u\n", (unsigned long)t, hEst, vEst, state,
                   lastLat, lastLon, lastAltM, gps.satellites.isValid() ? gps.satellites.value() : 0);
  else
    logFile.printf("%lu,%.2f,%.2f,%u,,,,\n", (unsigned long)t, hEst, vEst, state);
  if (millis() - lastFlush > 1000) { logFile.flush(); lastFlush = millis(); }
}

void logClose() {
  if (!logging) return;
  logFile.close();
  logging = false;
  Serial.println("[LOG] closed");
}

void serialCommands() {
  static char buf[32];
  static uint8_t n = 0;
  while (Serial.available()) {
    char c = Serial.read();
    if (c != '\n' && c != '\r') { if (n < sizeof(buf) - 1) buf[n++] = c; continue; }
    buf[n] = 0; n = 0;
    if (!fsOk) { Serial.println("[LOG] no filesystem"); continue; }
    if (strcmp(buf, "LIST") == 0) {
      File root = LittleFS.open("/");
      for (File f = root.openNextFile(); f; f = root.openNextFile())
        Serial.printf("%s %u bytes\n", f.name(), (unsigned)f.size());
    } else if (strncmp(buf, "DUMP ", 5) == 0) {
      char name[16];
      snprintf(name, sizeof(name), "/f%03d.csv", atoi(buf + 5));
      File f = LittleFS.open(name, FILE_READ);
      if (!f) { Serial.println("[LOG] no such flight"); continue; }
      Serial.printf("BEGIN %s\n", name);
      while (f.available()) { Serial.write(f.read()); esp_task_wdt_reset(); }
      Serial.println("END");
      f.close();
    } else if (strcmp(buf, "ERASE") == 0 && !logging) {
      LittleFS.format();
      prefs.putUShort("fnum", 0);
      Serial.println("[LOG] erased");
    }
  }
}

// ------------------------------------------------------------------
// Barometer + flight phase. Telemetry only: nothing here fires anything.
float pressureAltM(float pa) { return 44330.0f * (1.0f - powf(pa / 101325.0f, 0.190295f)); }

void saveFlightState() {
  prefs.putUChar("st", (uint8_t)state);
  prefs.putFloat("pad", padAltM);
  prefs.putFloat("max", maxAgl);
}

void setState(State s) {
  state = s;
  saveFlightState();
  Serial.printf("[FLIGHT] %s at %.1f m AGL\n", STATE_NAME[s], hEst);
}

void baroStep() {
  if (!baroOk) return;
  float pa = bmp.readPressure();
  if (!(pa > 20000 && pa < 110000)) return;          // reject a bad read
  float alt = pressureAltM(pa);
  const float dt = BARO_MS / 1000.0f;

  if (!padSet) { padAltM = alt; padSet = true; hEst = 0; vEst = 0; }

  float meas = alt - padAltM;
  float pred = hEst + vEst * dt;
  float r = meas - pred;
  hEst = pred + 0.35f * r;
  vEst = vEst + (0.08f / dt) * r;

  // Track the pad slowly while sitting still, so weather drift does not read as height.
  // LANDED also re-zeroes and can detect a launch, so a board that was not power-cycled
  // (or that resumed after a reset) is ready for the next flight.
  if ((state == PAD || state == LANDED) && fabsf(vEst) < 2.0f) { padAltM += 0.002f * meas; }

  if (hEst > maxAgl && state != PAD && state != LANDED) maxAgl = hEst;

  switch (state) {
    case PAD:
    case LANDED:
      cntLaunch = (hEst > 20 && vEst > 15) ? cntLaunch + 1 : 0;
      if (cntLaunch >= 3) {
        launchMs = millis(); maxAgl = hEst;
        logClose();
        setState(ASCENT); logOpen();
      }
      break;
    case ASCENT:
      cntApogee = (millis() - launchMs > 3000 && vEst < -2 && hEst < maxAgl - 3) ? cntApogee + 1 : 0;
      if (cntApogee >= 5) { apogeeMs = millis(); setState(DROGUE); }
      break;
    case DROGUE:
      cntMain = (millis() - apogeeMs > 2000 && fabsf(vEst) < 12) ? cntMain + 1 : 0;
      if (cntMain >= 20) setState(MAIN);
      break;
    default: break;
  }
  if (state == DROGUE || state == MAIN) {
    cntStill = (fabsf(vEst) < 1.0f) ? cntStill + 1 : 0;
    if (cntStill >= 100) { setState(LANDED); landedAt = millis(); }
  }
  if (state == LANDED && logging && millis() - landedAt > 30000) logClose();

  logRow(millis());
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

  prefs.begin("vdx", false);
  lastLat  = prefs.getDouble("lat", 0.0);
  lastLon  = prefs.getDouble("lon", 0.0);
  lastAltM = prefs.getFloat("alt", 0.0);
  savedFixExists = prefs.getBool("ok", false);

  // A reset in flight resumes the phase and the pad reference instead of re-zeroing in the air.
  uint8_t st = prefs.getUChar("st", PAD);
  if (st == ASCENT || st == DROGUE || st == MAIN) {
    state = DROGUE;               // safest guess after a reset in the air
    padAltM = prefs.getFloat("pad", 0);
    maxAgl = prefs.getFloat("max", 0);
    padSet = true;
    apogeeMs = millis();
    Serial.println("[BOOT] resumed in flight");
  } else if (st == LANDED) {
    prefs.putUChar("st", PAD);    // next power-up on the pad starts clean
  }

  fsOk = LittleFS.begin(true);
  baroOk = baroInit();
  gnssInit();
  femInit();
  SPI.begin(PIN_LORA_SCK, PIN_LORA_MISO, PIN_LORA_MOSI, PIN_LORA_NSS);
  radioOk = radioInit();
  wdtInit();
  Serial.printf("[VDX-T] ch %c %.1f MHz radio %s baro %s fs %s\n", VDX_CHANNEL, rfFreq(),
                radioOk ? "OK" : "FAIL", baroOk ? "OK" : "FAIL", fsOk ? "OK" : "FAIL");
}

// ------------------------------------------------------------------
void loop() {
  esp_task_wdt_reset();
  serialCommands();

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

  if (millis() - lastBaro >= BARO_MS) { lastBaro += BARO_MS; if (millis() - lastBaro > 500) lastBaro = millis(); baroStep(); }

  if (digitalRead(PIN_BUTTON) == LOW && !oledOn) { display.displayOn(); oledOn = true; oledOnAt = millis(); }
  if (oledOn && millis() - oledOnAt > OLED_ON_MS) { display.displayOff(); oledOn = false; }

  bool inFlight = state == ASCENT || state == DROGUE || state == MAIN;
  if (millis() - lastTx < (inFlight ? TX_FAST_MS : TX_SLOW_MS)) return;
  lastTx = millis();

  if (!radioOk) { radioOk = radioInit(); if (!radioOk) return; }

  uint8_t sats = gps.satellites.isValid() ? gps.satellites.value() : 0;
  uint32_t fixAgeS;
  if (fixThisBoot)         fixAgeS = (millis() - lastFixMs) / 1000;
  else if (savedFixExists) fixAgeS = 9998;
  else                     fixAgeS = 9999;
  uint16_t vbat = readVbatMv();
  bool booting = millis() < 30000;

  char pkt[160];
  snprintf(pkt, sizeof(pkt), "VDX,%c,%lu,%lu,%.6f,%.6f,%.1f,%u,%lu,%.1f,%.1f,%u,%.1f,%u,%d",
           VDX_CHANNEL, (unsigned long)seq, (unsigned long)millis(), lastLat, lastLon, lastAltM, sats,
           (unsigned long)fixAgeS, baroOk ? hEst : -9999.0f, baroOk ? vEst : 0.0f, (unsigned)state,
           maxAgl, vbat, booting ? 1 : 0);

  digitalWrite(PIN_LED, HIGH);
  int s = radio.transmit((uint8_t*)pkt, strlen(pkt));
  digitalWrite(PIN_LED, LOW);
  if (s == RADIOLIB_ERR_NONE) txFails = 0;
  else if (++txFails >= 5) { radioOk = false; txFails = 0; }
  Serial.println(pkt);

  if (oledOn) {
    char l[5][32];
    snprintf(l[0], 32, "VDX-T %c %.1f %s", VDX_CHANNEL, rfFreq(), s == RADIOLIB_ERR_NONE ? "TX" : "FAIL");
    snprintf(l[1], 32, "%s  AGL %.0f ft", STATE_NAME[state], hEst * 3.28084);
    snprintf(l[2], 32, "SATS %u %s  BARO %s", sats, fixAgeS <= 3 ? "FIX" : "--", baroOk ? "OK" : "X");
    snprintf(l[3], 32, "%.5f %.5f", lastLat, lastLon);
    snprintf(l[4], 32, "BAT %.2fV  LOG %s", vbat / 1000.0, logging ? "REC" : (fsOk ? "RDY" : "X"));
    display.clear();
    display.setFont(ArialMT_Plain_10);
    for (int i = 0; i < 5; i++) display.drawString(0, i * 12, l[i]);
    display.display();
  }
  seq++;
}
