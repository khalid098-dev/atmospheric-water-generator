# 🌫️ Atmospheric Water Generator (AWG)

> A DIY project that harvests drinking water from ambient air using Peltier cooling technology, built with locally sourced components in Bangladesh.

![Project Banner](images/project_overview.jpg)

## 📋 Table of Contents

- [Overview](#overview)
- [How It Works](#how-it-works)
- [Components](#components)
- [Circuit Design](#circuit-design)
- [PWM Control](#pwm-control)
- [Assembly Guide](#assembly-guide)
- [Performance](#performance)
- [Power Analysis](#power-analysis)
- [Future Improvements](#future-improvements)
- [License](#license)

---

## Overview

This Atmospheric Water Generator (AWG) condenses moisture from humid air onto a cold surface (Peltier cold side) and collects the resulting water. It is designed to operate on a 12V sealed lead-acid (SLA) battery, making it suitable for off-grid use.

**Key Specs:**
| Parameter | Value |
|-----------|-------|
| Power Supply | 12V, 7.5Ah SLA Battery |
| Peltier Module | TEC1-12710 (10A, 12V) |
| Control | PWM (duty cycle adjustable) |
| Target Environment | High humidity (≥60% RH) |
| Estimated Water Output | Depends on ambient humidity and temperature |

---

## How It Works

1. **Humid air** is drawn over the cold side of the Peltier module using a fan.
2. The cold side (below dew point) causes **condensation** on a heat-exchange plate.
3. Collected water drips into a **collection reservoir**.
4. The hot side of the Peltier is **heat-sinked and fan-cooled** to maintain efficiency.
5. A **PWM controller** regulates power to the Peltier to balance cooling performance and battery life.

```
[Air Intake Fan] → [Cold Plate / Peltier Cold Side]
                              ↓
                    [Water Droplets Form]
                              ↓
                    [Collection Container]

[Battery 12V] → [PWM Controller] → [TEC1-12710 Peltier]
                                          ↓
                              [Hot Side Heat Sink + Fan]
```

---

## Components

### Core Components

| Component | Specification | Notes |
|-----------|--------------|-------|
| Peltier Module | TEC1-12710, 12V, 10A max | Main cooling element |
| Battery | 12V, 7.5Ah SLA (sealed lead-acid) | Power source |
| PWM Controller | 10A PWM DC motor speed controller | Controls Peltier power |
| Hot Side Heat Sink | Aluminum, large fin area | Dissipates heat from hot side |
| Cold Side Plate | Aluminum block/plate | Condensation surface |
| Cooling Fan (hot side) | 12V DC, 80mm or 120mm | Cools hot side heat sink |
| Intake Fan (air) | 12V DC, 80mm | Directs air over cold plate |
| Collection Tray | Plastic/food-grade | Collects condensed water |
| Tubing | Food-grade silicone | Water outlet |

### Supplementary Components

| Component | Purpose |
|-----------|---------|
| Thermal paste | TEC1-12710 to heat sink interface |
| Waterproof enclosure | Protects electronics |
| Wiring (16 AWG min) | Peltier current path |
| Toggle switch | Main power ON/OFF |
| Fuse (15A) | Overcurrent protection |
| Thermistor / DHT22 | Optional temperature & humidity monitoring |

> All components sourced locally in Bangladesh (Dhaka/Chittagong electronics markets).

---

## Circuit Design

See [`hardware/circuit_diagram.png`](hardware/circuit_diagram.png) for the full schematic.

### Power Path

```
[12V SLA Battery]
      |
    [Fuse 15A]
      |
    [Toggle Switch]
      |
    [PWM Controller]
      |
    [TEC1-12710 Peltier]
      |
    [GND]
```

### Fan Power

Both fans are powered directly from the 12V battery (not through PWM) to ensure continuous airflow independent of Peltier duty cycle.

---

## PWM Control

The PWM controller modulates the voltage/current delivered to the Peltier module, allowing:

- **Lower duty cycle** → Less cooling, less power draw (battery saver mode)
- **Higher duty cycle** → More cooling, higher condensation rate

### Recommended Duty Cycle Settings

| Condition | Suggested Duty Cycle | Reason |
|-----------|---------------------|--------|
| High humidity (>70% RH) | 60–70% | Efficient condensation |
| Moderate humidity (50–70% RH) | 75–85% | More aggressive cooling needed |
| Low humidity (<50% RH) | Not recommended | Minimal water yield |
| Battery conservation mode | 40–50% | Extends runtime |

### PWM Frequency

Operate the PWM controller at ≥1 kHz to avoid audible noise from the Peltier module and reduce ripple heating effects.

---

## Assembly Guide

### Step 1: Prepare the Cold Side
- Attach the cold side of TEC1-12710 to the aluminum condensation plate using thermal paste.
- Seal all edges except the top condensation surface.

### Step 2: Prepare the Hot Side
- Attach the hot side of TEC1-12710 to the large aluminum heat sink using thermal paste.
- Mount the 12V fan on the heat sink for forced convection.

### Step 3: Assemble the Water Collection System
- Position the cold plate at an angle so condensed water drips into the collection tray.
- Attach silicone tubing to the tray outlet.

### Step 4: Wiring
- Connect the Peltier module to the PWM controller output.
- Connect fans directly to the 12V battery.
- Add a 15A fuse on the positive battery terminal.
- Install the toggle switch in series with the main power line.

### Step 5: Enclosure
- Mount all electronics in a waterproof enclosure.
- Ensure the cold plate is exposed to airflow and the hot side heat sink has ventilation.

### Step 6: Testing
- Set PWM to ~50% initially.
- Monitor temperatures — cold side should drop significantly within a few minutes.
- Check for condensation on the cold plate after 10–15 minutes in humid conditions.

---

## Performance

*(Add your measured results here after testing)*

| Metric | Value |
|--------|-------|
| Cold Side Temp (steady state) | ___ °C |
| Hot Side Temp (steady state) | ___ °C |
| Ambient Temp | ___ °C |
| Ambient Humidity | ___ % RH |
| Water Collected (per hour) | ___ mL/hr |
| PWM Duty Cycle Used | ___ % |
| Battery Current Draw | ___ A |

---

## Power Analysis

**TEC1-12710 at 70% duty cycle:**

| Parameter | Calculation |
|-----------|------------|
| Effective voltage | 12V × 0.70 = 8.4V |
| Approximate current | ~7A |
| Power consumption | ~58.8W |
| Battery capacity | 12V × 7.5Ah = 90Wh |
| Estimated runtime (Peltier only) | ~1.5 hours |

> For extended operation, consider a larger battery (e.g., 12V 20Ah) or solar charging.

---

## Project Images

| | |
|---|---|
| ![Full Assembly](images/full_assembly.jpg) | ![Cold Side](images/cold_side.jpg) |
| *Full Assembly* | *Cold Side / Condensation Plate* |
| ![Hot Side](images/hot_side.jpg) | ![PWM Controller](images/pwm_controller.jpg) |
| *Hot Side Heat Sink* | *PWM Controller Wiring* |

---

## Future Improvements

- [ ] Add Arduino/ESP32 for automatic PWM control based on DHT22 humidity sensor
- [ ] Solar panel integration for off-grid 24/7 operation
- [ ] Water quality filter (activated carbon + UV sterilization)
- [ ] Data logging (temperature, humidity, water yield)
- [ ] 3D printed enclosure design
- [ ] Larger cold plate with multiple TEC modules for higher yield

---

## Author

**Khalid**  
Electrical Engineering Student, CUET (Chittagong University of Engineering and Technology)  
IEEE CUET Student Branch

---

## License

This project is licensed under the MIT License — see [LICENSE](LICENSE) for details.

Free to use, modify, and share with attribution.
