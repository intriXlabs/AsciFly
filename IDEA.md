## Why i making it?
i rarely find something enjoyable and good to watch, whne i was playing minecraft and gets to use firefly bush.
i found it masmerizing and my eyes kinda shine at that the beauty it holding.

later i thought to create this lib, because terminal itself is kind of dull and existing simulaion screens are feels boring to me.

## so what is idea of mine?
using scaling utf characters to simulate firefly bush in terminal, and make it look square.

so i chose these
```
⬝ ⬞ ▪ ◾ ◼ ■
```

about 6 chracters, big ones simulate the frontal flies and small ones simulate the flies in the back.
it's basic prespective technique, do get used in 2D and 3D prespective drawing.

## what i think about firefly?
a firefly is a entity has two features
- it can fly
- it can gloww

in 2D canvas it just become a pixel and this pixel can move
- upward
- downward
- leftward
- rightward

but right and left are random means binary type either it does or not and if it does then it follows up
- instant movement then gradually slow down to stop
- sometimes cancels out the movement and goes back to the original position

while flying behiviour is random, it can go both up and down.. but flying has a property
- fly is gradual and almost constant at night

so alogrithm for firefly is like this
- left to right and right to left is a non random continious distribution
- flying up and down is a non continuous instantanous distribution more like sleep for few iterations and then rand()

## idea about color?
fireflies have colors but it is easer to understand when you see something
colors lights are in few colours: white, yelllow, green, violet, reddish-pink, cyanish, bright blue and few more like ah there's many.

**my notes for you: fire flies have their own coluor but in nature they produce almost every color arround them like leaf, floer, bamboo, etc so colors can be almost anything according to environment but i not simulating it so they going to have natural firefly colors from acid they had inside them**

then they all become a pattern

i chosing wite as origin color later colors move from 

white -> target || then target -> white || this will produce a gradient effect and it will be more realistic than static colors.

i chosing this pallete for firefly colors
```
white - yellow
white - green
white - violet
white - reddish-pink
white - cyanish
white - bright blue
```

## reality
i hated the gradient chracters i chosen so i changed them to these
```
    std::string flyTypes[17] = {
        "˙",
        "･",
        "·",
        "‧",
        "⸱",
        "∙",
        "⋅",
        "⦁",
        "•",
        "﹒",
        "ᐧ",
        "・",
        "ׄ",
        "֯",
        "ּ",
        "ٜ",
        "۠"
    };
```