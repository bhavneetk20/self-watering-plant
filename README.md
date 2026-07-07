# Self-Watering Plant System

Automated irrigation built on an **Arduino UNO**: a soil-moisture sensor monitors dryness, and when moisture falls below a calibrated threshold the Arduino switches a **relay-driven water pump** — watering only when needed and stopping at optimal moisture. Individual project focused on home automation and sustainability.

![System showing Arduino UNO, relay module, soil moisture sensor, and water pump with plant irrigation setup](https://bhavneetkaur.com/assets/self-watering-plant-D6m-LXeq.png)

## How it works

```
Soil sensor (A0) ──> Arduino UNO ──> Relay (D7) ──> Water pump
                        │
                        └──> Serial log (reading, pump state)
```

- **Hysteresis control:** pump starts above the DRY threshold (650) and stops below the OPTIMAL threshold (450) — two separate set-points prevent rapid on/off cycling around a single trigger value
- **Safety cutoff:** the pump never runs more than 8 s continuously, protecting against overflow if the sensor fails or the reservoir is empty
- **Soak delay:** after each watering, the system waits 30 s for water to spread before re-evaluating

## Sensor calibration

Thresholds were calibrated by logging raw ADC readings in three conditions:

| Condition | Typical reading |
|---|---|
| Sensor in air | ~850–1000 |
| Dry soil | ~650–800 |
| Freshly watered soil | ~300–450 |

## Hardware

`Arduino UNO` · resistive soil-moisture sensor · 5 V relay module · submersible water pump + tubing · water reservoir

## Notes

> The sketch in this repo was reconstructed from the original project design (the original file was lost with an old laptop). The control logic, wiring, and calibration approach match the original build.
