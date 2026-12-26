#include "../AsciFly.cpp"
#include <cstring>
#include <cstdlib>
#include <iostream>
#include <limits>
#include <csignal>

#if defined(_WIN32) || defined(_WIN64)
#include <windows.h>
#include <mmsystem.h>
#elif defined(__linux__) || defined(__unix__) || defined(__APPLE__)
#include <unistd.h>
#endif

volatile std::sig_atomic_t running = 1;

void handleInterrupt(int) {
    running = 0;
}

int main(int argc, char* argv[]) {
    int fps = 24;
    int count = 100;

    std::signal(SIGINT, handleInterrupt);

    for (int i = 1; i < argc; i++) {
        const char* arg = argv[i];

        if (std::strncmp(arg, "-f=", 3) == 0) {
            char* end = nullptr;
            long val = std::strtol(arg + 3, &end, 10);
            if (arg[3] == '\0' || *end != '\0' || val < 1 ||
                val > std::numeric_limits<int>::max()) {
                std::cerr << "Error: invalid FPS value '" << (arg + 3)
                          << "'. Expected >= 1.\n";
                return 1;
            }
            fps = static_cast<int>(val);
        }
        else if (std::strncmp(arg, "-c=", 3) == 0) {
            char* end = nullptr;
            long val = std::strtol(arg + 3, &end, 10);
            if (arg[3] == '\0' || *end != '\0' || val < 1 || val > 32766) {
                std::cerr << "Error: invalid COUNT value '" << (arg + 3)
                          << "'. Expected 1-32766.\n";
                return 1;
            }
            count = static_cast<int>(val);
        }
        else {
            std::cerr << "Error: unknown argument '" << arg << "'.\n"
                      << "Usage: ascifly [-f=FPS] [-c=COUNT]\n";
            return 1;
        }
    }

    ascifly af;
    af.hideCursor();

    if (af.changeTotalFireflies(count) != 0) {
        std::cerr << "Error: failed to set firefly count to " << count << ".\n";
        return 1;
    }

    const unsigned int frameDelayUs = static_cast<unsigned int>(1000000 / fps);

    #if defined(_WIN32) || defined(_WIN64)
        timeBeginPeriod(1);
    #endif

    while (running) {
        af.nextFrame();

        #if defined(_WIN32) || defined(_WIN64)
            unsigned int ms = (frameDelayUs + 500) / 1000;
            if (ms < 1) ms = 1;
            Sleep(ms);

        #elif defined(__linux__) || defined(__unix__) || defined(__APPLE__)
            usleep(frameDelayUs);
        #endif
    }

    #if defined(_WIN32) || defined(_WIN64)
        timeEndPeriod(1);
    #endif

    // Terminal cleanup
    std::cout << "\033[2J\033[H\033[?25h" << std::flush;

    return 0;
}