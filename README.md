# Engineering Calculator — XP Edition

A modular, native C++ / Qt6 desktop engineering calculator styled with an eye-friendly **Windows XP Luna Silver (soft gray)** theme.

## Features
- **Instant Global Search**: Jump straight to any calculator across all disciplines without browsing menus.
- **Full SI Prefix Unit Selectors**: Choose prefix levels (`f`, `p`, `n`, `µ`, `m`, base, `k`, `M`, `G`, `T`) on every input and auto-scale or lock output units.
- **Bilingual UI (EN / TR)**: English by default with live Turkish switching in the top toolbar.
- **Modular Registry Architecture**: Add new calculators in one self-contained `CalculatorSpec` entry under `src/calculators/`.

## Included Calculators
- **Electrical**: LC/LCR Resonance Frequency, Ohm's Law & Power, Voltage Divider (loaded/unloaded), RC/RL Filter & Time Constant, Reactance & RLC Impedance, LED Series Resistor, dB Gain Converter.
- **Mechanical**: Torque-Power-RPM, Axial Stress & Safety Factor.
- **Chemical**: Ideal Gas Law ($PV = nRT$), Molarity & Solution ($M = n/V$).

## Build (Qt 6 + CMake + MinGW/Ninja)
```powershell
cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release
```
