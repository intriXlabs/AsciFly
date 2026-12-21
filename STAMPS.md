## 16 dec 2026
pull request - added new features and improved performance.
pull request by: [aaronsb](https://github.com/aaronsb)

change in main std::string regarding glyphs, change as recorded
```
    const char* randomFlyGlyph() {
        // Each dot must occupy one cell so it cannot recolor a neighboring bush shade.
        static constexpr const char* dots[] = {"･", "⸱", "∙", "⋅", "⦁", "ᐧ"};
        return dots[dist() % (sizeof(dots) / sizeof(dots[0]))];
    }
```

other changes introduced as methods:
backgroundAt()
updateGlow()
and other methods such as changeGlow()

## 16 dec 2026
changeType: directly into asciFly.cpp, main repository [original]
another change - directly into asciFly.cpp
fixed: fireflies.resize(totalFireflies);
to maintain the size of the vector when changing totalFireflies, so that it doesn't keep growing indefinitely.

updated readme and gifs

## 16 dec 2026 2nd update
added windows terminal support, now it should work on windows as well. but still needs testing.

## 20 december 2026
added bash mode and install.sh for proper installation of the shell version. now you can run it directly from terminal by typing ascifly.

also added windows install.bat for windows users, now you can run it directly from cmd or powershell by typing ascifly.     

## 21 december 2026
- fixed the bugs
- added OPSDATA
- fixed cli application {

    before it having usleep() which was linux/mac only, and caused the issues
    now windows using native sleep() and linux/mac using usleep() for proper sleep timing.
    os handling is done.

}

- introduced two new parameters for the cli application:
{
    -c=COUNT : is to set count of fireflies, default is 100
    -f=FPS : is to set the fps, default is 24

    // max fireflies is 32766, and max fps is unlimited (adjust accordingly to terminal), if you set more than that it will throw an error and exit.
}