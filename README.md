# Mini Automotive ECU Platform

An AUTOSAR-inspired mini ECU platform for practicing embedded automotive software engineering.

This project is **not AUTOSAR-compliant**. It is a home-learning platform designed to build practical skills in embedded C, RTOS concepts, CAN communication, UDS diagnostics, simplified DEM behavior, safety mechanisms, Linux tester tools, debugging, documentation, and cybersecurity hardening.

## Project Goal

The goal is to build one integrated embedded system where core automotive software concepts interact with each other, instead of studying them as isolated topics.

The final platform should demonstrate:

- clean embedded C modules;
- static allocation and memory-safe APIs;
- unit-tested utility modules;
- CAN signal packing and unpacking;
- RTOS task design;
- UDS diagnostic services;
- simplified DTC and DEM behavior;
- safety monitoring;
- Linux-based tester tools;
- fault injection;
- debugging evidence;
- architecture documentation;
- basic cybersecurity hardening.

## High-Level Architecture

```text
PC / Linux Tester
    |
SocketCAN / USB-CAN
    |
Evaluation Board running RTOS
    |
Application + Communication + Diagnostics + Safety Logic
```

## Firmware Architecture

```text
Application Layer
    |
RTE-like API
    |
COM-like Signal Layer
    |
UDS / DEM / Safety Modules
    |
CAN Abstraction
    |
Driver / Hardware Abstraction
```

## Repository Structure

```text
mini-automotive-ecu/
├── firmware/
│   ├── app/
│   ├── common/
│   ├── rte_like/
│   ├── com/
│   ├── uds/
│   ├── dem/
│   ├── safety/
│   ├── os/
│   ├── drivers/
│   └── tests/
│
├── tools/
│   ├── uds_tester/
│   ├── can_sender/
│   ├── fault_injection/
│   └── trace_analysis/
│
├── docs/
│   ├── requirements/
│   ├── architecture.md
│   ├── task_model.md
│   ├── can_matrix.md
│   ├── uds_services.md
│   ├── dtc_matrix.md
│   ├── safety_concept.md
│   ├── cybersecurity_notes.md
│   ├── debugging_notes.md
│   └── lessons_learned.md
│
├── README.md
├── .gitignore
└── LICENSE
```

## Folder Overview

### `firmware/`

Embedded ECU software.

| Folder | Purpose |
|---|---|
| `app/` | Application-level ECU behavior. |
| `common/` | Reusable embedded C utilities such as ring buffer, CRC, parser, queue, timeout manager, and state machine helpers. |
| `rte_like/` | Simplified RTE-style interface between application and lower-level modules. |
| `com/` | CAN signal packing, unpacking, timeout monitoring, alive counter checks, and checksum/CRC handling. |
| `uds/` | Simplified UDS diagnostic server. |
| `dem/` | Simplified Diagnostic Event Manager and DTC handling. |
| `safety/` | Safety monitoring, degraded mode, safe-state transitions, and watchdog supervision. |
| `os/` | RTOS task model, queues, timers, event flags, and scheduling abstraction. |
| `drivers/` | Hardware abstraction for CAN, UART, GPIO, timers, watchdog, and board support. |
| `tests/` | Firmware unit tests and module-level tests. |

### `tools/`

Linux-side tester and debugging tools.

| Folder | Purpose |
|---|---|
| `uds_tester/` | Scripts for sending UDS diagnostic requests. |
| `can_sender/` | Scripts for sending simulated CAN messages. |
| `fault_injection/` | Scripts for injecting CAN, UDS, CRC, alive-counter, and timeout faults. |
| `trace_analysis/` | Scripts for analyzing CAN traces, timing logs, and test results. |

### `docs/`

Project documentation and engineering evidence.

| File / Folder | Purpose |
|---|---|
| `requirements/` | Feature-level requirements. |
| `architecture.md` | Software architecture and module responsibilities. |
| `task_model.md` | RTOS tasks, timing, priorities, queues, and events. |
| `can_matrix.md` | CAN messages, IDs, signals, scaling, offsets, counters, and CRC/checksum. |
| `uds_services.md` | Supported UDS services, request formats, positive responses, NRCs, sessions, and security rules. |
| `dtc_matrix.md` | Event IDs, DTC IDs, debounce rules, pending/confirmed status, and clear behavior. |
| `safety_concept.md` | Safety mechanisms, monitored faults, degraded mode, and safe-state behavior. |
| `cybersecurity_notes.md` | Diagnostic access restrictions, rate limiting, input validation, fuzzing, and threat model notes. |
| `debugging_notes.md` | Root-cause notes, bugs, traces, fixes, and lessons from debugging. |
| `lessons_learned.md` | High-level learning log and project reflections. |

## Milestones

The project is developed in three stages.

### Junior Milestone: Foundation Version

Goal:

```text
Build clean, tested, portable embedded C modules.
```

Scope:

- ring buffer;
- static queue;
- CRC/checksum;
- byte parser;
- signal packing/unpacking;
- basic state machine;
- timeout manager;
- unit tests;
- basic documentation;
- one basic CAN message definition.

Evidence:

```text
Reusable embedded C modules with static allocation, bounds checking, signal packing, and basic documentation.
```

### Mid-Level Milestone: Working ECU Simulator Version

Goal:

```text
Integrate modules into a working RTOS-based ECU simulator.
```

Scope:

- RTOS tasks;
- queues and event flags;
- cyclic CAN messages;
- VehicleStatusMsg, BatteryStatusMsg, and FaultStatusMsg;
- UDS services 0x10, 0x22, 0x19, 0x14, and 0x3E;
- basic NRC handling;
- simplified DEM;
- basic Linux tester scripts;
- architecture, CAN, UDS, DTC, and task documentation.

Evidence:

```text
Small RTOS-based ECU simulator with CAN communication, UDS diagnostics, simplified DTC handling, Linux tester scripts, and system documentation.
```

### Senior Milestone: Robust Integrated System Version

Goal:

```text
Build a robust, fault-injectable, documented embedded system.
```

Scope:

- CAN timeout monitoring;
- alive counter monitoring;
- CRC monitoring;
- plausibility checks;
- watchdog supervision;
- safe-state transition;
- degraded mode;
- diagnostic event reporting;
- advanced UDS behavior;
- security access mock;
- routine control mock;
- response pending simulation;
- fault injection scripts;
- cybersecurity hardening;
- timing tests;
- debugging evidence;
- architecture decisions.

Evidence:

```text
Integrated Mini Automotive ECU Platform with safety, diagnostics, fault injection, Linux tester tools, cybersecurity hardening, and root-cause documentation.
```

## Development Rules

Firmware code should follow these rules:

- no dynamic allocation in firmware modules;
- fixed-size buffers;
- explicit ownership;
- pointer validation;
- bounds checking;
- explicit error codes;
- no hidden global state unless justified;
- no unsafe raw struct casting for communication payloads;
- compiler warnings should be treated seriously;
- every module should have tests;
- documentation should be updated with each feature.

## Feature Traceability

Each feature should follow this trace:

```text
Requirement
    -> Design
    -> Code
    -> Test
    -> Fault Injection
    -> Debug Note
```

Example:

```text
Requirement:
    REQ-SAF-001: VehicleStatusMsg timeout detection

Design:
    DES-SAF-001

Code:
    safety_monitor.c
    dem.c
    can_monitor.c

Test:
    TST-SAF-001-01

Fault Injection:
    inject_can_timeout.py

Debug Note:
    NOTE-SAF-001
```

## Planned CAN Message Example

```text
VehicleStatusMsg
CAN ID: 0x120
Cycle: 100 ms
Payload: 8 bytes

Signals:
    vehicle_speed
    ignition_status
    alive_counter
    checksum
```

This message will be used first for signal packing/unpacking and later for timeout, alive-counter, checksum, and safety monitoring experiments.

## Planned UDS Services

The diagnostic server will gradually support:

```text
0x10 Diagnostic Session Control
0x22 Read Data By Identifier
0x19 Read DTC Information
0x14 Clear Diagnostic Information
0x27 Security Access mock
0x31 Routine Control mock
0x3E Tester Present
```

Initial NRCs:

```text
0x11 Service Not Supported
0x12 SubFunction Not Supported
0x13 Incorrect Message Length Or Invalid Format
0x22 Conditions Not Correct
0x31 Request Out Of Range
0x33 Security Access Denied
0x78 Response Pending
```

## Build and Test

Build system is not finalized yet.

Initial plan:

```text
Host-side GCC build for portable C modules and unit tests first.
Target-board build will be added later when RTOS and hardware integration start.
```

Expected first test command later:

```bash
make test
```

or:

```bash
cmake -S . -B build
cmake --build build
ctest --test-dir build
```

## Hardware Plan

Recommended hardware:

```text
STM32 Nucleo board
CAN transceiver module
USB-CAN adapter
Linux PC
```

Optional tools:

```text
Logic analyzer
Oscilloscope
Raspberry Pi
```

If CAN hardware is not available at the beginning, development can start with host-side tests and software simulation. Hardware CAN should be added later.

## Git Workflow

Use small feature branches:

```text
main
feature/ring-buffer
feature/crc8
feature/static-queue
feature/vehicle-status-pack-unpack
feature/uds-session-control
feature/dem-basic-events
```

Commit style:

```text
Add fixed-size ring buffer interface
Implement fixed-size ring buffer
Add ring buffer unit tests
Document ring buffer requirements
```

Avoid large vague commits such as:

```text
update project
fix code
many changes
```

## Roadmap

Recommended implementation order:

1. Fixed-size ring buffer
2. CRC/checksum
3. Static queue
4. Byte parser
5. Signal packing/unpacking
6. Basic state machine
7. Timeout manager
8. VehicleStatusMsg pack/unpack
9. RTOS task model
10. CAN communication layer
11. UDS diagnostic server
12. Simplified DEM
13. Safety monitoring
14. Linux tester tools
15. Fault injection
16. Cybersecurity hardening
17. Debugging and architecture evidence

## License

This project is intended for learning and portfolio demonstration.

Recommended license:

```text
Apache License 2.0
```
