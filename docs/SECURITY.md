# Security Architecture: Hardware Root of Trust

Industrial safety requires protection against both accidental failure and malicious tampering.

## 1. Hardware Security Module (HSM) / TPM
*   **Gateway:** The Yocto image includes `tpm2-tools` for integration with an OPTIGA™ TPM or similar.
*   **Key Storage:** Private keys for MQTT (Sparkplug B) TLS authentication are stored in the TPM, never exposed to the OS.

## 2. Secure Boot (Level 1 Gateway)
*   **Verified Boot:** The U-Boot bootloader verifies the signature of the Linux kernel and Device Tree before execution.
*   **Chain of Trust:** ROM -> SPL -> U-Boot -> Kernel -> Rootfs (dm-verity).

## 3. Firmware Integrity (Level 0 Mesh)
*   **Flash Encryption:** The ESP32 nodes use transparent flash encryption to prevent physical readout of the mesh credentials.
*   **Secure OTA:** Firmware updates are signed using Ed25519. The nodes reject any update that lacks a valid signature from the architectural "Golden Key."

## 4. Network Isolation
*   **SSID Hiding:** The mesh infrastructure does not broadcast its SSID to standard consumer devices.
*   **Traffic Shaping:** Iptables on the Gateway restrict mesh traffic strictly to the internal MQTT broker.
