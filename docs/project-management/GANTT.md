# Gantt — 1 December 2026 rebaseline

Dates are targets; earlier history retained in git. Final deadline 2027-06-01.

```mermaid
gantt
    title SETS-M graduation roadmap
    dateFormat YYYY-MM-DD
    axisFormat %b %Y
    section Milestone gates
    M1 Requirements and fleet characterisation :m1, 2026-08-24, 2026-12-07
    M2 Mechanical hull and payload readiness :m2, 2026-09-15, 2027-02-28
    M3 Power propulsion and embedded electrical integration :m3, 2026-09-20, 2027-02-28
    M4 Single ASV autonomy perception and simulation :m4, 2026-10-01, 2027-02-28
    M5 SETS-M mechanical separation enclosure towing and shore service :m5, 2026-12-01, 2027-02-28
    M6 Peer communication and common fleet state :m6, 2026-12-01, 2027-02-28
    M7 SETS-Core decentralized enclosure transport and mission planning :m7, 2026-12-01, 2027-03-31
    M8 Fault-aware reconfiguration and service :m8, 2027-01-01, 2027-03-31
    M9 Controlled experimental validation :m9, 2026-12-01, 2027-04-30
    M10 Representative Nile environment validation :m10, 2027-04-01, 2027-05-17
    M11 Engineering book report poster viva and release :m11, 2026-08-24, 2027-06-01
    section Omar mechanical
    Boat 1 ANSYS and parameters :2026-12-01, 2026-12-18
    New design and inherited retrofit :2026-12-21, 2027-01-25
    Net and guards :2026-12-21, 2027-02-15
    Fabrication and retrofit :2027-01-25, 2027-02-15
    Mechanical acceptance :2027-02-16, 2027-02-28
    section Aiham control and electrical
    Motor sizing and readiness :2026-12-01, 2026-12-21
    SETS-Core and VRX :2026-12-01, 2027-02-28
    Satellite GIS :2027-01-01, 2027-02-28
    Universal PCB :2027-01-01, 2027-02-21
    YOLO and Pi software :2027-01-20, 2027-02-28
    STM32 firmware :2027-01-20, 2027-02-28
    section Both integration and submission
    Subsystem evidence :2026-12-01, 2027-02-28
    Integrated prototype :2027-03-01, 2027-03-31
    Controlled trials :2027-04-01, 2027-04-30
    Field trials and corrective tests :2027-04-01, 2027-05-17
    Functional freeze :milestone, 2027-05-17, 0d
    Report ready :milestone, 2027-05-25, 0d
    Submission :milestone, 2027-06-01, 0d
```

| ID | Issue | Work package | Start | Target | Lead | Gate output |
|---|---|---|---|---|---|---|
| M1 | #3 | Requirements and fleet characterisation | 2026-08-24 | 2026-12-07 | Both | As-built Boat 1 parameter release; inventory remaining vessels; record unresolved electrical FAIL-002 and mapping. |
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
