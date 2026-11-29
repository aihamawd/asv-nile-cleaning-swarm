# Firmware

Baseline controller split:

- **Linux SBC:** ROS 2/perception/mission/fleet agent/logging.
- **STM32/autopilot-class controller:** real-time navigation/control, safety, auxiliaries, health I/O and SX1262 LoRa.

No ESP32 requirement.

## Legacy Boat 1 manual prototype

The repository also preserves the inherited Boat 1 ESP32/NRF24 Arduino sketches under:

`firmware/legacy_boat1_manual_prototype/`

They are **manual prototype and commissioning code only**. The RC transmitter was used to test inherited hardware and prove differential-thrust operation; it is **not** the intended I.D.R.A.K. control architecture. The actual project target remains autonomous operation using the Linux SBC + ROS 2 layer and STM32/autopilot-class real-time control.

## STM32 workflow

Use STM32CubeIDE / Programmer / Monitor where a custom STM32 target is selected. Instrument:

- propulsion/actuator commands;
- current/temperature/load/leak/jam;
- command age/sequence;
- failsafe reason/state;
- SX1262 packet counters and errors.

Low-level autopilot platform remains a design decision until the ArduPilot Boat/Pixhawk-class vs custom STM32 trade study closes.
