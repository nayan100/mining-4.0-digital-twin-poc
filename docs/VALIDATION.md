# Validation Strategy (Industrial Verification)

This document provides the procedures to verify the system's compliance with safety and architectural standards.

## 1. Gateway Compliance (Yocto)
To verify the Yocto layer structure and recipe availability:
```bash
# From the poky directory
source oe-init-build-env
bitbake-layers add-layer ../meta-industrial-gateway
bitbake-layers show-recipes | grep industrial
```
*   **Success Criteria:** `industrial-gateway-image` appears in the recipe list.

## 2. Mesh Self-Healing Audit
Simulation via Wokwi:
1.  Load `firmware/diagram.json` and `firmware/src/main.c` into the Wokwi simulator.
2.  Start 3 instances.
3.  Manually "power off" the Parent node.
4.  **Success Criteria:** The remaining nodes log a `MESH_EVENT_PARENT_CONNECTED` with an updated depth within 5 seconds.

## 3. Security Handshake
Verify TPM presence on the Gateway:
```bash
tpm2_pcrread sha256:0,1,2,3
```
*   **Success Criteria:** Hash values are returned, confirming the Hardware Root of Trust is active.

## 4. ISA-95 Data Flow
Verify Sparkplug B payload arrival:
```bash
mosquitto_sub -h localhost -t "spBv1.0/MiningCorp/+/+/+"
```
*   **Success Criteria:** JSON payloads containing sensor data (CO2, Temp) are visible on the bus.
