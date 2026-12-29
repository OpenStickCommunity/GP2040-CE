# GP2040 Configuration for the HauteBox One

RP2350B controller with 18 buttons, a swappable left side and a 320x172 ST7789 color screen.

## Main Pin Mapping Configuration

| Pin | Action | Button |
|-----|--------|--------|
| GPIO_PIN_02 | UP | Inner left thumb |
| GPIO_PIN_03 | DOWN | |
| GPIO_PIN_04 | RIGHT | |
| GPIO_PIN_05 | LEFT | |
| GPIO_PIN_06 | B1 | |
| GPIO_PIN_07 | B2 | |
| GPIO_PIN_08 | R2 | |
| GPIO_PIN_09 | L2 | |
| GPIO_PIN_10 | B3 | |
| GPIO_PIN_11 | B4 | |
| GPIO_PIN_12 | R1 | |
| GPIO_PIN_13 | L1 | |
| GPIO_PIN_14 | TURBO | |
| GPIO_PIN_15 | L3 | M2, left pinky |
| GPIO_PIN_16 | S1 | |
| GPIO_PIN_17 | S2 | |
| GPIO_PIN_18 | L3 | Outer left thumb |
| GPIO_PIN_19 | R3 | Outer right thumb |
| GPIO_PIN_20 | A1 | |
| GPIO_PIN_21 | A2 | |
| GPIO_PIN_22 | UP | M1, above Down |
| GPIO_PIN_26 | R3 | M3, inner right thumb |
| GPIO_PIN_27 | L1 | M4, above B3 |

## Other pins

| Pin | Use |
|-----|-----|
| 23, 24 | USB host D+, D- |
| 25 | LED data (GRB) |
| 34 | Screen backlight, active low |
| 35, 36, 37 | Screen RST, DC, CS |
| 38, 39 | Screen SCK, MOSI (SPI0) |
| 1 | USB power detect |
| 30, 31, 32 | Radio (Ci24R1) clock, data, select |
| 33 | Power hold, high keeps the controller on |
| 46 | Status light, active low, shared with the charger |
| 47 | Battery voltage |

## Wireless

The input mode decides which way the controller connects.

| Input mode | Connection |
|------------|------------|
| Switch 2 Pro | Bluetooth LE straight to a Switch 2 |
| Everything else | 2.4 GHz to the Haute42 HR10 receiver |

- On: hold HOME for a second. Add L1 for Switch 2 Pro or B1 for Switch.
- Off: hold Turbo alone for 3 seconds, or leave the controller alone for 15 minutes.
- Wake a sleeping Switch 2: hold HOME.
- A console or computer on the USB cable takes over from the radio.

### Pairing with a Switch 2

1. On the console go to Controllers > Change Grip/Order.
2. Hold HOME and L1 to switch the controller on. The first time it pairs by itself.
3. To pair with another console hold HOME, Turbo and S1 while switching on. It remembers one console.

### Pairing with the HR10

Hold "+" on the receiver until it flashes, then hold HOME, Turbo and S1 while switching the controller on.
