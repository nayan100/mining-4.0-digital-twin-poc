# Mesh Topology & GPS-Denied IPS

In underground mining, satellite-based GPS is unavailable. This project implements an **Indoor Positioning System (IPS)** leveraging the ESP-Mesh structure.

## Topology: Tree-Mesh Hybrid
*   **Root Node:** Connected to the Yocto Gateway via UART/Ethernet.
*   **Intermediate Nodes (Anchors):** Fixed-position nodes at known survey points.
*   **Leaf Nodes (Mobile):** Wearable sensors on personnel or assets.

## Self-Healing Mechanism
1.  **Parent Loss Detection:** If a node loses its parent (e.g., tunnel collapse), it immediately initiates a scan for the next highest signal strength (RSSI) neighbor with the same `MESH_ID`.
2.  **Emergency Relay:** SOS signals are prioritized in the MAC layer, allowing "Broadcast" pulses that bypass standard routing to reach the Gateway as fast as possible.

## Localization Logic
*   **RSSI Trilateration:** Mobile nodes calculate their approximate position relative to 3+ fixed Anchor nodes.
*   **Safety Geofencing:** If a mobile node enters a restricted "Blasting Zone," the mesh triggers a local haptic alert *before* the signal even reaches the surface.
