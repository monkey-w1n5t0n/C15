# C15 Repository Guide for AI Agents

## Context
This repository contains the full firmware and software stack for the **Nonlinear Labs C15**, a high-end digital hardware synthesizer. The system is a hybrid distributed architecture involving a Linux PC, an embedded Linux ARM board, and real-time microcontrollers.

## Architectural Mental Model
When analyzing or modifying code, identify which "Node" you are working on:

1.  **EPC (Embedded PC)**: High-level Logic & DSP.
    -   **OS**: Custom Linux (NonLinux).
    -   **Context**: C++17, Standard Linux APIs (ALSA, Filesystem, Network).
    -   **Key Components**:
        -   `AudioEngine`: The "Ears". Real-time DSP. High CPU usage, optimized C++.
        -   `Playground`: The "Brain". State machine, Database (presets), Web Server. Event-driven (Glib MainLoop).
2.  **BBB (BeagleBone Black)**: Hardware Abstraction Layer.
    -   **OS**: Linux (ARM).
    -   **Context**: C++, Low-level Drivers (SPI, GPIO).
    -   **Key Components**:
        -   `BBBB` (Bridge): Translates "Parameter X changed" (from EPC) to "Update OLED Pixel Y" (to Hardware).
3.  **Microcontrollers (Playcontroller, Supervisor)**: Bare-metal/RTOS.
    -   **Context**: Embedded C/C++, Hardware Registers, Interrupts.

## Directory Map & Navigation

| Path | Component | Description |
| :--- | :--- | :--- |
| `projects/epc/audio-engine` | **Audio Engine** | **CRITICAL**. DSP code. Look for `PolySynth`, `VoiceAllocation`. |
| `projects/epc/playground` | **Playground** | **CRITICAL**. App logic. `Application.cpp` is the root. `PresetManager` handles data. |
| `projects/web` | **Web UI** | Meteor.js source. `client/` contains the Frontend logic. |
| `projects/bbb/bridge` | **Bridge** | Inter-processor comms. Look here for protocol definitions. |
| `projects/shared` | **Shared** | Definitions shared between EPC, BBB, and Microcontrollers. **Check here first** for protocol structs. |

## Coding Conventions
-   **Language**: C++17 is the standard for EPC/BBB code.
-   **Style**:
    -   Indent: 2 spaces.
    -   Braces: K&R or Allman (inconsistent, mimic local file).
    -   Naming: PascalCase for Classes, camelCase for methods/variables.
-   **Frameworks**:
    -   **Glib/GObject**: Heavily used in `Playground` and `BBBB` for signals, slots, and main loop.
    -   **Meteor**: Used for the Web Frontend.

## Critical Files
-   `projects/epc/playground/src/Application.h`: The central singleton for the main application.
-   `projects/epc/audio-engine/src/main.cpp`: Entry point for the DSP engine.
-   `projects/epc/playground/src/presets/PresetManager.cpp`: Core logic for handling synthesizer sounds.
-   `projects/shared/nltools/`: Utility library used across Linux components.

## Common Tasks for Agents
-   **Refactoring DSP**: Work strictly within `audio-engine`. Be mindful of real-time constraints (no memory allocation in audio thread!).
-   **Adding Parameters**: Requires changes in `Playground` (DB definition) AND `AudioEngine` (DSP implementation) AND `Shared` (IDs).
-   **UI Changes**:
    -   *Hardware UI (OLEDs)*: Modify `Playground` (logic) and `BBBB` (rendering/transmission).
    -   *Web UI*: Modify `projects/web`.

## Build System Nuances
-   The root `CMakeLists.txt` is a meta-project.
-   `DEV_PC=On` is your friend. It disables hardware-specific drivers and allows compiling core logic on a standard Linux container.
-   Do NOT attempt to run full system builds (OS image generation) unless explicitly asked; they require complex Docker setups. Focus on `Playground` and `AudioEngine` targets.

## Landing the Plane (Session Completion)

**When ending a work session**, you MUST complete ALL steps below. Work is NOT complete until `git push` succeeds.

**MANDATORY WORKFLOW:**

1. **File issues for remaining work** - Create issues for anything that needs follow-up
2. **Run quality gates** (if code changed) - Tests, linters, builds
3. **Update issue status** - Close finished work, update in-progress items
4. **PUSH TO REMOTE** - This is MANDATORY:
   ```bash
   git pull --rebase
   bd sync
   git push
   git status  # MUST show "up to date with origin"
   ```
5. **Clean up** - Clear stashes, prune remote branches
6. **Verify** - All changes committed AND pushed
7. **Hand off** - Provide context for next session

**CRITICAL RULES:**
- Work is NOT complete until `git push` succeeds
- NEVER stop before pushing - that leaves work stranded locally
- NEVER say "ready to push when you are" - YOU must push
- If push fails, resolve and retry until it succeeds
