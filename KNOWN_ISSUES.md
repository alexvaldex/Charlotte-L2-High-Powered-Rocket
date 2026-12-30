# Known issues and open items

Charlotte is in build and has not flown. This page lists everything I know is open, so you can decide for yourself before you copy it. If you find something new, please open an issue.

Legend: 🔴 fix before flight · 🟠 decide before you build that part · 🟢 good to know

## 🔴 Recovery hardware was sized for a 10 lb rocket

The recovery drawings (CHR-R-001 to 003, Rev A) were drawn on Dec 18 for a 10 lb vehicle. The finished CAD model of Charlotte weighs **18.6 lb at liftoff and about 17.7 lb after burnout**. Using the same method as sheet CHR-R-003 (opening load F = Cx·q·Cd·S, Cx = 1.7, Cd 1.5 for the main and about 1.3 for the drogue, main opening at 1.5x drogue speed):

| Drogue | Main | Drogue descent | Main landing | Main opening load, M1 | Main opening load, M2 (limit case) |
|---|---|---|---|---|---|
| 18 in (Rev A) | 60 in (Rev A) | 81 ft/s | 22.5 ft/s | 391 lbf | **880 lbf** |
| 18 in | 84 in | 81 ft/s | 16.1 ft/s | 767 lbf | **1725 lbf** |
| 24 in | 60 in | 61 ft/s | 22.5 ft/s | 220 lbf | 495 lbf |
| 24 in | 84 in | 61 ft/s | 16.1 ft/s | 431 lbf | 970 lbf |

Rev A assumed a 491 lbf limit load. At Charlotte's real weight:

- The **60 in main lands at about 22.5 ft/s**, faster than the 15 to 20 ft/s most clubs like for a rocket this size.
- The **limit load nearly doubles**, so the 1/4 in quick links, the 1100 lbf swivel and the eyebolts no longer meet the drawing's own factor of 2.

**What to do:** pick a drogue and main from the table (a 24 in drogue brings the opening loads back near Rev A), re-run CHR-R-003 for your measured mass, and upsize every link in the load path until each margin is zero or better. Scaled gore tables for an 84 in main and a 24 in drogue are in [05-recovery/patterns](05-recovery/patterns/). These are estimates, not tests.

## 🔴 Eyebolt size disagrees between CAD and drawings

The CAD model uses **1/4-20** forged eyebolts on the av bay bulkheads and the nose bulkhead. The recovery drawing CHR-R-002 calls for **3/8-16** forged shoulder eyebolts (1300 lbf working load). Follow the drawing, then re-check it against the loads above.

## 🟠 Rev H avionics sheets were drawn for a 4.0 in airframe

The Rev H drawing set (`02-electrical/drawings/J03_Avionics_RevH.pdf`) was laid out before the switch to the 4.5 in PVC mandrel. Its **mechanical** numbers (98 mm bore, 104 mm band OD, 14 in coupler, band hole positions on a 326.7 mm circumference) are for the old 4 in airframe.

**The CAD is the source of truth for every dimension:** 4.5 in (114.3 mm) airframe ID, 4.49 in (114.05 mm) coupler OD, 15 in coupler, 1 in band flush with the 4.60 in OD. Use Rev H for wiring, settings, test procedures, the build order and the pad card.

## 🟠 Review items not yet applied to the CAD

A flag-only safety review of the bay, nose and full rocket listed fixes that I haven't put into the model yet:

- **Av bay:** turn the pull pins to run sideways with O-ring retention, move the sealing putty to the charge side of each wire pass, add positive battery stops.
- **Nose bay:** shoulder screws for the sled, notched battery stops, a larger eyebolt, acorn nuts on exposed threads, confirm the shear-pin hole layout.
- **Full rocket:** tap the shear-pin holes for 2-56 so the pins thread in, use rail-button nuts or backing blocks, an 84 in main (see above), and a Kevlar or Nomex sleeve on the drogue harness near the booster.

## 🟠 Wire-pass sealant

The CAD labels the wire-pass seal as duct-seal putty. Rev H sheet 07 calls for **epoxy putty** so ejection gas never reaches the bay. Use epoxy putty.

## 🟠 Coupler layup method is untested

The 15 in coupler needs a 4.49 in OD, which is smaller than the airframe mandrel. The method in [01-mechanical/composite-layup.md](01-mechanical/composite-layup.md#coupler) (a slit and closed-down PVC sleeve) is a plan, not something I've proven yet. A bought 4.5 in fiberglass coupler is the safe alternative.

## 🟢 DIY electronics are untested on hardware

The telemetry board (B.1), nose tracker (B.2), ground units and Mission Control have been written and simulated but not yet bench tested on real boards. They have **no connection** to the recovery altimeters, so a fault there costs you data, not a parachute. Run every bench test on sheet 15 of Rev H before flight.

## 🟢 Flight recorder (system C) firmware is not in this repo yet

System C (Raspberry Pi Pico + MPU6050 + H3LIS331) is in the CAD, the wiring sheets and the BOM. Its firmware will be added when it's written. The logging rules it must follow are on Rev H sheet 10.

## 🟢 Stability is a hand calculation

The 1.45 caliber margin comes from a Barrowman estimate on the CAD masses. Build your own OpenRocket file with your measured component masses and confirm both pad and burnout stability, and rail exit speed, before flight.
