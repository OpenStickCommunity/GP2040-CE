# GP2040 Configuration for the OMNI Arcade FightCard

![OMNI Arcade](assets/OMNI_logo.png)

Configuration for the FightCard by [OMNI Arcade](https://www.etsy.com/shop/OmniArcade).

![OMNI Arcade FightCard v1](assets/OMNI_FightCardv1.jpg)

The FightCard is a 10 button card: a 4 button d-pad plus P1-P3 and K1-K3. It uses the same pinout as the RP2040 Mini Breakout Board. Start, Select, Home and the 4th column live on hotkeys.

## Main Pin Mapping Configuration

| RP2040 Pin | Action                        | GP2040 | Xinput | Switch  | PS3/4/5  | Dinput | Arcade |
|------------|-------------------------------|--------|--------|---------|----------|--------|--------|
| GPIO_PIN_15| GpioAction::BUTTON_PRESS_UP   | UP     | UP     | UP      | UP       | UP     | UP     |
| GPIO_PIN_14| GpioAction::BUTTON_PRESS_DOWN | DOWN   | DOWN   | DOWN    | DOWN     | DOWN   | DOWN   |
| GPIO_PIN_13| GpioAction::BUTTON_PRESS_RIGHT| RIGHT  | RIGHT  | RIGHT   | RIGHT    | RIGHT  | RIGHT  |
| GPIO_PIN_12| GpioAction::BUTTON_PRESS_LEFT | LEFT   | LEFT   | LEFT    | LEFT     | LEFT   | LEFT   |
| GPIO_PIN_03| GpioAction::BUTTON_PRESS_B1   | B1     | A      | B       | Cross    | 2      | K1     |
| GPIO_PIN_02| GpioAction::BUTTON_PRESS_B2   | B2     | B      | A       | Circle   | 3      | K2     |
| GPIO_PIN_00| GpioAction::BUTTON_PRESS_R2   | R2     | RT     | ZR      | R2       | 8      | K3     |
| GPIO_PIN_08| GpioAction::BUTTON_PRESS_B3   | B3     | X      | Y       | Square   | 1      | P1     |
| GPIO_PIN_06| GpioAction::BUTTON_PRESS_B4   | B4     | Y      | X       | Triangle | 4      | P2     |
| GPIO_PIN_05| GpioAction::BUTTON_PRESS_R1   | R1     | RB     | R       | R1       | 6      | P3     |

The remaining Mini Breakout pins (L1, L2, S1, S2, L3, R3, A1, A2) stay mapped for anyone adding buttons.

## USB Passthrough

The PCB has unpopulated through holes for a USB-A port. USB passthrough is enabled on GPIO 18 (D+) and GPIO 19 (D-), so a soldered-on port works for console auth dongles with no config changes.

## Display

The FightCard has no screen header, so the display is off by default. The OMNI Arcade boot logo and the "OMNI Arcade / FightCard" boot text are preset, so anyone who wires up a screen and enables it in web-config gets them straight away.

## Boot Input Modes

Hold the button while plugging in:

| Button | Input mode     |
|--------|----------------|
| P1     | HID/PC         |
| P2     | PS4            |
| P3     | PS Classic     |
| K1     | Nintendo Switch|
| K2     | XInput         |
| K3     | NeoGeo Mini    |

## Hotkeys

| Combo                 | Action                                |
|-----------------------|---------------------------------------|
| K1 + P3 + Up          | Reboot                                |
| K1 + P3 + Left        | S1 (Select / Share / Minus / Back)    |
| K1 + P3 + Right       | S2 (Start / Options / Plus)           |
| P1 + K3 + Left        | A1 (PS / Home / Guide)                |
| P1 + K3 + Right       | A2 (Touchpad / Capture)               |
| P1 + P2 + K1 + K2     | L1 (P4)                               |
| P2 + P3 + K2 + K3     | L2 (K4)                               |

## RGB light profiles

- `FightCard`
