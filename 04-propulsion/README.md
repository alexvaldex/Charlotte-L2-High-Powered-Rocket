# 04 Propulsion

<p align="center"><img src="../docs/images/fin_can.png" width="80%" alt="Fin can with 54 mm motor mount, retainer and U-bolt"></p>

Charlotte is built around a **54 mm motor mount** and certifies on an **AeroTech J460T** reload in an **RMS-54/852** case.

## Motor

| | AeroTech J460T |
|---|---|
| Class | J, reloadable, Blue Thunder propellant |
| Case | RMS-54/852 |
| Diameter x length | 54 mm x 230 mm |
| Total impulse | 805.5 Ns |
| Average thrust | 460 N |
| Burn time | about 1.8 s |
| Loaded mass | about 789 g (415 g propellant) |
| Delays | Adjustable, 6 to 14 s |

Certified data from [ThrustCurve.org: AeroTech J460T](https://www.thrustcurve.org/motors/AeroTech/J460T). Download the sim file there for OpenRocket.

**Ejection is electronic only.** Remove the motor's ejection charge (recovery drawing CHR-R-002, note 7). Both altimeters fire the separation charges. Agree the motor setup with your certification team before the flight.

## Motor mount

| Part | Spec |
|---|---|
| Motor tube | 54 mm fiberglass, 2.26 in OD, **18 in**: fits the 54/852 case and longer 54 mm cases later |
| Centering rings | 3x 1/4 in G10, 4.5 in OD x 2.26 in ID: aft (flush with the airframe end), middle (just forward of the fin tabs), forward (top of the motor tube) |
| Fins | Tabs run through the wall down to the motor tube, with internal and external fillets |
| Retention | 54 mm screw-on retainer. The motor tube stands 15 mm proud of the airframe for the retainer body |
| Drogue anchor | 5/16-18 U-bolt through the forward ring, with a backing plate and nuts |

## Performance estimates

| | Estimate | How |
|---|---|---|
| Liftoff mass | 18.6 lb (8.43 kg) | CAD model, every part weighed by material |
| Thrust to weight | about 5.6 : 1 | 460 N against 82.7 N |
| Rail exit speed | about 48 ft/s on an 8 ft rail, 54 ft/s on 10 ft, 59 ft/s on 12 ft | Average thrust, no friction or drag |
| Apogee | roughly 1,150 to 1,200 ft | 1D point mass, Cd 0.45 to 0.55, flat thrust, sea level |
| Max speed | about 260 ft/s (Mach 0.23) | Same |
| Stability | about 1.45 calibers on the pad | Barrowman estimate on CAD masses |

Charlotte is heavy for a J. That makes for a low, slow certification flight, and it also means:

- **Use a 10 ft rail or longer.** 8 ft is marginal on the rough numbers. Confirm rail exit speed in your sim against your club's minimum.
- **Mind the main deploy height.** With apogee near 1,200 ft and the main at 600 ft (backup 500 ft), the drogue phase is short. That's fine, but check it in your sim.
- **A bigger 54 mm motor**, for example a J800T in a longer 54 mm case, gives a higher flight once you're certified. Re-check stability, rail exit and recovery loads for any new motor.

These are rough hand estimates. **Build your own OpenRocket file** with your measured component masses and confirm stability at liftoff and burnout, rail exit speed, apogee and descent rates before you fly.

## Simulation checklist

- [ ] Measured mass of every section entered, including the av bay, nose avionics, recovery and the loaded motor
- [ ] Measured airframe OD and wall from your layup
- [ ] Fin shape from the [template](../01-mechanical/templates/fin_template_1to1_letter.pdf): root 200 mm, tip 100 mm, span 80 mm, sweep 100 mm, 1/8 in
- [ ] Stability at least 1 caliber at liftoff, checked again at burnout
- [ ] Rail exit speed meets your club's minimum
- [ ] Descent rates match [05-recovery](../05-recovery/) for your real weight
- [ ] Mach delay set on both altimeters if the sim calls for one
