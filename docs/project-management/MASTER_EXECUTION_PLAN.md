# Master Execution Plan — SETS December rebaseline

Effective 2026-12-01. Hard submission: 2027-06-01. Supersedes September planning dates; historical evidence remains in git. Targets are planning commitments, not evidence of completion.

## Scope and ownership
Three heterogeneous vessels: existing mechanically modified Boat 1 (B mapping provisional), new Robot A, and remaining inherited retrofit (C mapping provisional). Optional D and physical cross-domain SETS/SETS-Net are stretch. Omar owns CAD, all ANSYS simulations, mechanical design/fabrication and mechanisms. Aiham owns motor sizing for all boats, power, control, ROS 2/VRX, SETS, GIS, PCB, firmware, perception and Pi software. Joint physical trials, interfaces, evidence and report. No unverified task is marked complete. FAIL-002 power issue reported fixed 29 Nov (ESP fuse intact; undersized motor supply fuse); verify corrected protection and supervised retest before powered-water acceptance.

## Gates
| ID | Issue | Work package | Start | Target | Lead | Gate output |
|---|---|---|---|---|---|---|
| M1 | #3 | Requirements and fleet characterisation | 2026-08-24 | 2026-12-07 | Both | As-built Boat 1 parameter release; inventory remaining vessels; record FAIL-002 reported repair and pending verification; confirm mapping. |
| M2 | #4 | Mechanical hull and payload readiness | 2026-09-15 | 2027-02-28 | Omar | Boat 1 simulation 15 Dec, new build and retrofit design freeze 25 Jan, assembly 15 Feb, acceptance 28 Feb. |
| M3 | #5 | Power propulsion and embedded electrical integration | 2026-09-20 | 2027-02-28 | Aiham | Boat 1 motor sizing and readiness decision 21 Dec; other propulsion 24 Jan; PCB release 31 Jan, bring-up 21 Feb. |
| M4 | #6 | Single ASV autonomy perception and simulation | 2026-10-01 | 2027-02-28 | Aiham | VRX baseline 31 Dec; single-ASV control 10 Jan; YOLO/Pi and individual subsystem demos by 28 Feb. |
| M5 | #7 | SETS-M mechanical separation enclosure towing and shore service | 2026-12-01 | 2027-02-28 | Omar | Net/anti-wrap and attachment designs 17 Jan; fabrication 15 Feb; manual validated enclosure and towing by 28 Feb; optional cutter conditional. |
| M6 | #8 | Peer communication and common fleet state | 2026-12-01 | 2027-02-28 | Aiham | Versioned interfaces, STM32/SX1262 and peer bench verification. |
| M7 | #9 | SETS-Core decentralized enclosure transport and mission planning | 2026-12-01 | 2027-03-31 | Aiham | SETS v0.1 21 Dec; geospatial missions and multi-ASV simulation Jan; end-to-end sim 14 Feb; physical integration 31 Mar. |
| M8 | #10 | Fault-aware reconfiguration and service | 2027-01-01 | 2027-03-31 | Aiham | Tether-aware coordination and entanglement safety, SIL/HIL and physical safe abort verification. |
| M9 | #11 | Controlled experimental validation | 2026-12-01 | 2027-04-30 | Both | Early subsystem tests and April controlled waste/hyacinth/fault trials; optional ML ablations. |
| M10 | #12 | Representative Nile environment validation | 2027-04-01 | 2027-05-17 | Both | Approved site trials, repeat failures and final functional freeze 17 May; no unauthorized river operation. |
| M11 | #13 | Engineering book report poster viva and release | 2026-08-24 | 2027-06-01 | Both | Report and presentation ready 25 May; 26–31 May buffer; hard submission 1 Jun. |

Dependencies are exit/acceptance dependencies, not bans on parallel preparatory work. Test incrementally from December; core subsystem development freeze 28 Feb; integrated first mission 31 Mar; intensive controlled tests in April; final fixes and validation through 17 May; report complete 25 May. Never sacrifice safety for a calendar target.

## Execution rules
Evidence before freeze; branch/PR review and protected main; deterministic onboard safety independent of Pi/fleet; no mandatory shore PC, no ESP32 in final design, SX1262 directly on STM32, radar optional/outside baseline, ToF/LiDAR by role. One common auxiliary PCB with configurable interfaces and separate high-current power stages. Reuse existing datasets including FloW image-only; segmentation only where suitable labels exist. Do not claim validated density estimation without data. Reuse autopilot when justified; choose command ownership before PCB freeze. Net-assisted intact removal baseline; cutter/feed optional only if necessary and approved. Dock/service remains within scope with simplest safe shore handover. Physical fabrication, power and field tests require human approval. See SETS-CORE-v0.1.md and existing governance.

## Mechanical handoffs
4 Dec as-built CAD; 7 Dec mass/CG/inertia/geometry; 12 Dec CFD drag/current; 15 Dec structural load cases; 18 Dec stability; 21 Dec joint readiness. 24 Dec new requirements; 28 Dec inherited inspection; 31 Dec new concept; 3 Jan inherited CAD; 14 Jan detailed new design; 17 Jan retrofit/net/guard/release design; 24 Jan ANSYS + propulsion decisions; 25 Jan design freeze; 15 Feb all mechanical assembly; 28 Feb acceptance. Release incremental SDF/CAD data, thruster locations, draft, towpoint loads and mounting interfaces to Aiham.

## Control/electrical handoffs
14 Dec dynamics v0.1; 21 Dec propulsion preliminary decision and SETS specification; 31 Dec single VRX model; 10 Jan navigation baseline; 17 Jan coordination; 24 Jan PCB interfaces; 31 Jan PCB release and first enclosure simulation; 7 Feb dataset baseline; 14 Feb full SETS simulation; 21 Feb PCB bring-up; 28 Feb firmware/Pi and perception subsystem readiness. March SIL/HIL, individual and fleet tests. GIS Sentinel/QGIS Jan–Feb; use dated suspect polygons and local verification.
