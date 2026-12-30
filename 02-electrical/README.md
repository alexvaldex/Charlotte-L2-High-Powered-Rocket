# 02 Electrical

<p align="center"><img src="../docs/images/avionics_architecture_card.png" width="55%" alt="Charlotte avionics architecture: two recovery chains and three tracking systems"></p>

**Two of everything that matters.** Charlotte flies five separately powered systems. Two commercial altimeters each fly the whole recovery on their own. Three DIY systems watch, track and record, and have **no wire** to either altimeter.

## The five systems

| System | Where | Hardware | Power | Job |
|---|---|---|---|---|
| **A.1 primary** | Av bay, face A | Missile Works **RRC2L** | 9 V alkaline + pull pin PP1 | Drogue at apogee, main at 600 ft |
| **A.2 backup** | Av bay, face A | Missile Works **RRC2+** | Separate 9 V + pull pin PP2 | Drogue at apogee + 1 s, main at 500 ft |
| **B.1 telemetry** | Av bay, face B | Heltec WiFi LoRa 32 V4 + L76K GPS + BMP280 | 1S 1100 mAh LiPo | Live position, baro height and flight phase, 20 Hz flight log |
| **B.2 nose tracker** | Nose | Heltec V4 + L76K ("Retriever") | 1S 1100 mAh LiPo | Independent GPS locator on a second radio channel |
| **C motion recorder** | Nose | Raspberry Pi Pico + MPU-6050 + H3LIS331 400 g accelerometer | 1S 500 mAh through a 1N5817 diode | 200 Hz motion log for replay |

A.1 and A.2 share nothing from battery to e-match. Either one can lose its battery, pin, board or e-match and the other still deploys both parachutes.

## Av bay

<table>
<tr>
<td><img src="../docs/images/avbay_sled_face_a.png" alt="Face A: RRC2L, RRC2+, 9 V batteries and pull-pin switches"><br><b>Face A, recovery.</b> RRC2L and RRC2+ on standoffs, a 9 V each, and the two Omron SS-5GL pull-pin switches at the band.</td>
<td><img src="../docs/images/avbay_sled_face_b.png" alt="Face B: Heltec V4 telemetry board, L76K GPS, BMP280 and LiPo"><br><b>Face B, telemetry.</b> Heltec V4 with the L76K GPS and BMP280 on a perfboard carrier, and its 1S pack.</td>
</tr>
</table>

- **Coupler:** 4.49 in OD x 15 in fiberglass with a 1 in switch band at the center.
- **Bulkheads:** 1/4 in G10 discs with a 2-1/4 in x 1/8 in G10 doubler on the inner face, each carrying a forged eyebolt, two terminal blocks and two charge wells (1/2 in PVC caps).
- **Sled:** 280 x 70 mm, 1/8 in G10, riding on two 3/8-16 x 18 in threaded rods through brass tube guides, held by jam-nutted stops.
- **Band holes:** four 5/32 in holes at the band center. Two carry the pull pins (90 and 270 deg, raised 7 mm toward face A), two are static ports (0 and 180 deg). All four vent once the pins are out.

> **Check the eyebolt size.** The CAD shows 1/4-20 eyebolts. The recovery drawing calls for 3/8-16 forged. See [KNOWN_ISSUES.md](../KNOWN_ISSUES.md).

## Pull-pin arming

<p align="center"><img src="../docs/drawings/revh_sheet_06.png" width="80%" alt="Rev H sheet 06: pull-pin arming detail"></p>

- **Pin in = safe.** The pin holds the SS-5GL lever down, so the NC contact is open and the 9 V line is physically broken.
- **Pin out = armed.** The lever lifts, NC closes, the altimeter powers up.
- **Wiring:** 9 V (+) to switch COM, switch NC to altimeter BAT+, 9 V (-) straight to BAT-. NO is unused. 22 AWG stranded, soldered, heat-shrunk, tied down within 20 mm.
- **Switch:** Omron SS-5GL, standard 50 g operating force with hinge lever. Not the low-force SS-5GL-F.
- **Pin:** 1/8 in stainless, 4 in, loop end, Remove Before Flight flag.

## Recovery outputs

<p align="center"><img src="../docs/drawings/revh_sheet_07.png" width="80%" alt="Rev H sheet 07: recovery outputs and charges"></p>

| Output | Wire | To |
|---|---|---|
| A.1 drogue | red / black twisted pair | Aft bulkhead, primary well |
| A.1 main | red / white twisted pair | Forward bulkhead, primary well |
| A.2 drogue | blue / black twisted pair | Aft bulkhead, backup well |
| A.2 main | blue / white twisted pair | Forward bulkhead, backup well |

Each pair passes through its **own** bulkhead hole, sealed with **epoxy putty** so ejection gas never reaches the bay. Wells are at least 20 mm apart.

## Altimeter settings

| | A.1 primary, RRC2L | A.2 backup, RRC2+ |
|---|---|---|
| Drogue | At apogee (fixed) | Apogee + 1 s (DIP switch 2 ON) |
| Main | 600 ft AGL (pushbutton) | 500 ft AGL (DIP switches 3 and 4, per the manual) |
| Mach delay | From your sim | Same as A.1 |

The RRC2+ reads its DIP switches only at power-up. If it's out of stock, an RRC3+ in Dual Deploy Backup mode fits the same spot.

## Telemetry wiring (B.1)

| BMP280 | Heltec V4 header JP5 |
|---|---|
| VCC | 3V3 |
| GND | GND |
| SDA / SDI | GPIO4 |
| SCL / SCK | GPIO6 |

Six-pin BMP280 boards: CSB to 3V3, SDO to GND (I2C address 0x76). **Never use GPIO5 or GPIO7**: they drive the LoRa front end. The L76K plugs into the Heltec's 8-pin GNSS port with its own cable.

## Motion recorder wiring (C)

| Pico pin | Function | GY-521 | H3LIS331 |
|---|---|---|---|
| 36 | 3V3 OUT | VCC | VIN |
| 13 | GND | GND and AD0 (0x68) | GND |
| 11 | GP8 / SDA | SDA | SDA (0x18) |
| 12 | GP9 / SCL | SCL | SCL |
| 39 | VSYS | | |
| 38 | GND | | |

Power: pack (+) to the 1N5817 anode, cathode (banded end) to pin 39 VSYS, pack (-) to pin 38. The diode stops a USB cable from back-charging the cell.

## Nose bay

<p align="center"><img src="../docs/images/nose_avionics.png" width="85%" alt="Nose sled with the B.2 tracker and the C motion recorder"></p>

The B.2 tracker and C recorder ride on their own G10 sled on two 3/8 in rods behind the nose plate, armed by a third pull pin through the nose wall. Fiberglass is RF-transparent at 915 MHz, so the GPS patch and whip work from inside the cone.

## Build order

Follow the Rev H build guide, sheets 19 to 26. Gates:
- don't start wiring (stage 4) until the sled passes a dry fit
- don't ground test (stage 9) until every bench row on sheet 15 passes

| Stage | Work | Sheet |
|---|---|---|
| 1 | Order and inventory | 18 |
| 2 | Coupler, band, bulkheads, holes | 20 |
| 3 | Sled: cut, drill, mount | 21 |
| 4 | Pull pins and both recovery chains | 22 |
| 5 | Bulkhead outputs: blocks, wells, seal | 23 |
| 6 | B.1, C and nose: wire and mount | 24 |
| 7 | Configure altimeters, flash firmware | 25 |
| 8 | Bench tests with test lamps | 15, 26 |
| 9 | Ground tests, supervised | 26 |
| 10 | Fly | 26 |

**Remember:** Rev H's mechanical dimensions are for the old 4 in airframe. Use the CAD for sizes and Rev H for everything else. See [KNOWN_ISSUES.md](../KNOWN_ISSUES.md).

## Files

| File | What |
|---|---|
| [`drawings/J03_Avionics_RevH.pdf`](drawings/J03_Avionics_RevH.pdf) | 26-sheet drawing set: architecture, power, sled plan, arming, outputs, sensors, logger, data flow, band and coupler, validation records, NAR review, buying, and the 8-sheet build guide |
| [`drawings/J03_Avionics_RevH_Full_BOM.pdf`](drawings/J03_Avionics_RevH_Full_BOM.pdf) | 7-sheet bill of materials with vendor links: **$406.61** to spend at December 2026 prices (no tax, shipping, tools, parachutes, motor or energetics) |
| [`/cad`](../cad/) | The av bay and nose bay in the full-rocket STEP, plus the sled, bulkhead and nose plate as single parts |

<details>
<summary><b>Preview the Rev H drawing set</b></summary>

| | |
|---|---|
| <img src="../docs/drawings/revh_sheet_01.png"> | <img src="../docs/drawings/revh_sheet_02.png"> |
| <img src="../docs/drawings/revh_sheet_03.png"> | <img src="../docs/drawings/revh_sheet_05.png"> |
| <img src="../docs/drawings/revh_sheet_08.png"> | <img src="../docs/drawings/revh_sheet_09.png"> |
| <img src="../docs/drawings/revh_sheet_10.png"> | <img src="../docs/drawings/revh_sheet_13.png"> |
| <img src="../docs/drawings/revh_sheet_14.png"> | <img src="../docs/drawings/revh_sheet_19.png"> |
| <img src="../docs/drawings/bom_summary.png"> | <img src="../docs/drawings/bom_order_plan.png"> |

</details>
