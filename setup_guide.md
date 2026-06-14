# Assembly & Setup Guide

## Safety First

- The Peltier module draws up to **10A at 12V (120W)**. Use appropriately rated wiring (≥16 AWG).
- Always include a **15A fuse** on the positive battery terminal.
- Keep all wiring and connections away from the cold (wet) side of the assembly.
- Do not run the Peltier without a heat sink and fan on the hot side — it will burn out within seconds.

---

## Tools Required

- Screwdrivers (flat and Phillips)
- Wire stripper and crimping tool
- Multimeter
- Soldering iron (optional but recommended)
- Drill (for enclosure holes)
- Thermal paste applicator (spudger or old credit card)

---

## Step-by-Step Assembly

### Phase 1: Peltier Sandwich Assembly

1. Clean both sides of the TEC1-12710 with isopropyl alcohol.
2. Apply a thin, even layer of thermal paste to the **cold side**.
3. Press the aluminum condensation plate firmly onto the cold side.
4. Apply thermal paste to the **hot side**.
5. Press the large heat sink onto the hot side.
6. Secure with M3 bolts or strong thermal epoxy.

> ⚠️ The cold side label is typically the side with the wire leads on the bottom.

### Phase 2: Fan Mounting

1. Mount the large fan on the hot side heat sink to push air through the fins.
2. Mount the intake fan positioned to blow ambient air across the cold plate.

### Phase 3: Water Collection

1. Angle the cold plate assembly slightly (5–10°) so water runs toward one edge.
2. Position the collection tray directly below the drip edge.
3. Attach silicone tubing to the tray outlet for dispensing.

### Phase 4: Electrical Wiring

```
[Battery +] ──[Fuse 15A]──[Toggle Switch]──[PWM IN+]──[PWM OUT+]──[Peltier Red]
[Battery -] ──────────────────────────────[PWM IN-]──[PWM OUT-]──[Peltier Black]

[Battery +] ──[Fan 1 +]  (Hot side fan)
[Battery -] ──[Fan 1 -]

[Battery +] ──[Fan 2 +]  (Intake fan)
[Battery -] ──[Fan 2 -]
```

### Phase 5: Enclosure

1. Drill ventilation holes for the hot side heat sink.
2. Drill an inlet hole for the intake fan.
3. Mount the PWM controller and switch on the enclosure panel.
4. Route all wiring neatly inside.

---

## First Power-On Test

1. Set PWM duty cycle to **50%** before powering on.
2. Turn on main switch.
3. Within 30 seconds: hot side should become **warm**, cold side should become **cold**.
4. After 5–10 minutes in humid air: small water droplets should appear on the cold plate.
5. Gradually increase PWM if needed.

## Troubleshooting

| Symptom | Likely Cause | Fix |
|---------|-------------|-----|
| Both sides get warm | Peltier wired in reverse | Swap + and - connections |
| No cooling at all | Bad contact between TEC and plates | Reapply thermal paste |
| Very little condensation | Low ambient humidity or temp too low | Check DHT22 readings |
| Excessive battery drain | Too high PWM | Reduce duty cycle to 60–70% |
| Fan not spinning | Fan wiring loose | Check fan connections |
