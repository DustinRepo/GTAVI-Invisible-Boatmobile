# Invisible Boatmobile
A `.asi` plugin for **Grand Theft Auto VI** (built on **ViceHook** for the **Xbox Compatability Layers**) that automatically makes the player's **Feroci** invisible while keeping the driver and passengers visible—recreating the "Invisible Boatmobile" look.

![](screenshot.png)

## Requirements
- **ViceHook `0.12.0` or newer** — Download the latest official release from the [ViceHook Releases page](https://github.com/0x000NULL/vicehook/releases).
- A compatible PC runner/layer (Tested on **Vodka**/**Larp** but should work on any that ViceHook works on).

## Installation
1. Install **ViceHook** (`ViceHook.dll`) into your runner's `mods\` folder if you haven't already.
2. Download `InvBoatMobile.asi` from the [Releases](https://github.com/DustinRepo/GTAVI-Invisible-Boatmobile/releases) page.
3. Place `InvBoatMobile.asi` into your runner's `mods\` folder alongside `ViceHook.dll`.
4. Launch the game and enter or drive a **Feroci** to turn it invisible.

## Building from Source
### Prerequisites
- **Visual Studio 2022** (with **Desktop development with C++** workload)
- **CMake `3.21+`**

### Build Steps
1. Clone this repository:
   ```bat
   git clone https://github.com/DustinRepo/GTAVI-Invisible-Boatmobile
   cd GTAVI-Invisible-Boatmobile
   ```
2. Configure and build the Release `.asi`:
   ```bat
   cmake -S . -B build -G "Visual Studio 17 2022" -A x64
   cmake --build build --config Release
   ```
3. Copy `build\Release\InvBoatMobile.asi` into your `mods\` folder.

## Credits
- Built using the [ViceHook SDK](https://github.com/0x000NULL/vicehook) by `0x000NULL`.
