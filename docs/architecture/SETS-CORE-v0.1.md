# SETS-Core v0.1 — proposed protocol scope

Swarm Enclosure and Transport System: domain-independent mission coordination for collective manipulation. SETS-M is the physical marine adapter; SETS-Net is inter-group coordination stretch scope. No novelty or validation claim. This is a specification starting point, not implemented code.

## Mission state
DISCOVER → ASSESS → RECRUIT → FORM → ISOLATE (optional) → ENCLOSE → VERIFY → TRANSPORT → RELEASE → RECONFIGURE. Safety interrupts at every applicable state: HOLD, DEGRADE, ISOLATE_ACTUATOR, RECOVER, ABORT. Each transition requires explicit preconditions, acknowledgment/timeout, epoch and logged reason. Unknown rope/net fouling isolates the affected motor; bounded vegetation-only clearing requires validated conditions. Reallocate only after force/yaw, topology, tension and safety feasibility checks.

## Contract to specify
Identity, timestamp, frame, units, capability/force envelope, battery reserve, health, role, task/lease/epoch, pose/intent, target polygon, cage closure, towpoint/line geometry, tension, fault and acknowledgement. Compact LoRa packets (not raw imagery); ROS 2 local messages. No permanent master or mandatory shore computer. Local protection outranks mission commands. Versioning, sequence, stale-message handling and partition recovery are acceptance criteria.

## Physics adapter
Marine 3DOF Euler–Lagrange/Fossen model; added mass, water-relative drag, current/wind, bow wedge/mat interaction, net/towline forces, actuator allocation. Use measured thrust/torque/current, mat penetration and tow resistance, structural/tension limits, energy and uncertainty. Ground/aerial adapters only conceptual unless separately validated. Do not assume all forces share equally or that a 2D cage implies 3D capture.

## Minimum implementation
Three heterogeneous ASVs, satellite/GIS suspect polygons and local detection, capability-based patch size, cooperative separation/net enclosure, towing and safe release, loss/fouling handling. Validation: simulation, bench, HIL, single-boat and clean-water multi-boat trials, controlled waste and hyacinth, representative site if permitted. Log outcomes and failure evidence. SETS-Net and cross-domain physical deployment optional.
