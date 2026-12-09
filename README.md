# Embedded Multi-Zone Thermal Controller
HSI Project

## Overview

Development of a bare-metal embedded thermal management system for four independent server zones, running on an ARM Cortex-M3 architecture (QEMU – mps2-an385).

The system monitors temperature sensors, controls cooling fans and ensures real-time thermal regulation with integrated safety mechanisms.

## Features

- Multi-zone temperature monitoring and regulation (4 zones).
- Finite State Machines (FSM) for thermal management.
- PWM fan control and hardware interfacing (MMIO).
- UART communication (Legacy protocol).
- Modbus RTU communication.
- UDP telemetry and logging.
- Memory-safe bare-metal architecture.

## Technologies

- **Language:** C
- **Target:** ARM Cortex-M3
- **Emulator:** QEMU
- **Build:** GNU Arm Embedded Toolchain
- **Communication:** UART, Modbus RTU, UDP
- **Environment:** Bare-Metal (no OS, no libc)


## Status

Under development.
