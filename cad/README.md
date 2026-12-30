# CAD

<p align="center"><img src="../docs/images/charlotte_cutaway_labeled.png" width="100%" alt="Charlotte cutaway"></p>

| File | What |
|---|---|
| [`Charlotte_full_rocket.step`](Charlotte_full_rocket.step) | The whole rocket, every part in place: airframe, nose, av bay with both sleds and all electronics, fin can, motor, recovery packs and hardware. Units: mm. Z is the rocket axis with the nose toward +Z; z = 0 is the switch band center. |
| [`parts/fin.step`](parts/fin.step) | One fin with its through-the-wall tab |
| [`parts/bay_sled.step`](parts/bay_sled.step) | Av bay sled, 280 x 70 mm, 1/8 in G10, with every mounting hole |
| [`parts/bay_bulkhead_fwd.step`](parts/bay_bulkhead_fwd.step) | Av bay bulkhead with doubler, rod, eyebolt, terminal-strip and wire-pass holes |
| [`parts/ring_fwd.step`](parts/ring_fwd.step), [`ring_mid`](parts/ring_mid.step), [`ring_aft`](parts/ring_aft.step) | The three 1/4 in G10 centering rings |
| [`parts/nose_av_sled.step`](parts/nose_av_sled.step), [`nose_av_nose_plate.step`](parts/nose_av_nose_plate.step) | Nose bay sled and nose plate |
| [`source/`](source/) | The parametric source the STEP files were exported from (text `.part` and `.asm` files). `main.asm.txt` is the full rocket; `bay.asm.txt` and `nose_av.asm.txt` are the two avionics bays. |

The STEP opens in Fusion, SolidWorks, Onshape, FreeCAD and most other CAD programs. Electronics are modeled at their real outline and mounting holes, not as manufacturer models.

## Measure your own build

Wall thicknesses, fillet sizes and the nose shape assume a typical hand layup. Measure your parts and update the model before you drill anything that has to line up, such as shear pins, rivets, the band holes and the rail buttons.
