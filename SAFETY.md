# Safety

Charlotte is a Level 2 high power rocket. It flies on a J motor, carries black powder ejection charges and weighs about 18.6 lb at liftoff. Treat every part of this project with respect.

## Before you build

- **Certification.** Flying a J motor needs a current NAR or Tripoli Level 2 certification, or a Level 2 certification attempt run under your organization's rules. Talk to your local club and your certification team before you buy parts.
- **Safety code.** Follow the [NAR High Power Rocket Safety Code](https://www.nar.org/safety-information/high-power-rocket-safety-code/) or the [Tripoli Safety Code](https://www.tripoli.org/safetycode). The RSO at your launch has the final say.
- **Local rules.** Launches need a sanctioned launch, an FAA waiver for the site and compliance with local, state and federal law on motors and energetics.

## In the shop

- **Composites.** Wear nitrile gloves, eye protection and a respirator when sanding cured glass. Mix epoxy in a ventilated space. Mixed epoxy left in a deep cup heats itself and can smoke; spread leftovers thin before you throw them out.
- **Black powder and e-matches.** Store them away from the electronics bench. Never connect an e-match to a powered altimeter on the bench. Use test lamps (sheet 15 and 26 of the Rev H set) until the ground test.
- **LiPo cells.** Every pack in this build is a protected 1S cell. Meter the JST polarity before plugging into any board, because JST-PH polarity is not standard between vendors. Charge on a non-flammable surface.

## At the field

- **Arming.** Both recovery altimeters stay off until the rocket is vertical on the rail. Each is armed by pulling its own pin (PP1, then PP2). Keep the Remove Before Flight flags on until then.
- **Misfire.** Wait out the RSO's time, reinsert PP2 then PP1, confirm silence, then lower the rocket.
- **Recovery.** Reinsert both pins before you touch the av bay after landing. An unfired charge may still be live.
- **Ground tests.** Fire each charge alone, primary then backup, under a mentor or RSO, before any flight.

## What this repo is and isn't

- It is a hobby design shared as-is. **It has not flown.** Some review items are still open: see [KNOWN_ISSUES.md](KNOWN_ISSUES.md).
- The DIY electronics (telemetry, trackers, motion recorder, ground station) are **untested on hardware** and have **no connection to recovery**. Only the two commercial altimeters fire charges.
- Numbers in this repo are estimates from CAD and hand calculations. Your build will weigh and perform differently. Weigh it, simulate it, ground test it.
- Have someone qualified, such as your certification team or an experienced club member, review your rocket before it flies.
