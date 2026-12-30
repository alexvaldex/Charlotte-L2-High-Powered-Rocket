# 03 Software

<p align="center"><img src="../docs/images/mission_control_cinematic.png" width="100%" alt="Valdex Mission Control in cinematic mode"></p>

Charlotte's tracking stack is homemade: three firmwares for the Heltec WiFi LoRa 32 V4 and a ground station that runs in Chrome with no install. **None of it is connected to recovery.** The commercial altimeters fly the parachutes; this software tells you where the rocket is and what it did.

## The pieces

| Code | Runs on | Job |
|---|---|---|
| [`firmware/VDX_Telemetry`](firmware/VDX_Telemetry/VDX_Telemetry.ino) | **B.1**, av bay: Heltec V4 + L76K + BMP280 | GPS, baro height, flight phase, 2 Hz packets in flight, 20 Hz onboard flight log |
| [`firmware/RTV_Tracker`](firmware/RTV_Tracker/RTV_Tracker.ino) | **B.2**, nose: Heltec V4 + L76K ("Retriever") | Independent GPS locator, 1 Hz |
| [`firmware/VDX_Ground`](firmware/VDX_Ground/VDX_Ground.ino) | **VDX-G**, two identical ground units: Heltec V4 + L76K | Handheld finder with range and bearing, or a USB receiver for Mission Control |
| [`mission-control/Valdex_Mission_Control.html`](mission-control/Valdex_Mission_Control.html) | Any laptop, in Chrome | Live 3D trajectory, recovery bearing, flight phases, logs, replay, video capture |

## Radio plan

| Channel | Frequency | Who transmits | Who listens |
|---|---|---|---|
| A | 906.5 MHz | B.2 nose tracker | VDX-G handheld |
| B | 921.5 MHz | B.1 av bay telemetry | VDX-G on USB to the laptop |

LoRa SF9, 500 kHz bandwidth, CR 4/7, sync word 0x2B, in the 902 to 928 MHz ISM band. Hold PRG for 2 s on a ground unit to swap channels. Either ground unit works alone. Check the radio rules where you fly.

## Packets

**B.1 telemetry** (1 Hz on the pad and after landing, 2 Hz in flight):
```
VDX,<ch>,<seq>,<t_ms>,<lat>,<lon>,<gps_alt_m>,<sats>,<fix_age_s>,<agl_m>,<vz_mps>,<state>,<max_agl_m>,<vbat_mV>,<boot>
state: 0 PAD, 1 ASCENT, 2 DROGUE, 3 MAIN, 4 LANDED
```
**B.2 tracker** (1 Hz): `RTV,<ch>,<seq>,<lat>,<lon>,<alt_m>,<sats>,<fix_age_s>,<vbat_mV>,<boot>`

**Ground unit to the laptop** (USB serial, 115200):
```
RX,<ms>,<rssi_dbm>,<snr_db>,<packet exactly as received>
GS,<ms>,<fix>,<lat>,<lon>,<alt_m>,<sats>,<speed_mps>,<course_deg>,<ch>,<ground_mV>
```
`fix_age_s` = 9999 means no fix yet, 9998 means a position saved before a reset.

## Flight log (B.1)

The board records 20 Hz rows (`t_ms,agl_m,vz_mps,state,lat,lon,gps_alt_m,sats`) to LittleFS file `/fNNN.csv`, from 2 s before launch to 30 s after landing. Over USB at 115200: `LIST`, `DUMP <n>`, `ERASE`. The L76K can drop lock in boost, so flight phase comes from the barometer and GPS gives position only.

## Set up and flash

1. **Arduino IDE 2** with the Espressif **esp32** board package. Select **Heltec WiFi LoRa 32 V4** and turn on **USB CDC on boot**.
2. **Libraries** (Library Manager): RadioLib, TinyGPSPlus, ThingPulse SSD1306 ("ESP8266 and ESP32 OLED driver"), Adafruit BMP280, Adafruit Unified Sensor.
3. **B.1:** open `VDX_Telemetry`, keep `VDX_CHANNEL 'B'`, upload. The serial monitor at 115200 should show radio OK, baro OK, fs OK. Type `LIST`, then `ERASE` once so the first flight is `f001`.
4. **B.2:** open `RTV_Tracker`, set `RTV_CHANNEL 'A'`, upload.
5. **Both ground units:** upload `VDX_Ground`. Set `RTV_DEFAULT_CHANNEL 'B'` on the unit that stays at the laptop and `'A'` on the handheld.
6. **Mission Control:** open the HTML file in Chrome. Press **Connect receiver**, pick the port, and check that RX and GS lines arrive. Open it once at home first, so it's cached for the field.

Use the standard Heltec V4, not the V4-R8. Some header comments in `RTV_Tracker` still describe an earlier 2000 mAh pack and screw switch; Charlotte uses the 1100 mAh pack with no switch, plugged in at the prep table.

## Mission Control

<table>
<tr>
<td><img src="../docs/images/mission_control_dark.png" alt="Mission Control live view"><br>Live view: 3D trajectory, range and bearing, flight phase timeline, and signal for every unit.</td>
<td><img src="../docs/images/mission_control_find.png" alt="Mission Control find mode with QR code"><br><b>Find</b> mode after landing. Scan the QR code to put the landing spot on your phone.</td>
</tr>
</table>

- **Demo flight** runs a simulated flight so you can learn the screen at home. Screenshots here are from the demo, not real data.
- **Cinematic** (key C) hides the controls and slowly orbits the 3D view. **Record** saves the tab as a video.
- **Privacy** hides coordinates and map links before you post anything.
- **Save log** before you close the tab. The last live session is also kept in the browser.

## Going further

[Valdex Telemetry](https://github.com/alexvaldex/Valdex_Telemetry) is a separate project: a fuller ground and analysis app for the same packet formats.

## Status

**Untested on hardware.** Before flight:
- walk test B.2 with the laptop off
- jar test the barometer
- run both radios at full power for 10 minutes beside the armed altimeters (Rev H sheet 15)

The flight recorder (system C) firmware isn't in this repo yet. See [KNOWN_ISSUES.md](../KNOWN_ISSUES.md).

## License

MIT, see [LICENSE](LICENSE). Mission Control includes a QR code generator under its own MIT license, noted in the file.
