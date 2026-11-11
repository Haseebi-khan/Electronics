# 9V Battery → MB102 Breadboard Power Supply (Wokwi + real hardware)

## What was wrong in the original project

| File | Problem | Fix |
|---|---|---|
| `sketch.ino` | Contained the battery **chip C code**, not an Arduino sketch, so the Uno wouldn't compile | Real Arduino sketch that monitors the battery and rails |
| `diagram.json` | Battery was **not connected to anything**; the "power supply" generated power by itself | Battery `VBAT/GND` → PSU `VIN/GND_IN` |
| `*.chip.json` | `"type": "slider"` and `"default"` aren't valid Wokwi controls | `"type": "range"` with `label`/`step`; defaults come from `attr_init()` in C |
| `*.chip.c` | `chip_destroy()` is never called by Wokwi; JSON default (12) and C default (9) disagreed | Removed; one default in C |
| Battery chip | Printed "5V" and had no voltage, so the PSU couldn't react to it | Outputs its voltage as an analog level (slider 0–9.6 V) |
| PSU chip | `GND` was driven as an output but nothing came *in*; switched at 2 V, not like a real regulator | Models AMS1117 regulators: 5 V needs ≥ 6.5 V in, 3.3 V is made from 5 V, power switch, per-rail jumpers |

## What's in the zip

| File | Used on wokwi.com? | Purpose |
|---|---|---|
| `sketch.ino`, `diagram.json` | yes | Arduino code + wiring |
| `*.chip.c`, `*.chip.json` | yes | Custom chip source + controls |
| `wokwi-api.h` | **no** (website provides it) | Only so VS Code stops showing *"wokwi-api.h: No such file"* |
| `*.chip.wasm`, `wokwi.toml` | no | Pre-compiled chips for the VS Code Wokwi extension |

## Option A – wokwi.com (recommended)

1. Go to wokwi.com → **New project → Arduino Uno**.
2. Paste `sketch.ino` and `diagram.json` over the default ones.
3. Click the **▾ arrow next to the file tabs → New file…** and create these 4 files with **exactly** these names, then paste the content of each:
   - `9vbattery.chip.json`, `9vbattery.chip.c`
   - `powersupply.chip.json`, `powersupply.chip.c`
   (Don't upload `wokwi-api.h`. The website compiles the chips with it automatically.)
4. Press ▶ Start. The first run takes a few seconds because the chips are compiled.
5. Click a chip to get its sliders:
   - **Battery** → voltage 0–9.6 V (drag down to simulate a dying battery)
   - **PSU** → power switch, Rail A jumper, Rail B jumper (0 = OFF, 1 = 3.3 V, 2 = 5 V)

What you'll see:

| Battery | Green PWR LED | 5 V rail | 3.3 V rail |
|---|---|---|---|
| 9.0 V | on | OK (5.00 V) | OK |
| 6.0 V | on | 4.9 V (warning) | OK |
| 5.0 V | on | LOW → off | LOW → off |
| < 3 V | off | off | off |

The chip console shows the actual rail voltages; the Serial Monitor shows the Arduino reading the battery through `VMON` (a VIN ÷ 3 divider) on A0.

## Option B – VS Code + Wokwi extension

1. Unzip and open the folder in VS Code. `wokwi-api.h` sits next to the `.c` files, so the red error goes away.
2. The chips are already compiled (`*.chip.wasm`), so there's nothing to build for them.
3. Compile the sketch. In the Arduino IDE, open `sketch.ino` (accept moving it into a `sketch` folder) → **Sketch → Export Compiled Binary**. Copy the resulting `sketch.ino.hex` and `sketch.ino.elf` into a `build/` folder next to `wokwi.toml`.
4. Press **F1 → Wokwi: Start Simulator**.

> Wokwi is a **logic** simulator: LEDs and Arduino pins only see HIGH/LOW, so a rail is HIGH when it's in regulation. The real voltages are printed, not physically simulated.

## Real hardware (MB102 module like in your photo)

1. **Battery → module:** 9V battery snap with a **5.5 × 2.1 mm DC barrel plug** (center = +) into the barrel jack. Input range is 6.5–12 V.
2. **Seat the module** on the breadboard so the + / – pins match the rail markings (red + to red line).
3. **Jumpers:** each side has a 3-pin jumper → **5V / OFF / 3.3V**. Set each rail to what your circuit needs.
4. **Press the switch** → green LED lights.
5. **Test with an LED:** rail + → 220 Ω → LED anode, LED cathode → rail –. Check the rail with a multimeter first.
6. **Powering an Uno from it:** 5 V rail → Uno **5V** pin, rail – → Uno **GND**. Don't connect the Uno's USB at the same time.

**Tips**

- A 9V battery holds only ~400–550 mAh, so expect a few hours for small LED/sensor circuits and much less with motors or servos.
- Never plug in USB and the barrel jack together.
- The module's regulators give about 700 mA max and get hot well before that on 12 V. Don't power motors from it.
- Below ~6.5 V the 5 V rail starts to sag, which is when to replace the battery (the sketch flags it).
