// basic libs i taking
#include <iostream>
#include <string>
#include <vector>

#if defined(_WIN32) || defined(_WIN64)
#include <windows.h>

#elif defined(__linux__) || defined(__unix__) || defined(__APPLE__)
#include <unistd.h>
#include <sys/ioctl.h>

#else
#error "Unsupported platform"
#endif

#include <cstdlib>   // rand(), srand()
#include <ctime>     // time()
#include <cmath>     // std::sqrt()
#include <algorithm> // std::min(), std::max()


class ascifly{
// basic structures and vars
private:
    int terminalRows=0;
    int terminalCols=0;

    struct pos{
        int row=0;
        int col=0;
    };

    struct rgb {
        int r=0;
        int g=0;
        int b=0;
    };

    rgb bgColor={0, 0, 0}; // default background color is black
    rgb originColor={255, 255, 255}; // default color is white

    rgb colors[6] = {
        {255, 255, 190},   // warm white
        {255, 255, 120},   // pale yellow
        {220, 255, 100},   // yellow-green
        {170, 255, 70},    // lime green
        {120, 230, 65},    // natural green
        {80, 200, 65}      // deep green
    };

    int totalFireflies=100; // default total fireflies

    // bush glow: how strongly a firefly lights the bushes around it
    float glowStrength=0.14f; // share of the firefly color added at its own cell
    float glowRadius=4.0f;    // in columns; rows count double since cells are about twice as tall as wide

    struct rgbf {
        float r=0.0f;
        float g=0.0f;
        float b=0.0f;
    };
    std::vector<rgbf> glow; // per-cell glow light, rebuilt every frame

    const char* randomFlyGlyph() {
        // Each dot must occupy one cell so it cannot recolor a neighboring bush shade.
        static constexpr const char* dots[] = {"･", "⸱", "∙", "⋅", "⦁", "ᐧ"};
        return dots[dist() % (sizeof(dots) / sizeof(dots[0]))];
    }

// firefly struct
private:
    struct firefly{
        std::string fly;
        // basic vars
        pos position;
        rgb color;
        rgb targetColor;

        // physics vars
        float physicsUpwardSpeed=0.0;
        float physicsDownwardSpeed=0.0;
        float physicsLeftwardSpeed=0.0;
        float physicsRightwardSpeed=0.0;

        // advance use
        // if false then the firefly gets brighter
        // if true then firefly gets dimmer
        // it's a behivior of the firefly
        bool isDimming=false;

        // blink var
        // iteration based - it checks blink speed
        // let say .5 then two iterations makes one blink
        // counter gets 0 as soon it reaches one blink
        // means each iteration blinkCounter+=blinkSpeed; if blinkCounter>=1 then it blinks and blinkCounter=0
        float blinkSpeed=0;
        float blinkCounter=0;
    };

private:
    int updateTerminalSize(){
        int tempRows = 0;
        int tempCols = 0;

        #if defined(__linux__) || defined(__APPLE__)
        try {
            struct winsize ws {};

            if (ioctl(STDOUT_FILENO, TIOCGWINSZ, &ws) == -1)
                throw std::runtime_error("Terminal dimension extraction failed.");

            if (ws.ws_row == 0 || ws.ws_col == 0)
                throw std::runtime_error("Invalid terminal dimensions.");

            tempRows = ws.ws_row;
            tempCols = ws.ws_col;
        }
        catch (const std::exception& e) {
            std::cerr << "[Treyonic] " << e.what() << "\n";
            return false;
        }

        #elif defined(_WIN32)
        try {
            HANDLE console = GetStdHandle(STD_OUTPUT_HANDLE);

            CONSOLE_SCREEN_BUFFER_INFO ws{};

            if (console == INVALID_HANDLE_VALUE ||
                console == nullptr ||
                !GetConsoleScreenBufferInfo(console, &ws)) {
                throw std::runtime_error("Terminal dimension extraction failed.");
            }

            tempRows = ws.srWindow.Bottom - ws.srWindow.Top + 1;
            tempCols = ws.srWindow.Right - ws.srWindow.Left + 1;

            if (tempRows == 0 || tempCols == 0)
                throw std::runtime_error("Invalid terminal dimensions.");
        }
        catch (const std::exception& e) {
            std::cerr << "[Treyonic] " << e.what() << "\n";
            return false;
        }

        #else
            std::cerr << "[Treyonic] Warning: Terminal dimension extraction not supported on this platform.\n";
            return false;
        #endif

        terminalRows = tempRows;
        terminalCols = tempCols;
        return 0;
    }

    rgb hexToRgb(std::string hex){
        if(hex.empty()){
            std::cout<<"Error: Hex color string is empty."<<std::endl;
            return {0, 0, 0}; // return black as default
        }
        if(hex[0]!='#' && hex.length()!=6){
            std::cout<<"Error: Invalid hex color format."<<std::endl;
            return {0, 0, 0}; // return black as default
        }
        if(hex[0]=='#'){
            hex=hex.substr(1);
        }
        if(hex.length()!=6){
            std::cout<<"Error: Invalid hex color format."<<std::endl;
            return {0, 0, 0}; // return black as default
        }

        rgb color;

        color.r=std::stoi(hex.substr(0, 2), nullptr, 16);
        color.g=std::stoi(hex.substr(2, 2), nullptr, 16);
        color.b=std::stoi(hex.substr(4, 2), nullptr, 16);

        return color;
    }
    std::vector<firefly> fireflies; // vector to hold all fireflies
    int fireflyCount=0; // current count of fireflies in the simulation

    // distrbution function to generate random numbers for firefly properties
    // later new algos can be added to generate more realistic distributions
    int dist(){
        return rand(); // returns a random number between 0 and 99
    }

private:

    // it can be improved - if you have idea, then sure
    void updateFireflyPositions(firefly& f) {
        auto random01 = [&]() -> float {
            return (dist() % 10000) / 10000.0f;
        };

        auto clampSpeed = [](float& v) {
            if(v < 0.0f) v = 0.0f;
            if(v > 0.6f) v = 0.6f;
        };

        // 1. Horizontal flight: persistent correlated drift
        float horizontal =
            f.physicsRightwardSpeed - f.physicsLeftwardSpeed;

        horizontal *= 0.985f;

        // Continuous micro-adjustments
        horizontal += (random01() - 0.5f) * 0.025f;

        // Occasional flight impulse
        if(random01() < 0.025f)
            horizontal += (random01() - 0.5f) * 0.35f;

        // Restore directional components
        f.physicsRightwardSpeed = std::max(0.0f, horizontal);
        f.physicsLeftwardSpeed  = std::max(0.0f, -horizontal);

        // 2. Vertical flight: intermittent movement
        float vertical =
            f.physicsDownwardSpeed - f.physicsUpwardSpeed;

        // Vertical momentum decays faster
        vertical *= 0.90f;

        // Occasional upward/downward flight impulse
        if(random01() < 0.075f)
            vertical += (random01() - 0.5f) * 0.7f;

        f.physicsDownwardSpeed = std::max(0.0f, vertical);
        f.physicsUpwardSpeed   = std::max(0.0f, -vertical);

        // 3. Speed constraints
        clampSpeed(f.physicsUpwardSpeed);
        clampSpeed(f.physicsDownwardSpeed);
        clampSpeed(f.physicsLeftwardSpeed);
        clampSpeed(f.physicsRightwardSpeed);

        // 4. Subpixel displacement through stochastic rounding
        float dx = f.physicsRightwardSpeed -
                f.physicsLeftwardSpeed;

        float dy = f.physicsDownwardSpeed -
                f.physicsUpwardSpeed;

        int moveX = static_cast<int>(dx);
        int moveY = static_cast<int>(dy);

        if(random01() < std::abs(dx - moveX))
            moveX += (dx > 0.0f) ? 1 : (dx < 0.0f ? -1 : 0);

        if(random01() < std::abs(dy - moveY))
            moveY += (dy > 0.0f) ? 1 : (dy < 0.0f ? -1 : 0);

        f.position.col += moveX;
        f.position.row += moveY;

        // 5. Soft boundary reversal
        if(f.position.col < 0) {
            f.position.col = 0;
            f.physicsRightwardSpeed = 0.4f;
            f.physicsLeftwardSpeed = 0.0f;
        }

        if(f.position.col >= terminalCols) {
            f.position.col = terminalCols - 1;
            f.physicsLeftwardSpeed = 0.4f;
            f.physicsRightwardSpeed = 0.0f;
        }

        if(f.position.row < 0) {
            f.position.row = 0;
            f.physicsDownwardSpeed = 0.4f;
            f.physicsUpwardSpeed = 0.0f;
        }

        if(f.position.row >= terminalRows) {
            f.position.row = terminalRows - 1;
            f.physicsUpwardSpeed = 0.4f;
            f.physicsDownwardSpeed = 0.0f;
        }
    }


    void updateFireflyBlinking(firefly& f){
        f.blinkCounter += f.blinkSpeed;
        if(f.blinkCounter >= 1.0f){
            f.blinkCounter -= 1.0f;
            f.isDimming = !f.isDimming;
        }
    }

    void updateFireflyColors(firefly& f){
        float t = f.isDimming ? (1.0f - f.blinkCounter) : f.blinkCounter;
        f.color.r = (int)(originColor.r + (f.targetColor.r - originColor.r) * t);
        f.color.g = (int)(originColor.g + (f.targetColor.g - originColor.g) * t);
        f.color.b = (int)(originColor.b + (f.targetColor.b - originColor.b) * t);
    }

    std::string bufferString; // buffer string to hold the output before printing to terminal

    rgb backgroundAt(int r, int c) const {
        static constexpr rgb greens[] = {
            {3, 12, 4},
            {5, 16, 5},
            {8, 21, 7},
            {13, 27, 8},
            {19, 33, 10},
            {25, 38, 12},
            {32, 43, 14}
        };

        int bushHeight = (c * 7 + (c / 3) * 5) % 5;

        for(int center = -4; center < terminalCols + 5; center += 9) {
            int distance = std::abs(c - center);

            if(distance < 4) {
                int height = 9 + ((std::abs(center) * 7 + 13) % 6);
                int shape = height - distance * distance / 3;

                if(shape > bushHeight)
                    bushHeight = shape;
            }
        }

        rgb color = bgColor;

        if(r >= terminalRows - bushHeight) {
            int shade = (c * 11 + r * 7 + (c / 4) * 3 + (r / 2)) % 7;
            color = greens[shade];

            const size_t i = (size_t)r * terminalCols + c;
            if(i < glow.size()) {
                color.r = std::min(255, color.r + (int)glow[i].r);
                color.g = std::min(255, color.g + (int)glow[i].g);
                color.b = std::min(255, color.b + (int)glow[i].b);
            }
        }

        return color;
    }

    // Spreads each firefly's current color over the cells around it.
    // The light fades with distance and with the firefly's blink phase.
    void updateGlow() {
        glow.assign((size_t)terminalRows * terminalCols, rgbf());
        if(glowStrength <= 0.0f || glowRadius <= 0.0f) return;

        const int reachCols = (int)glowRadius;
        const int reachRows = (int)(glowRadius / 2.0f);

        for(int i = 0; i < fireflyCount; i++) {
            const firefly& f = fireflies[i];
            const float pulse = f.isDimming ? (1.0f - f.blinkCounter) : f.blinkCounter;
            const float intensity = glowStrength * (0.35f + 0.65f * pulse);

            for(int dr = -reachRows; dr <= reachRows; dr++) {
                const int r = f.position.row + dr;
                if(r < 0 || r >= terminalRows) continue;

                for(int dc = -reachCols; dc <= reachCols; dc++) {
                    const int c = f.position.col + dc;
                    if(c < 0 || c >= terminalCols) continue;

                    const float d = std::sqrt((float)(dc * dc) + 4.0f * dr * dr) / glowRadius;
                    if(d >= 1.0f) continue;

                    const float w = intensity * (1.0f - d) * (1.0f - d);
                    rgbf& g = glow[(size_t)r * terminalCols + c];
                    g.r += f.color.r * w;
                    g.g += f.color.g * w;
                    g.b += f.color.b * w;
                }
            }
        }
    }

    void setBackground(int row, int col) {
        const rgb color = backgroundAt(row, col);
        bufferString += "\033[48;2;" + std::to_string(color.r) + ";" +
                                    std::to_string(color.g) + ";" +
                                    std::to_string(color.b) + "m";
    }

    void drawFireflies(firefly& f){
        bufferString += "\033[" + std::to_string(f.position.row + 1) + ";" +
                                std::to_string(f.position.col + 1) + "H";
        setBackground(f.position.row, f.position.col);
        bufferString += "\033[38;2;" + std::to_string(f.color.r) + ";" +
                                    std::to_string(f.color.g) + ";" +
                                    std::to_string(f.color.b) + "m";
        bufferString += f.fly;
        bufferString += "\033[0m";
    }
    void drawBackground() {
        for(int r = 0; r < terminalRows; r++) {
            bufferString += "\033[" + std::to_string(r + 1) + ";1H";

            for(int c = 0; c < terminalCols; c++) {
                setBackground(r, c);
                bufferString += ' ';
            }
        }

        bufferString += "\033[0m";
    }
    void pushBufferToTerminal(){
        // logic to push the buffer string to the terminal would go here
        std::cout << bufferString;
        bufferString.clear(); // clear the buffer after printing
    }

private:
    void simulateFirefly(firefly& f){
        // simulation logic for fireflies would go here
        // this is a placeholder for the actual simulation code
        updateFireflyPositions(f);
        updateFireflyBlinking(f);
        updateFireflyColors(f);
    }

public:
    ascifly(){
        if(updateTerminalSize()!=0){
            std::cout<<"Error: Failed to get terminal size."<<std::endl;
            return;
        }
        srand(time(nullptr) ^ getpid());   // seed once, here in ctor

        fireflies.resize(totalFireflies);
        fireflyCount = totalFireflies;
        for(int i=0;i<fireflyCount;i++){
            firefly& f = fireflies[i];
            f.position.row = dist() % (terminalRows>0?terminalRows:1);
            f.position.col = dist() % (terminalCols>0?terminalCols:1);
            f.targetColor  = colors[ dist() % 6 ];
            f.color        = originColor;
            f.fly          = randomFlyGlyph();
            f.physicsRightwardSpeed = (dist()&1) ? (0.2f + (dist()%60)/100.0f) : 0.0f;
            f.physicsLeftwardSpeed  = (dist()&1) ? (0.2f + (dist()%60)/100.0f) : 0.0f;
            f.physicsDownwardSpeed  = (float)((dist()%8)+2); // vertical sleep timer
            f.blinkSpeed   = 0.05f + (dist()%20)/100.0f;
            f.blinkCounter = 0.0f;
            f.isDimming    = false;
        }

        // fillinng up distribution of fireflies with random positions and colors
    }

    int nextFrame(){
        updateTerminalSize();
        for(int i=0;i<fireflyCount;i++){
            simulateFirefly(fireflies[i]);
        }
        updateGlow();
        drawBackground();
        for(int i=0;i<fireflyCount;i++){
            drawFireflies(fireflies[i]);
        }
        pushBufferToTerminal();
        return 0;
    }

    int changePallete(
        std::string firstColor,
        std::string secondColor,
        std::string thirdColor,
        std::string fourthColor,
        std::string fifthColor,
        std::string sixthColor
    ){
        colors[0] = hexToRgb(firstColor);
        colors[1] = hexToRgb(secondColor);
        colors[2] = hexToRgb(thirdColor);
        colors[3] = hexToRgb(fourthColor);
        colors[4] = hexToRgb(fifthColor);
        colors[5] = hexToRgb(sixthColor);

        // updating the target colors of all fireflies to reflect the new palette
        for(int i=0;i<fireflyCount;i++){
            fireflies[i].targetColor = colors[ dist() % 6 ];
        }

        return 0;
    }

    int changeOriginColor(std::string newColor){
        originColor=hexToRgb(newColor);
        return 0;
    }

    int changeTotalFireflies(int newTotal){
        if(newTotal<1){
            std::cout<<"Error: Total fireflies must be greater than 0."<<std::endl;
            return -1;
        }
        // 32767 is the maximum value for a signed 16-bit integer, which is the maximum number of fireflies that can be handled in this simulation.
        // not really needed but just to be safe - even though it never gets such big
        if(newTotal>32766){
            std::cout<<"Error: Total fireflies must be less than or equal to 32766."<<std::endl;
            return -1;
        }
        totalFireflies=newTotal;

        fireflies.resize(totalFireflies);   
        for(int i=fireflyCount;i<totalFireflies;i++){
            fireflies.push_back(firefly());
            firefly& f = fireflies[i];
            f.position.row = dist() % (terminalRows>0?terminalRows:1);
            f.position.col = dist() % (terminalCols>0?terminalCols:1);
            f.targetColor  = colors[ dist() % 6 ];
            f.color        = originColor;
            f.fly          = randomFlyGlyph();
            f.physicsRightwardSpeed = (dist()&1) ? (0.2f + (dist()%60)/100.0f) : 0.0f;
            f.physicsLeftwardSpeed  = (dist()&1) ? (0.2f + (dist()%60)/100.0f) : 0.0f;
            f.physicsDownwardSpeed  = (float)((dist()%8)+2); // vertical sleep timer
            f.blinkSpeed   = 0.05f + (dist()%20)/100.0f;
            f.blinkCounter = 0.0f;
            f.isDimming    = false;
        }
        fireflyCount=totalFireflies;

        return 0;
    }

    // 0 turns the bush glow off; around 0.1-0.25 looks natural
    int changeGlow(float strength, float radius){
        if(strength < 0.0f || radius < 0.0f){
            std::cout<<"Error: Glow strength and radius must be 0 or greater."<<std::endl;
            return -1;
        }
        glowStrength=strength;
        glowRadius=radius;
        return 0;
    }

    void hideCursor(){
        std::cout<<"\033[?25l"; // ANSI escape code to hide cursor
    }

    void showCursor(){
        std::cout<<"\033[?25h"; // ANSI escape code to show cursor
    }

};