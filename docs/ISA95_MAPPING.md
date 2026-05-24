# ISA-95 Functional Mapping: Mining 4.0 Digital Twin

This document outlines how the mesh-to-gateway architecture aligns with the **ISA-95 Enterprise-Control System Integration** standard.

## Level 0: Physical Process (Physical Layer)
*   **Asset:** Mining Face / Excavation Zone.
*   **Infrastructure:** ESP32 Mesh Safety Nodes.
*   **Responsibility:** Raw telemetry collection (Methane, Carbon Monoxide, Vibration) and SOS pulse emission.

## Level 1: Sensing and Manipulation (Control Layer)
*   **Infrastructure:** Industrial Gateway (Yocto Linux).
*   **Logic:** Edge filtering, threshold-based local alerts (e.g., triggering sirens via relay), and protocol translation.

## Level 2: Monitoring and Supervision (SCADA Layer)
*   **Infrastructure:** Unified Namespace (MQTT Sparkplug B).
*   **Function:** Real-time state representation of the mine. Every sensor node is a "point" in the namespace.

## Level 3: Manufacturing Operations Management (MES Layer)
*   **Infrastructure:** Digital Twin Engine.
*   **Function:** Personnel tracking, shift safety auditing, and historical analysis of "Near Miss" events.

## Level 4: Business Planning & Logistics (ERP Layer)
*   **Function:** Integration with enterprise safety compliance reporting and maintenance scheduling based on equipment health data relayed via the mesh.
