## struct and classification
each firefly is self contained struct

class is a engine, giving each fly a very random distribution and behiviours and deciding fly's color from existing set of pallete

## my decision about pallete is in idea
read it from there

## colors are here in hexCode and respective rgb values
| name | hexCode | rgb |
|---|---|---|
| white | #FFFFFF | 255, 255, 255 |
| yellow | #FFFF00 | 255, 255, 0 |
| green | #00FF00 | 0, 255, 0 |
| violet | #ba71ff | 138, 43, 226 |
| reddish pink | #ff14e0 | 255, 20, 147 |
| cyanish | #00FFFF | 0, 255, 255 |
| bright blue | #00BFFF | 0, 191, 255 |

## observe the comments from code
i keeping architecture of dev notes honestly

## NOTE
all fireflies gets simulated by class so not any single firefly can be accessed directly, only class can access them and class is responsible for behiviours.

but colors are interchangable except the limits
- colors can be interchanged but not more than 7 colors, because i have only 7 colors in pallete.

## terminal update handeling
easy but hard at same time
- either i kill flies out of terminal
- or i update terminal size and teleport flies into new terminal size regarding positon.

i chosed 2nd one

update: i quit that, i want to keep it simple so i am not updating terminal size during simulation. but good thing.. flies go out of terminal and come back in new terminal size, so it is not a problem, but look even better at some places.

## dev notes
dist() is here using rand() later it can be used for different distribution, but for now it is uniform distribution.
each algorithm is in method cleanly
position()
blink()
color()
etc

all are saperate so behviours can be changed easily.

## failed stuff
behivior failed here - flies works differently like i using this one now

```
Natural model: fireflies drift slowly in all four directions with tiny random nudges, vertical bobbing, and horizontal wandering — no rigid impulse/decay, no timer fields, no dead speeds. Four fields become real velocities, each nudged by dist():
```