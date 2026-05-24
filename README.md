# Mining 4.0: Digital Twin & Mesh Safety PoC

[![Industrial Safety](https://img.shields.io/badge/ISA--95-Compliant-blue.svg)](https://www.isa.org/standards-and-publications/isa-standards)
[![License: MIT](https://img.shields.io/badge/License-MIT-yellow.svg)](https://opensource.org/licenses/MIT)

## Overview
This repository contains a high-fidelity Proof-of-Concept for an **Autonomous Mesh Digital Twin** designed for hazardous, GPS-denied mining environments. It bridges the gap between field-level sensors and enterprise-level analytics using a secure, self-healing architecture.

## System Architecture
The system follows the ISA-95 Automation Pyramid:
1.  **Level 0 (Field):** ESP32-based mesh nodes for environmental sensing and SOS relay.
2.  **Level 1 (Edge):** Yocto-built industrial gateway with Hardware Root of Trust (TPM).
3.  **Data Truth:** Unified Namespace (MQTT Sparkplug B).

## Project Structure
- `/firmware`: ESP-Mesh (ESP-MDF) C code and Wokwi simulation profiles.
- `/gateway`: Yocto Project bitbake recipes (`meta-industrial-gateway`).
- `/docs`:
    - [ISA-95 Mapping](docs/ISA95_MAPPING.md)
    - [Mesh Topology & IPS](docs/MESH_TOPOLOGY.md)
    - [Security Standards](docs/SECURITY.md)
    - [Validation Strategy](docs/VALIDATION.md)

## Key Technical Features
- **Self-Healing Mesh:** Automatic parent-switching if a tunnel segment collapses.
- **GPS-Denied IPS:** RSSI-based localization for personnel tracking.
- **Secure Boot:** Chain of trust from hardware ROM to root filesystem.
- **Sparkplug B Integration:** Plug-and-play digital twin data modeling.

## Getting Started
1.  **Firmware:** Use the [Wokwi Diagram](firmware/diagram.json) to simulate node behavior.
2.  **Gateway:** Add the `meta-industrial-gateway` layer to your Yocto build environment.
3.  **Verification:** Follow the [Validation Guide](docs/VALIDATION.md).

---
*Authored by the Principal IIoT Hardware Architect.*
