<p align="center">
  <img src="docs/images/charlotte_hero_dark.png" alt="Charlotte, a 4.5 inch fiberglass Level 2 rocket" width="100%">
</p>

<h1 align="center">Charlotte - L2 High Powered Rocket</h1>

<p align="center">
  <b>A 4.5 in fiberglass, dual-deploy, live-telemetry Level 2 rocket that you build yourself, from the mandrel up.</b><br>
  Hand-laid airframe. Two of everything that matters. Your own GPS trackers and ground station. Fully open source.
</p>

<p align="center">
  <img alt="status" src="https://img.shields.io/badge/status-in%20build-orange">
  <img alt="motor" src="https://img.shields.io/badge/motor-AeroTech%20J460T-blue">
  <img alt="diameter" src="https://img.shields.io/badge/airframe-4.5%20in%20ID%20fiberglass-lightgrey">
  <img alt="recovery" src="https://img.shields.io/badge/recovery-dual%20deploy%2C%20redundant-green">
  <img alt="license" src="https://img.shields.io/badge/license-CC%20BY--SA%204.0%20%2B%20MIT-informational">
</p>

---

## What is Charlotte?

Charlotte is the rocket I'm using for my **NAR / Tripoli Level 2 certification**, and then flying three times on J motors before I go for Level 3. Almost all of it is made by hand:

- **The airframe is mine.** I wet lay up 10 oz E-glass on two lengths of 4 in PVC pipe, turned on a stand built from one 2x4. No kit tubes.
- **The recovery is mine.** The main, the drogue and the harnesses are sewn from drawings in this repo.
- **The tracking is mine.** Two LoRa GPS trackers, a telemetry board with a barometer and a flight log, two handheld ground units, and a browser-based Mission Control. No subscriptions, no proprietary receivers.
- **The parts that fire the charges are commercial.** Two Missile Works altimeters, each with its own battery, pull pin and e-matches. The DIY electronics only watch and track; they never touch recovery.

Everything you need to build your own is in this repo: CAD, drawings, bills of materials, firmware, the ground software and step-by-step build guides for each subsystem.

<p align="center">
  <img src="docs/images/charlotte_cutaway_labeled.png" alt="Charlotte cutaway with labels" width="100%">
</p>

## At a glance

| | |
|---|---|
| Length | 102.7 in (2.61 m) nose tip to tail |
| Airframe | 4.5 in ID / 4.60 in OD fiberglass, two 42 in tubes, 3 plies of 10 oz E-glass |
| Nose cone | 450 mm (17.7 in) tangent ogive, fiberglass, 4 in shoulder |
| Fins | 3x 1/8 in black G10, through the wall: 200 mm root, 100 mm tip, 80 mm span |
| Motor mount | 54 mm, 18 in long, three 1/4 in G10 centering rings, screw-on retainer |
| Motor | AeroTech J460T reload in an RMS-54/852 case |
| Liftoff mass | 18.6 lb (8.43 kg) with the motor, from the CAD model |
| Thrust to weight | about 5.6 : 1 (J460T average thrust 460 N) |
| Stability | about 1.45 calibers on the pad (hand calculation, confirm in OpenRocket) |
| Recovery | Dual deploy: drogue at apogee, main at 600 ft (backup 500 ft) |
| Avionics | 5 independent power systems: 2 recovery altimeters, telemetry, nose GPS tracker, motion recorder |
| Telemetry | 915 MHz LoRa, two channels, live to a Mac running Mission Control |

> Numbers come from the CAD model and hand calculations. Nothing here has flown yet. Build it, weigh it, sim it with your own measured masses, and let your RSO and certification team have the final word.

## Pick your subsystem

| | Subsystem | What's inside |
|---|---|---|
| <img src="docs/images/fin_can.png" width="220"> | **[01 Mechanical](01-mechanical/)** | Airframe layup, the PVC mandrel rig, nose cone, couplers, fin can, fin template, CAD and STEP files |
| <img src="docs/images/avbay_sled_face_a.png" width="220"> | **[02 Electrical](02-electrical/)** | The two-sided av bay, pull-pin arming, wiring, the full Rev H drawing set and BOM |
| <img src="docs/images/mission_control_dark.png" width="220"> | **[03 Software](03-software/)** | Telemetry, tracker and ground station firmware for the Heltec V4, plus Mission Control |
| <img src="docs/images/charlotte_side.png" width="220"> | **[04 Propulsion](04-propulsion/)** | Motor choice, motor mount, retention, thrust to weight and simulation notes |
| <img src="docs/images/charlotte_exploded_cutaway.png" width="220"> | **[05 Recovery](05-recovery/)** | Sew-your-own main and drogue, harness, ejection charges, ground testing and the load analysis |

## The build, in order

1. **Read [SAFETY.md](SAFETY.md) and [KNOWN_ISSUES.md](KNOWN_ISSUES.md).** Some items are still open. Know them before you buy anything.
2. **Build the mandrel rig** ([01-mechanical/mandrel](01-mechanical/mandrel/)). One afternoon, about $25 of hardware.
3. **Lay up the two airframe tubes**, then the coupler and switch band ([composite guide](01-mechanical/composite-layup.md)).
4. **Build the fin can**: motor tube, centering rings, U-bolt, fins, fillets ([01-mechanical](01-mechanical/#fin-can)).
5. **Build the av bay** in the order in the Rev H build guide: structure, sled, pull pins, wiring, bulkhead outputs ([02-electrical](02-electrical/)).
6. **Flash and bench test** the trackers, telemetry and ground units ([03-software](03-software/)).
7. **Sew the recovery system** and proof load it ([05-recovery](05-recovery/)).
8. **Weigh everything, update the sim**, check stability and rail exit speed ([04-propulsion](04-propulsion/)).
9. **Ground test the charges** with a mentor or RSO.
10. **Fly.** Pad card is sheet 26 of the Rev H drawing set.

## See it exploded

<p align="center">
  <img src="docs/images/charlotte_exploded.png" alt="Charlotte exploded into nose, upper airframe with av bay, and booster" width="100%">
</p>

Charlotte breaks into three sections at two separation points: the **nose** comes off the upper airframe at main deploy, and the **booster** comes off the av bay at apogee. The av bay coupler is riveted into the upper airframe, so the upper tube and the bay come down together.

## Repo map

```
.
├── 01-mechanical/       airframe, nose, couplers, fin can, mandrel rig, fin template
├── 02-electrical/       av bay, arming, wiring, Rev H drawings and BOM
├── 03-software/         Heltec V4 firmware and Mission Control
├── 04-propulsion/       motor, mount, retention, sim notes
├── 05-recovery/         parachutes, harness, charges, loads
├── cad/                 full-rocket STEP, part STEPs, CAD source
├── docs/                images, drawing previews, video series plan
├── archive/             superseded drawing sets, kept for history
├── SAFETY.md
├── KNOWN_ISSUES.md
└── LICENSE.md
```

## Follow the build

I'm breaking this down in a video series, one subsystem at a time. The episode plan is in [docs/VIDEO_SERIES.md](docs/VIDEO_SERIES.md). If you build one, open an issue with photos. I want to see it.

## License

Hardware, drawings and docs: **CC BY-SA 4.0**. Firmware and software: **MIT**. See [LICENSE.md](LICENSE.md).

## Disclaimer

High power rocketry can seriously injure people. This is a hobby design that has not flown. It is shared as-is, with no warranty. You are responsible for your own build, your certification, your local laws and following the NAR or Tripoli safety code and your RSO. Have someone qualified review your rocket before it flies.

---

<p align="center">Built by Alejandro Valdez / Valdex Rocketry, Orlando, FL</p>
