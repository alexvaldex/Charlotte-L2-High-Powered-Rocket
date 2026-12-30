# 05 Recovery

<p align="center"><img src="../docs/images/charlotte_exploded_cutaway.png" width="100%" alt="Exploded cutaway: drogue in the booster, main in the upper airframe"></p>

Dual deploy with **home-sewn parachutes**. The drogue comes out of the booster at apogee and brings the rocket down fast and stable. The main comes out of the upper airframe near the ground and lands it soft. Two altimeters fire every event, each with its own charges ([02-electrical](../02-electrical/#recovery-outputs)).

> 🔴 **Read this first.** The recovery drawings (Rev A) were sized for a 10 lb rocket. Charlotte weighs about 17.7 lb after burnout, so the 60 in main lands faster than most clubs like and the opening loads go up. The numbers and the fix are in [KNOWN_ISSUES.md](../KNOWN_ISSUES.md#-recovery-hardware-was-sized-for-a-10-lb-rocket). Choose your canopies from that table before you sew.

## Sequence

| Event | Primary (A.1 RRC2L) | Backup (A.2 RRC2+) | What separates |
|---|---|---|---|
| Drogue | At apogee | Apogee + 1 s | Booster off the av bay: 3x #2-56 nylon shear pins |
| Main | 600 ft AGL | 500 ft AGL | Nose off the upper airframe: 3x #2-56 nylon shear pins |

The av bay is riveted into the upper airframe, so under the main the stack hangs as **nose / main / upper airframe + bay / drogue harness / booster**. The drogue harness carries the booster under the main too.

## Canopies

| | Main | Drogue |
|---|---|---|
| Rev A size | 60 in, 12 gores, 12 in vent | 18 in, 8 gores |
| Option for Charlotte's real weight | **84 in**, 12 gores, 16.8 in vent | **24 in**, 8 gores |
| Gore table | [60 in](patterns/main_60in_12gore.csv) · [84 in, scaled](patterns/main_84in_12gore_scaled.csv) | [18 in](patterns/drogue_18in_8gore.csv) · [24 in, scaled](patterns/drogue_24in_8gore_scaled.csv) |
| Suspension lines | 6 continuous cords, handbag rigged, 12 lines at 69 in (60 in) or 96.6 in (84 in) | 4 cords, 8 lines at 20.7 in (18 in) or 27.6 in (24 in) |
| Landing / descent at 17.7 lb | 22.5 ft/s (60 in) · 16.1 ft/s (84 in) | 81 ft/s (18 in) · 61 ft/s (24 in) |

The scaled tables keep the Rev A shape and multiply every length by the size ratio. [`scale_gores.py`](patterns/scale_gores.py) makes a table for any other diameter.

### Materials (from CHR-R-001 and 002)

- **Canopy:** 1.1 oz/yd² calendered nylon ripstop. Hot-knife every cut edge.
- **Lines:** Type III 550 cord.
- **Thread:** V-69 bonded nylon.
- **Binding:** 1/2 in nylon grosgrain on the vent and hem.
- **Harness:** 5/8 in tubular nylon (2250 lbf min), with a Nomex or Kevlar sleeve where it meets the booster.
- **Hardware:** stainless ball-bearing swivels and screw-gate quick links. Size them to your recalculated loads.
- **Protection:** a Nomex blanket for each canopy.

### Sewing the canopy

1. **Cut the gores.** Cut 12 main gores (8 drogue) from the table, with the gore centerline on the warp. Add 0.50 in seam allowance each side and 0.75 in at the hem.
2. **Seam.** Join gores with flat-felled seams, 2 rows, 8 to 10 stitches per inch.
3. **Bind.** Bind the vent and hem with grosgrain, 2 rows. Add a 6 in tape patch over each radial seam at the hem.
4. **Rig.** Rig handbag style: each cord runs from one hem point to the opposite hem point through the confluence quick link.
5. **Attach lines.** Per detail A on CHR-R-001: 3 rows, 8 stitches per inch, backtacked. Heat-seal every cord end.
6. **Equalize.** Equalize all lines on a jig to plus or minus 0.25 in before the final stitching.
7. **Proof load.** Proof load each line joint to 50 lbf for 30 s. No stitch pull-through.

## Harness

- **Length:** at least 3x the rocket length so separated sections can't collide. For Charlotte's 8.6 ft, that's **about 26 ft per harness**, which is what the CAD uses. Rev A's 16 ft was for the shorter 10 lb design.
- **End loops:** box-X stitched, V-69 doubled, 3 in inside loop (CHR-R-002 detail B). Chute loop per detail C.
- **Anchors:**
  - drogue harness: av bay aft eyebolt to the booster U-bolt on the forward centering ring
  - main harness: av bay forward eyebolt to the nose eyebolt
- **Proof load:** every sewn loop at body weight for 30 s. Resew any pulled stitch.

## Ejection charges

Starting estimates for **FFFFg black powder**, using the common rule of grams = 0.006 x D² x L with D and L in inches (about 15 psi):

| Bay | Free length (CAD) | Primary starting estimate | Backup |
|---|---|---|---|
| Main (forward bulkhead to nose shoulder) | about 30.8 in | about 3.7 g | larger, per your certification team's preferred margin (commonly 25 to 50%) |
| Drogue (aft bulkhead to forward ring) | about 17.4 in | about 2.1 g | same |

**Ground testing decides the real numbers, not this table.** Fire each charge alone, primary then backup, under a mentor or RSO, with the parachutes and harness packed as they'll fly and the shear pins in. You want a clean, firm separation that pulls the parachute fully out, not just a pop. Record the grams and a video ID for each charge on Rev H sheet 15.

## Structural margins

Sheet CHR-R-003 works the load path for every link: canopy fabric, lines, line joints, quick links, swivels, harness and eyebolts. It uses a factor of safety of 2.0 and needs every margin at zero or better. **Re-run it for your real mass and chosen canopies** before you buy hardware; at 17.7 lb the Rev A links fall below their own target. The table and options are in [KNOWN_ISSUES.md](../KNOWN_ISSUES.md).

## Files

| File | What |
|---|---|
| [`drawings/Charlotte_Recovery_CHR-R_RevA.pdf`](drawings/Charlotte_Recovery_CHR-R_RevA.pdf) | CHR-R-001 main parachute, CHR-R-002 harness and drogue, CHR-R-003 structural margins |
| [`patterns/`](patterns/) | Gore tables as CSV and the scaling script |

<details>
<summary><b>Preview the recovery drawings</b></summary>

<img src="../docs/drawings/recovery_CHR-R-001.png" width="100%">
<img src="../docs/drawings/recovery_CHR-R-002.png" width="100%">
<img src="../docs/drawings/recovery_CHR-R-003.png" width="100%">

</details>
