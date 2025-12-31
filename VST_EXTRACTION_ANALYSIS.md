# C15 Audio Engine VST Extraction Analysis

## Executive Summary
Extracting the C15 Audio Engine (`projects/epc/audio-engine`) into a standalone VST plugin is technically feasible. The core DSP logic is encapsulated within the `dsp_host_dual` class, which operates on a sample-by-sample basis, aligning perfectly with standard VST architecture. However, the current "wrapper" (`C15Synth`) and infrastructure (`nltools`, `Glib`, `ALSA`) are deeply coupled to the embedded Linux environment and must be replaced with a platform-agnostic VST framework (JUCE).

## Architectural Decomposition

### 1. The Core (Keep)
*   **Component**: `dsp_host_dual`
*   **Location**: `projects/epc/audio-engine/src/synth/c15-audio-engine/dsp_host_dual.h`
*   **Role**: The DSP heart. It manages voice allocation, envelopes, filters, and state.
*   **Dependencies**:
    *   `c15_config.h`: Configuration constants (Polyphony, etc.).
    *   `parameter_list.h`: Generated list of all synth parameters.
    *   `nltools::msg`: Used for parameter update structs.
    *   Standard C++ libraries.
*   **Action**: "Transplant" this class. It needs minimal modification, primarily ensuring `nltools` dependencies are satisfied by a lightweight shim.

### 2. The Wrapper (Discard/Replace)
*   **Component**: `C15Synth` & `main.cpp`
*   **Location**: `projects/epc/audio-engine/src/`
*   **Role**: Initializes the engine, connects to ALSA, and handles IPC messaging via `nltools` and `Glib`.
*   **Issue**: Tightly coupled to Linux system calls (signals, ALSA) and the proprietary C15 IPC architecture.
*   **Action**: Replace with a `JUCE::AudioProcessor` that owns an instance of `dsp_host_dual`.

### 3. The Infrastructure (Shim)
*   **Component**: `nltools`
*   **Location**: `projects/shared/nltools/`
*   **Role**: Logging, Messaging, Threading.
*   **Issue**: Depends on `glibmm`, `libsoup`, and other Linux-specific libraries.
*   **Action**: Create a "mock" `nltools` header-only library for the VST build. This mock should provide:
    *   The Message Structs (e.g., `ModulateableParameterChangedMessage`)—these are just POD (Plain Old Data) types.
    *   A dummy `Log` class that redirects to the VST host console or stdout.

## Implementation Strategy

### Phase 1: Environment Setup
1.  **Initialize JUCE Project**: Create a new CMake-based JUCE project.
2.  **Asset Migration**: Copy `src/synth/c15-audio-engine/` and generated headers (`parameter_list.h`, `c15_config.h`) into the JUCE source tree.

### Phase 2: The "Shim" Layer (The Mockingbird)
The C15 engine expects to talk to `nltools`. We must fool it.
1.  **Mock Headers**: Create a directory `libs/nltools_mock`.
2.  **Mock Structs**: Define the parameter structs (e.g., `SinglePresetMessage`) exactly as they appear in the original `nltools`, but without the serialization logic—just the data fields.
3.  **Mock Logger**: Implement `nltools::Log::info()`, `warning()`, etc., to pipe output to `DBG()` in JUCE.

### Phase 3: The Integration Bridge
Create a `PluginProcessor.cpp` that acts as the translator.

| VST Domain | C15 Domain |
| :--- | :--- |
| `processBlock(buffer)` | Loop: `m_dsp->render()` |
| `processBlock(midi)` | `m_dsp->onKeyDown(...)` / `m_dsp->onKeyUp(...)` |
| `setParameter(id, val)` | Construct `ModulateableParameterChangedMessage`; Call `m_dsp->globalParChg(id, msg)` |
| `getStateInformation` | Serialize `m_dsp` state (complex, Phase 4) |

### Phase 4: Parameter Mapping (The Tedious Part)
The VST host needs to know about parameters to show knobs/automation.
*   **Input**: `parameter_list.h` (contains ~400 parameters with Names, IDs, Min, Max).
*   **Logic**: Write a parser or macro to iterate over `ParameterList` and create `juce::AudioParameterFloat` objects for each.
*   **Runtime**: When a `juce::AudioParameterFloat` changes, look up its ID and fire the C15 update function.

## Potential Risks
*   **Endianness/Architecture**: The C15 runs on ARM. The code uses `_mm_setcsr` (x86 specific) in some places for denormal flushing, but seemingly guarded. Verify SIMD usage.
*   **Memory Allocation**: Ensure `dsp_host_dual` does not allocate memory during `render()`. It seems to be designed for real-time, but verify no hidden `std::vector` resizes occur in the DSP loop.
*   **Dependencies**: Deeply nested includes might pull in more than expected. Isolate `dsp_host_dual.h` and check its include graph.

## Conclusion
This is a standard "Embedded to VST" porting job. The clean separation of `dsp_host_dual` makes it a high-confidence task. The main effort is building the shim layer to satisfy the engine's messaging expectations without pulling in the entire Linux OS stack.
