# AsciFly 2.1

<div align="center">
    <img src="https://img.shields.io/badge/C%2B%2B-single--file-blue?style=flat-square" alt="C++ single file"/>
    <img src="https://img.shields.io/badge/%20behivoural%20Engine-orange?style=flat-square" alt="behivoural engine"/>
    <img src="https://img.shields.io/badge/render-nexFrame-brightgreen?style=flat-square" alt="nexFrame based generation"/>
    <img src="https://img.shields.io/badge/license-see%20repo-lightgrey?style=flat-square" alt="license"/>
    <img src="https://img.shields.io/badge/Linux-FCC624?style=flat-square&logo=linux&logoColor=black" alt="Linux"/>
    <img src="https://img.shields.io/badge/macOS-000000?style=flat-square&logo=apple&logoColor=white" alt="macOS"/>
    <img src="https://img.shields.io/badge/Windows-0078D6?style=flat-square&logo=windows&logoColor=white" alt="Windows"/>
</div>

<div align="center">a c++ <b>cross platform</b> single file based firefly simulation system - with a customization system and behivoural implementation.</div>

<div align="center">
<img src="demoGifs/2.gif" alt="ascifly" width="300"/>
<img src="demoGifs/3.gif" alt="ascifly" width="300"/>
<img src="demoGifs/4.gif" alt="ascifly" width="300"/>
<img src="demoGifs/5.gif" alt="ascifly" width="300"/>
<img src="demoGifs/6.gif" alt="ascifly" width="300"/>
</div>

<div align="center">Above image is combination of five differnt demos each one having different colors</div>

---

including - **custom mini behivoural engine** and  **nexFrame based frame generation** of firelies in the terminal.

## what is it?
AsciFly is a project that combines the aesthetic design of a firefllies near bushes with proper lighting and a behiviour simulation with nexFrame based generation.

additionally, it also has a CLI screen saver that can be installed and run directly from the terminal, providing a convenient way to experience the mesmerizing effect of fireflies in a terminal environment.

## why?
i was playing minecraft and i usualy don't use firefly bush but when i used it, i found it mesmerizing and my eyes kinda shine at that the beauty it holding.

rather than that staring it i sit on my table and start coding it in c++ and here it is.

## why single file c++?
it meant to be accessible so anyone can just use it in their own projects without having to worry about dependencies or complex build systems. A single file implementation allows for easy integration and experimentation as well as lightweight distribution.

## what about other languages?
i work on it for sure soon

here are both maine files - architecture and idea
[architecture](ARCHITECTURE.md) and [idea](IDEA.md)

## per frame operations
assuming: only algorithmic operations, no syscalls, no string building, no memory allocations, no other overheads.
main bottleneck is terminal rendering, not the simulation. simulation itself is dirt cheap just 80 ops at worst for fly calculation.

read it here: [per frame operations](OPSDATA.md)

---

## how to use it?
i directly linking demo file so it become understadable:
[demo](demoCodes/demo.cpp)

directly run it in terminal and see the demo.
customize it as you want, change the colors and different stuff as well as count and all.

## API and Documentation
it's single file so just do
```cpp
#include "AsciFly.cpp"
```

then
```cpp
int main(){
    ascifly af;
    af.hideCursor(); // hide cursor for better visual effect
    //af.changeTotalFireflies(500); // set total fireflies to 100
    while(true){
        af.nextFrame();
        usleep(50000); // sleep for 50 milliseconds
    }
    return 0;
}
```

values are default set, later to change these values you can use the setter methods
```cpp
// helper methods - to change things at runtime - like wind and gravity and all
    hideCursor(); // hide cursor for better visual effect
    showCursor(); // show cursor for better visual effect
    changeTotalFireflies(int count); // set total fireflies to count
    changeOriginColor(std::string newColor);        // takes hex string, not int
    changePallete(std::string x6);                  // takes 6 hex strings, no single-index setter
```

## about Behivoural engine
it's very simple - i took implementation of natural firelfy simulation, you can search it using google and you fin it easily.

logic is in this method
upsateFireflyPosition() - it updates the position of each firefly based on its current state and the defined behivioural rules.

## can i use it in my project?
sure to, just remember it might need a bit of tweaking to fit your project, otherwise it can be a great addition. just remember it is a whole freame generation system so it might not fit in all projects, but if you want to use it in your project then you can do it as screensaver or background may be.

## about designs of these fireflies
they are just small, very small for terminal. so i chose smallest dots like character and later put them.

## about complexities
it's not very optimised i would say - coz two things happens in single iteration
- bakcground + bush || complete
- fireflies || complete

so it might lag

**dev note: fly count is recomended 100-500, above it might make terminal struggle - you can try anyways, it might won't in yours**

## recommendations
this one is for users specifically, i made some palletes for you to use in your project, you can use them or make your own pallete.
[RECOMENDATIONS.md](RECOMENDATIONS.md)

## where can i contribute?
you can contribute by creating pull requests, reporting issues, or suggesting improvements. If you have ideas for new features or enhancements, feel free to share them. Your contributions are welcome and appreciated!

## proper big scenary
<img src="demoGifs/1.gif" alt="ascifly"/>

---

## how to install CLI screen-saver?

the whole CLI screen saver is in demoCodes/main.cpp, so if you want to edit something - go there and edit it, then recompile it.
it's most customizable version i can get to make till now.

<img src="demoGifs/8.gif" alt="ascifly"/>

**how to activate it**: ascifly

**how to close it**: ctrl+c 

---

**few other details**: ascifly comes with two parameters -

| parameter | description | default |
|-----------|-------------|---------|
| -c=COUNT | set count of fireflies | 100 |
| -f=FPS | set the fps | 24 |

```
ascifly -c=200 -f=30 // will run the CLI screen saver with 200 fireflies at 30 frames per second.
ascifly // will run the CLI screen saver with default settings (100 fireflies at 24 frames per second).
ascifly -c=500 // will run the CLI screen saver with 500 fireflies at default fps (24).
ascifly -f=60 // will run the CLI screen saver with default fireflies (100) at 60 frames per second.
```

---

### for linux and macOS users

execute the following command in your terminal:

```
# 1. From the repo root (where demoCodes/ lives):
chmod +x install.sh
./install.sh          # asks for your password once (installs to /usr/local/bin)

# 2. Load the new alias into your current shell:
source ~/.bashrc      # bash users
# source ~/.zshrc     # zsh users

# 3. Test:
ascifly
```

---
### for windows users

as much i understand it support latest windows 10 and 11:

```
REM From repo root (where demoCodes\main.cpp lives) or say the entry point of repo:
install.bat

REM Then open a NEW cmd / PowerShell window (PATH change needs restart)
ascifly
```

---

<div align="center">AsciFly - made with shine in eyes and night.</div>