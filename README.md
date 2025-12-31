# C15 Synthesizer Firmware

The C15 is a high-performance digital hardware synthesizer developed by Nonlinear Labs. This repository contains the complete firmware stack, ranging from low-level microcontroller code to high-level web interfaces and DSP algorithms.

## System Architecture

The C15 system is a distributed embedded system consisting of four main computational nodes:

1.  **EPC (Embedded PC)**: The central brain.
    -   **Hardware**: Intel x86_64 NUC-like embedded PC running a custom Linux OS (AudioPhile Linux / NonLinux).
    -   **Role**: Runs the core DSP (Audio Engine) and the main application logic (Playground).
    -   **Key Software**:
        -   `Audio Engine`: C++ application handling real-time audio synthesis via **ALSA**.
        -   `Playground`: C++ application (Glib/libsoup) managing presets, settings, and serving the Web UI.
        -   `Web UI`: A Meteor.js based web application for remote control and display.

2.  **BBB (BeagleBone Black)**: The I/O Hub.
    -   **Hardware**: BeagleBone Black (ARM Cortex-A8).
    -   **Role**: Acts as a bridge between the high-level EPC and the low-level hardware sensors/displays.
    -   **Key Software**:
        -   `BBBB (BeagleBone Black Bridge)`: C++ application translating messages between the EPC (via Network/IPC) and hardware peripherals (via SPI/ESPI).

3.  **Playcontroller**: Real-time Input Processor.
    -   **Hardware**: NXP LPC43xx Microcontroller (Dual-core ARM Cortex-M4/M0).
    -   **Role**: Scans the keybed, ribbon controllers, and other performance sensors with ultra-low latency.
    -   **Communication**: Connects to the BBB via a high-speed interface (likely SPI/ESPI).

4.  **Supervisor**: Power & Health Manager.
    -   **Hardware**: Dedicated Microcontroller (Atmel/Microchip).
    -   **Role**: Manages power sequencing, system health monitoring, and wake/sleep cycles.

## Directory Structure

### `projects/` - Source Code
*   **`epc/`**: Software running on the Embedded PC.
    *   `audio-engine/`: Core DSP synthesis engine (C++, ALSA).
    *   `playground/`: Main system application (C++, Glib, Libsoup). Handles presets, parameters, and HTTP server.
*   **`bbb/`**: Software running on the BeagleBone Black.
    *   `bridge/`: The `BBBB` application bridging network and hardware buses.
    *   `espi-driver/`: Linux kernel drivers for custom hardware communication (ESPI).
    *   `midi-over-ip/`: Network MIDI handling.
*   **`playcontroller/`**: Firmware for the LPC43xx microcontroller.
    *   `firmware/`: Main firmware source.
*   **`web/`**: The Web Interface source code.
    *   `client/`: Meteor.js client code.
*   **`supervisor/`**: Firmware for the power supervisor microcontroller.
*   **`shared/`**: Common C++ libraries and definitions shared across platforms.

### `build-tools/` - Infrastructure
Scripts and configuration for building the various OS images, Docker containers, and update packages.
*   `bbb/`: Docker context for building the BBB OS.
*   `epc/`: Docker context for building the EPC OS (NonLinux).

## Build & Development

The project uses **CMake** as the primary build system, heavily relying on **Docker** to provide consistent build environments for the different target architectures (x86_64, ARM).

### Prerequisites
*   Linux Host (Ubuntu recommended)
*   Docker & Docker Compose
*   `git`, `cmake`, `g++` (for host builds)

### Basic Build Command
To build the software for the host machine (e.g., for testing `Playground` logic or `Audio Engine` DSP):

```bash
mkdir build && cd build
cmake -DDEV_PC=On -DBUILD_PLAYGROUND=On -DBUILD_AUDIOENGINE=On ../
make -j$(nproc)
```

### Full System Build
Building the complete OS images and update packages is complex and requires building specific Docker containers. Refer to `build-tools/README.md` (if available) or the existing build scripts in `build-tools/` for details.

### Key CMake Options
*   `-DDEV_PC=On`: Configures build for a local developer machine (simulating hardware).
*   `-DBUILD_EPC=On`: Enables EPC-specific build targets.
*   `-DBUILD_BBB=On`: Enables BBB-specific build targets (requires cross-compilation Docker).