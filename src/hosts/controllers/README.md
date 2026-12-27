# USB controllers

Every file in these folders describes one controller that can be plugged into the USB host port. The folders are only there for sorting. The build finds all files by itself, so adding, moving or deleting a controller never needs a change anywhere else.

## Add a controller

Create a file such as `Hori/Hori_My_Stick.h`:

```cpp
#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Hori_My_Stick) {
    .name = "Hori My Stick",
    .protocol = HostProtocol::PS4,
    .ids = { {0x0F0D, 0x1234} },
};
```

- The text in `HOST_CONTROLLER(...)` has to match the file name.
- `.ids` lists the USB vendor and product ID of every version that behaves the same.
- `.protocol` says how the controller talks:

| Protocol | Used for |
|---|---|
| `Xbox360` | Xbox 360 controllers and the XInput mode of others |
| `Xbox360Wireless` | Xbox 360 wireless receiver |
| `XboxOne` | Xbox One and Xbox Series controllers |
| `XboxOriginal` | Original Xbox controllers |
| `PS3` | Genuine DualShock 3. Other PS3 controllers use `HID` |
| `PS4`, `PS5` | Genuine and licensed controllers |
| `SwitchPro` | Genuine Nintendo Switch controllers. Licensed wired ones use `HID` |
| `HID` | Everything else that shows up as a standard gamepad |
| `GameCubeAdapter`, `Stadia`, `SInput`, `SteamController`, `SteamController2`, `DrivingForce`, `Ultrastik360` | The device in the name |

The build stops with an explanation when a file name does not match, an ID is listed twice, or a mapping has a typo.

## Several modes or versions

Many controllers show up with a different USB ID in each mode, or changed it between versions. Those stay together in one file, with one `HOST_CONTROLLER(...)` for each that behaves differently. Every name starts with the file name, followed by the mode or the USB ID. `Qanba/Qanba_Drone.h` is an example:

```cpp
HOST_CONTROLLER(Qanba_Drone_HID) {
    .name = "Qanba Drone (HID)",
    .protocol = HostProtocol::HID,
    .ids = { {0x2C22, 0x2003} },
    .mapping = "...",
};

HOST_CONTROLLER(Qanba_Drone_PS4) {
    .name = "Qanba Drone (PS4)",
    .protocol = HostProtocol::PS4,
    .ids = { {0x2C22, 0x2000} },
};
```

Controllers that only share a name get their own files.

## Button mappings

Controllers with the `HID` protocol can have a `.mapping`. Without one, a layout is chosen from the controls the device reports, which is right for most PS3, Switch and arcade sticks.

```cpp
    .mapping =
        "a:b1,b:b2,x:b0,y:b3,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,righttrigger:b7,"
        "back:b8,start:b9,leftstick:b10,rightstick:b11,guide:b12,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
```

This is the format of [SDL](https://github.com/libsdl-org/SDL), so a mapping from a PC tool such as [SDL2 Gamepad Tool](https://github.com/General-Arcade/sdl2-gamepad-tool) or from [SDL_GameControllerDB](https://github.com/mdqinc/SDL_GameControllerDB) can be pasted in. Leave out the ID, the name and `platform:`. Add `.windowsAxes = true,` if it was made on Windows.

On the left of each colon is the GP2040-CE button, on the right the control on the device.

| Left side | GP2040-CE | | Left side | GP2040-CE |
|---|---|---|---|---|
| `a` (bottom) | B1 | | `back` | S1 |
| `b` (right) | B2 | | `start` | S2 |
| `x` (left) | B3 | | `leftstick` | L3 |
| `y` (top) | B4 | | `rightstick` | R3 |
| `leftshoulder` | L1 | | `guide` | A1 |
| `rightshoulder` | R1 | | `misc1`, `touchpad` | A2 |
| `lefttrigger` | L2 | | `misc2`, `misc3` | A3, A4 |
| `righttrigger` | R2 | | `paddle1` to `paddle4` | E1 to E4 |

`dpup`, `dpdown`, `dpleft`, `dpright`, `leftx`, `lefty`, `rightx` and `righty` do what their names say.

| Right side | Meaning |
|---|---|
| `b3` | Button 3, counted from 0 |
| `a2`, `+a2`, `-a2`, `a2~` | Axis 2: all of it, upper half, lower half, inverted |
| `h0.1`, `h0.2`, `h0.4`, `h0.8` | Hat 0 up, right, down, left |

## Controllers that are not listed

A controller without a file usually works too. XInput, Xbox One and standard HID gamepads are recognized by their USB interface. A file is needed when the buttons come out wrong, or for the PS4, PS5, Switch Pro and other special protocols.

## Sources

Most IDs and mappings come from [SDL](https://github.com/libsdl-org/SDL) and [SDL_GameControllerDB](https://github.com/mdqinc/SDL_GameControllerDB). They were converted to this format and are therefore altered from the originals. Both use the zlib license, see [LICENSE-SDL.txt](../LICENSE-SDL.txt).
