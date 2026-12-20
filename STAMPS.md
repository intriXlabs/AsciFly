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