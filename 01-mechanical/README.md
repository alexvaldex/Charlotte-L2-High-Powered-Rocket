# 01 Mechanical

<p align="center"><img src="../docs/images/charlotte_exploded.png" width="100%" alt="Charlotte exploded into its three sections"></p>

Everything that holds Charlotte together: the hand-laid fiberglass airframe, the nose cone, the av bay coupler and switch band, and the fin can. All dimensions here come from the CAD model in [`/cad`](../cad/), which is the source of truth.

## Parts list

| Part | Qty | Size | How it's made |
|---|---|---|---|
| Upper airframe (main bay) | 1 | 4.5 in ID x 42 in, 4.60 in OD | Wet layup, 3 plies 10 oz E-glass, on the PVC mandrel |
| Booster airframe (drogue bay + fin can) | 1 | 4.5 in ID x 42 in | Same as above |
| Av bay coupler | 1 | 4.49 in OD x 15 in, 2 mm wall | Layup (see [coupler](composite-layup.md#coupler)) or bought |
| Switch band | 1 | 1 in wide, flush with the 4.60 in OD | Cut from airframe stock, bonded to the coupler center |
| Nose cone | 1 | 450 mm tangent ogive, 4 in shoulder at 4.49 in OD | Wet layup on a male plug, or bought |
| Fins | 3 | 1/8 in black G10, 200 mm root, 100 mm tip, 80 mm span, 100 mm LE sweep | Cut from sheet with the [1:1 template](templates/fin_template_1to1_letter.pdf) |
| Motor mount tube | 1 | 54 mm, 2.26 in OD, 18 in | Bought fiberglass |
| Centering rings | 3 | 1/4 in G10, 4.5 in OD x 2.26 in ID | Hole saw and drill press |
| U-bolt | 1 | 5/16-18, 1 in wide, with plate and nuts | Bought, through the forward ring |
| Rail buttons | 2 | 1515 with #10 screws and backing blocks | Bought |
| Motor retainer | 1 | 54 mm screw-on | Bought |
| Shear pins | 6 | #2-56 x 1/4 in nylon | 3 at the nose, 3 at the booster |
| Rivets | 3 | 3/16 in nylon push rivets | Fix the bay coupler into the upper tube |

## Station map

Measured from the switch band center (z = 0), positive toward the nose. In inches, with mm in brackets.

| Item | From | To |
|---|---|---|
| Nose tip | | +60.2 (1529.5) |
| Nose shoulder starts | +38.5 (977.9) | |
| Upper airframe | +0.5 (12.7) | +42.5 (1079.5) |
| Av bay coupler | -7.5 (-190.5) | +7.5 (190.5) |
| Booster airframe | -42.5 (-1079.5) | -0.5 (-12.7) |
| Forward centering ring + U-bolt | -25.3 (-643.7) | -25.1 (-637.3) |
| Fins (root leading edge to trailing edge) | -33.6 (-854) | -41.5 (-1054) |
| Motor tube aft end (15 mm proud) | -43.1 (-1094.5) | |

## Build guides

1. **[The mandrel rig](mandrel/)**: two 2 ft lengths of 4 in Sch 40 PVC, a printed joint, a threaded rod and a 2x4 stand. Your airframe ID is set by this mandrel's 4.500 in OD.
2. **[Composite layup](composite-layup.md)**: epoxy amounts, ply count, cloth cuts, wet out, peel ply, cure and demold. Covers the airframe, coupler and switch band.
3. **[Fin can](#fin-can)**: below.
4. **Nose cone**: lay up over a male plug, or buy one with a 4.49 in OD shoulder and 450 mm ogive. The nose electronics sled mounts to a G10 plate on the shoulder; see [02-electrical](../02-electrical/).

## Fin can

<p align="center"><img src="../docs/images/fin_can.png" width="80%" alt="Fin can: motor tube, three centering rings, through-the-wall fins and U-bolt"></p>

1. **Slot the booster.** Cut three fin slots at 120 deg, 1/8 in wide plus a little clearance, from 1 in forward of the aft end to 200 mm forward of that. Line one slot 60 deg off the rail-button line.
2. **Fit the rings.** The aft ring sits flush with the airframe end. The middle ring sits just forward of the fin tabs. The forward ring sits at the top of the 18 in motor tube and carries the U-bolt. Bolt the U-bolt through the forward ring before the motor tube goes in.
3. **Dry fit everything.** Motor tube through all three rings, fins through the slots down to the motor tube. Check fin alignment with a fin jig or a printed guide.
4. **Bond.** Glue the forward ring first, then the middle ring, then tack the fins to the motor tube through the slots. Make internal fillets through the aft end before the aft ring goes on, then bond the aft ring.
5. **External fillets.** Thickened epoxy, both sides of each fin.
6. **Rail buttons.** Two 1515 buttons on #10 screws with backing blocks: one at about 11.8 in (300 mm) aft of the band and one near the aft end at about 41 in (1040 mm).
7. **Retainer.** The motor tube stands 15 mm proud of the airframe for the screw-on retainer body. Bond it with high-temperature epoxy.

## CAD

- Full rocket: [`/cad/Charlotte_full_rocket.step`](../cad/Charlotte_full_rocket.step)
- Fin, sled, bulkhead, rings and nose plate as single parts: [`/cad/parts`](../cad/parts/)
- Fin template, 1:1 on US Letter: [`templates/fin_template_1to1_letter.pdf`](templates/fin_template_1to1_letter.pdf). Print at 100% and check the 100 mm scale bar.

## Open items

See [KNOWN_ISSUES.md](../KNOWN_ISSUES.md): the coupler layup method is untested, the shear-pin holes should be tapped for 2-56, and the rail buttons should get nuts or backing blocks.
