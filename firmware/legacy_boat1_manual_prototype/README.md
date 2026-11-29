# Inherited Boat 1 manual prototype firmware

> **Status: MANUAL PROTOTYPE / TEST CODE — NOT THE FINAL I.D.R.A.K. AUTONOMOUS CONTROL SOFTWARE**

These Arduino sketches are retained as engineering evidence from commissioning the inherited Boat 1 hardware. Their purpose is to prove that the inherited propulsion, radio, camera and display hardware can be exercised safely enough for controlled prototype tests.

## Architecture boundary

The **actual I.D.R.A.K. system is autonomous**.

The target project architecture remains:

- Linux SBC running ROS 2 for perception, mission logic, navigation/fleet coordination and logging.
- STM32 or autopilot-class real-time controller for propulsion/control, safety, health I/O and fleet radio.
- Autonomous navigation and cooperative enclosing/towing behaviour.

The RC transmitter in this folder is **not** the intended operational control method. It is only a manual commissioning/proof-of-concept interface for inherited hardware.

## Included sketches

| Path | Prototype purpose | Final-system status |
| --- | --- | --- |
| `Boat_Receiver_OPERATIONAL/Boat_Receiver_OPERATIONAL.ino` | Manual proof of differential thrust through the inherited ESP32 + NRF24 + Cytron MDD10A hardware; includes arming and radio-loss failsafe behaviour. | Prototype only; replaced by autonomous real-time control architecture. |
| `RC2_Joystick_RSW_ARM/RC2_Joystick_RSW_ARM.ino` | Temporary one-stick manual transmitter used while commissioning the inherited RC hardware. | Prototype only; **RC is not the final control architecture.** |
| `ESP32CAM_Boat/ESP32CAM_Boat.ino` | Wi-Fi JPEG preview used to exercise the inherited ESP32-CAM. | Commissioning aid only; final perception belongs to the Linux SBC/ROS 2 stack. |
| `RC1_TFT_Display/RC1_TFT_Display.ino` | Handheld TFT camera-preview test. | Commissioning aid only; not required by the autonomous system. |

The receiver/transmitter sketches include a local copy of `protocol.h` so the manual test pair is reproducible.

## Provenance

The propulsion test pair comes from the Boat 1 November 2026 commissioning set:

- `Commissioning/Boat_Receiver_OPERATIONAL/Boat_Receiver_OPERATIONAL.ino`
- `Commissioning/RC2_Joystick_RSW_ARM/RC2_Joystick_RSW_ARM.ino`

The camera/display sketches come from the Boat 1 revival workspace used during inherited-hardware testing.

Only explanatory header comments were added when archiving them here. The control logic itself was not intentionally changed.

## Safety / limitations

These files document prototype work; they do **not** certify the boat for unrestricted operation.

- Manual RC operation does not prove autonomous navigation.
- Compile success does not prove waterproofing, radio range, safe high-current wiring or field reliability.
- The inherited Boat 1 later experienced a dual-fuse power-loss incident during in-water testing; power protection must be resolved before further loaded propulsion tests.
- A software disarm is not a substitute for a physical emergency power disconnect.
- The RC path should not be expanded into the final architecture merely because it exists here.

For the final control architecture, see the parent `firmware/README.md`.
