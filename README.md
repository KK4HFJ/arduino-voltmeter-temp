# Arduino Voltmeter with Temperature

AC/DC voltmeter plus DS18B20 temperature probe on a 20x4 character LCD. Built to test aquastats (12–14 VAC supply plus water temperature).

Instructable: [Digital Arduino Voltmeter with Temperature](https://www.instructables.com/Digital-Arduino-Voltmeter-with-Temperature/)
Author: Steve Spence, KK4HFJ — <https://kk4hfj.com/>

## Contents

| Path | What it is |
|---|---|
| `firmware/VoltTemp/VoltTemp.ino` | Cleaned-up sketch. Same wiring as 2013. Compiles in CI. |
| `legacy/volt_temp_2013.ino` | The sketch as published in 2013, unchanged. Does not compile. |

## Hardware (unchanged)

| Part | Connection |
|---|---|
| 20x4 LCD (HD44780) | RS D7, E D8, D4–D7 → D9–D12 |
| DS18B20 (waterproof) | data D3 with 4.7 kΩ to +5 V; probe GND from D2, +5 V from D6 |
| Voltage divider | mid-point → A0, 5.1 V zener A0→GND; bridge rectifier + capacitor ahead of it for AC |

Libraries: OneWire, DallasTemperature, LiquidCrystal (all in the Library Manager).

## Calibration

1. Adjust the divider so the highest input you expect gives 5.00 V at A0 (check with a DMM).
2. Set `VOLTS_AT_FULL_SCALE` to that input voltage (29.0 in the original build).
3. Compare the LCD with your DMM at a couple of points; trim the constant if needed.

On AC the sketch reads the rectified, filtered DC, which sits near the peak voltage, not RMS. Calibrating against the DMM's AC reading (as the Instructable does) folds the peak-to-RMS ratio and the bridge drop into the constant. That's accurate near the calibration point, less so far from it.

## Review findings (2013 code)

| # | Issue | Effect | Fix in `VoltTemp.ino` |
|---|---|---|---|
| 1 | `lcd.print=(" ");` (final sketch and step 6 text) | Compile error | `printField()` right-aligns every value in a fixed field, so stale digits can't remain (the 13 V → "83 V" problem) |
| 2 | Step 2 snippet uses `val` and `volt` without declaring them | Compile error | — (snippet; the full sketch declares them) |
| 3 | `map(val, 0, 1023, 0, 29)` is integer maths | 1 V resolution, always rounds down | Float scaling with 0.1 V display, 16-sample average |
| 4 | Hard-coded DS18B20 address | Needs the address-finder sketch, breaks when the probe is swapped | Address found at start-up with `getAddress(probe, 0)` |
| 5 | Only checks for -127 | The 85 °C power-on value shows as a real reading (the "dreaded 85C" in step 5) | Treats both `DEVICE_DISCONNECTED_C` and 85.0 as invalid and shows `----` |
| 6 | Temperature fields not cleared | "100.00 → 99.00" leaves a trailing digit | Fixed-width fields |
| 7 | hacktronics.com tutorial links | Site gone | Not needed any more (see 4) |

Serial output is now CSV (`volts,tempC`) at 9600 baud, handy for logging.

## License

MIT — see [LICENSE](LICENSE).
