# Composite layup

How Charlotte's fiberglass parts are made: a wet layup of 10 oz E-glass and thin laminating epoxy, rolled onto a turning mandrel.

<p align="center"><img src="../docs/images/mandrel_rig.png" width="90%" alt="The mandrel rig"></p>

## Materials

| Item | Used here | Notes |
|---|---|---|
| Fiberglass cloth | 10 oz/yd² E-glass, 50 in wide, plain weave | About 6 yd covers both airframes, the coupler, band and spares |
| Epoxy | US Composites 635 thin resin + 556 slow hardener | **2:1 by volume.** Slow hardener gives the most working time |
| Peel ply | Nylon peel ply, about 46 x 16 in per tube | Leaves a surface ready for paint or bonding |
| Mold release | Clear packing tape plus paste wax | On the mandrel only |
| Tools | Marked mixing cups, stir sticks, 2 chip brushes, plastic squeegee, shallow tray, scissors, nitrile gloves, eye protection, fan for ventilation | Lay everything out before you mix |

Measure the epoxy **by volume** in marked cups. The 2:1 ratio is a volume ratio, not a weight ratio. If your hardener bottle says something different, the bottle wins.

## Airframe tube: 3 plies on the 4.5 in mandrel

**Cloth:** one piece, **44 in along the tube x 44 in around**. That's three wraps of a 4.5 in tube plus about 1.5 in of overlap. Cut 44 in off the roll and trim the 50 in width down to 44 in. Keep the leftover 6 in strip for fin fillets.

**Epoxy:** about **12 oz resin + 6 oz hardener** in total, mixed as **three batches of 4 oz resin + 2 oz hardener**:
- the cloth weighs about 15 oz, and a good hand layup carries about the same weight of epoxy as cloth
- about 25% extra covers what stays in cups, brushes and the squeegee

| Batch | Job |
|---|---|
| 1 | Wet the mandrel, start the wrap, ply 1 |
| 2 | Plies 2 and 3 |
| 3 | Only if needed, for dry spots on the outer ply |

### Steps

1. **Prep the mandrel.** Smooth packing tape, no wrinkles, then 3 coats of paste wax, buffed between coats.
2. **Mix batch 1.** Resin first, then hardener. Stir slowly for 2 minutes, scraping sides and bottom. Pour into a second cup and stir 1 more minute, which catches unmixed epoxy stuck to the first cup. Pour into a shallow tray: spread thin, it stays workable much longer than in a cup.
3. **Wet the mandrel.** A thin brushed coat over the full 44 in.
4. **Start the wrap.** Lay the leading edge straight along the tube and press it into the wet epoxy. Crank slowly, brushing epoxy onto the cloth as it rolls on. Keep light tension, no wrinkles.
5. **Wet out each ply.** The cloth turns clear when it's fully wet. White patches are dry spots. Squeegee from the middle out to push out air and extra epoxy. Shiny but not dripping.
6. **Batch 2** for plies 2 and 3. Lay the final edge flat and squeegee it down.
7. **Peel ply.** Wrap it on and squeegee firmly.
8. **Turn it while it gels.** A quarter turn every 10 to 15 minutes for the first 2 hours, so epoxy doesn't run to the bottom.
9. **Cure at least 24 hours.** Longer if the room is under 80 F. Then pull the peel ply, take off one end cap, twist the tube off, and pull the tape out of the inside.
10. **Trim and check.** Cut to 42 in square with a tubing cutter jig or a fine blade. Measure the wall: the CAD assumes about 1.25 mm (0.05 in) for 3 plies. Update the CAD and your sim with your real wall and mass.

**Tip:** lay up the second tube's full 44 in, cut it to 42 in, and you have enough left for the 1 in switch band.

## Coupler

The 15 in av bay coupler must slide inside the airframe: **4.49 in (114.05 mm) OD, about 2 mm wall.**

- **Easiest:** buy a 4.5 in ID fiberglass coupler and sand to a slip fit.
- **DIY:** Rev H calls for a printed PETG coupler mandrel. For the 4.5 in airframe it needs an OD of about **110.0 mm** so that a 2 mm wall lands on 114.05 mm. Lay up 5 plies of 10 oz with the same steps as above, then sand to a slip fit in both tubes. **This method is untested.** Check fit on a short sample first.

## Switch band

Cut a 1 in ring from airframe stock. Bond it to the center of the coupler (7 in of coupler each side) with slow epoxy so it sits flush with the 4.60 in OD between the two airframe halves. Draw a witness line along band and coupler: this is 0 deg and matches the rail-button line.

## Nose cone

Lay up 3 plies of 10 oz over a male plug of the 450 mm tangent ogive, or buy a 4.6 in fiberglass ogive with a 4.49 in OD shoulder. Fiberglass passes 915 MHz radio, which is why the GPS tracker lives in the nose.

## Safety

- Gloves and eye protection for epoxy. Wash skin with soap and water, not acetone.
- **Never leave mixed epoxy in a deep cup.** It heats itself and can smoke. Spread leftovers thin on cardboard to cure before you throw them out.
- Respirator and a vacuum for sanding cured glass.
- PLA end caps on the mandrel soften around 55 C: no heat post-cure while the tube is on the mandrel.
