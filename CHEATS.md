Fuel cheats
===========

Road Fighter has two fuel cheats. You turn them on with command-line arguments:

    Roadfighter.exe [level] [--slow-fuel[=N]] [--extra-fuel[=N]]

They solve the same problem (running out of fuel) in two different ways, so one
of them is usually enough.

| Argument           | What it changes                    | N       | Without `=N` |
|--------------------|------------------------------------|---------|--------------|
| `--slow-fuel=N`    | fuel drains N times slower         | 1 to 10 | 2            |
| `--extra-fuel=N`   | N times as many hearts on the road | 1 to 4  | 2            |

`N=1` is the normal game. A value outside the range is set to the nearest limit.
Both cheats work in 1 and 2 player games and stay on until you close the game.

`--slow-fuel`
-------------

The game runs in cycles, about 37 per second. Normally every cycle costs 1 unit of
fuel, no matter how fast you drive (only the countdown at the start and the seconds after
a crash are free). With `--slow-fuel=3` only every third cycle does.

It does not change:

 * the size of the tank, or the 95% you start each level with
 * the fuel you get from a heart
 * the fuel you lose in a crash

`--extra-fuel`
--------------

Hearts normally appear at fixed places in the row of cars that comes towards you.
With `--extra-fuel=3` every normal heart is followed by 2 extra ones, each right
behind one of the next cars (never behind a truck).

It does not change how fast the fuel drains, or how much a heart gives. You still have
to pick the hearts up. Each one also gives bonus points, so your score will be higher.

The numbers per game type
-------------------------

|                                     | Game A | Game B | Game C |
|-------------------------------------|--------|--------|--------|
| Full tank                           | 2500   | 1800   | 1300   |
| Start of a level (95%)              | 2375   | 1710   | 1235   |
| One heart                           | +400   | +300   | +275   |
| One crash (if there is enough fuel) | -225   | -150   | -75    |
| Driving time on the starting fuel   | 64 s   | 46 s   | 33 s   |

At full speed and without crashes, a level takes about 2600 to 3400 cycles (70 to 92
seconds). In the normal game you therefore need hearts to reach the finish.

Which one to use
----------------

`--slow-fuel` decides whether you need hearts at all. This is how far the starting fuel
takes you, in cycles:

| Argument                | Game A | Game B | Game C |
|-------------------------|--------|--------|--------|
| (none)                  | 2375   | 1710   | 1235   |
| `--slow-fuel=2`         | 4750   | 3420   | 2470   |
| `--slow-fuel=3`         | 7125   | 5130   | 3705   |

Anything above 3400 is enough for a whole level without a single heart. That is why
`--slow-fuel=3 --extra-fuel=2` is more than you need: with `--slow-fuel=3` the
starting fuel already lasts the whole level, and the extra hearts only keep the tank full.

 * A bit easier, but you still have to work for it: `--extra-fuel=2`
 * Hardly any fuel worries: `--slow-fuel=2` (Game A and B) or `--slow-fuel=3` (Game C)
 * Many hearts and a high score: `--extra-fuel=4`
