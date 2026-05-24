SUMMARY = "Industrial Gateway Image for Mining 4.0"
DESCRIPTION = "A secure, minimal Linux image for edge processing in hazardous environments."
LICENSE = "MIT"

inherit core-image

# Core connectivity and processing
IMAGE_INSTALL += " \
    packagegroup-core-boot \
    packagegroup-core-full-cmdline \
    openssh \
    mosquitto \
    python3-paho-mqtt \
    iptables \
    tpm2-tools \
    libtss2 \
"

# Security: Hardware Root of Trust and Secure Boot
IMAGE_FEATURES += "ssh-server-openssh"

# Industrial Hardening
DISTRO_FEATURES:append = " virtualization seccomp systemd"
VIRTUAL-RUNTIME_init_manager = "systemd"
