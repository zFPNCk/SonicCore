# SonicCore

### An Open-Source Digital Guitar Processing Platform

SonicCore is an independent open-source project focused on developing a digital guitar processing platform, combining real-time audio processing, guitar effects, amplifier simulation, cabinet modeling, and a flexible software architecture.

The project explores how modern audio processing technologies can be brought together to create a flexible, extensible, and accessible guitar processing environment.

SonicCore is being developed from the ground up, with an initial focus on desktop software and long-term research into dedicated hardware possibilities.

---

## Project Vision

The vision behind SonicCore is to create a modular digital guitar processing platform capable of handling the entire signal chain, from the instrument's input to the final processed audio output.

Rather than building a conventional collection of guitar effects, SonicCore aims to establish a flexible processing architecture where individual components can evolve independently.

The long-term goal is to provide an environment for guitarists, developers, and audio enthusiasts to experiment with digital guitar processing technologies.

## Core Objectives

- Develop a real-time digital audio processing engine.
- Implement a modular guitar effects architecture.
- Explore amplifier and cabinet simulation technologies.
- Support Impulse Response (IR) processing.
- Research Neural Amp Modeler (NAM) integration.
- Implement preset management and MIDI control.
- Explore potential dedicated hardware implementations.
- Maintain an open-source and community-oriented development model.

---

## Technology Stack

| Technology | Purpose |
|---|---|
| C++20 | Core application and audio processing |
| CMake | Build system and project configuration |
| JUCE 6.0.8 | Desktop application framework and audio infrastructure |
| Visual Studio 2026 | Windows development environment |
| Git | Version control |

The technology stack may evolve as the project develops.

---

## Architecture

SonicCore is being designed around independent modules to support maintainability, extensibility, and future development.

The planned architecture includes:

| Module | Responsibility |
|---|---|
| User Interface | Desktop application and user interaction |
| Audio Engine | Real-time audio input, processing, and output |
| Effects Engine | Guitar effects and signal processing |
| Amp Engine | Amplifier simulation |
| Cabinet Engine | Cabinet simulation and IR processing |
| MIDI Engine | External MIDI control |
| Preset System | Preset creation, storage, and management |
| Hardware Research | Exploration of dedicated hardware possibilities |

The Audio Engine is the first processing module being developed. Other modules will be introduced as the project evolves.

---

## Current Development Status

SonicCore is in its early development stage. The initial desktop application and a basic audio processing foundation are now implemented.

### Implemented

- Initial CMake project configuration.
- JUCE framework integration as a Git submodule.
- Initial desktop GUI application.
- Audio device management through JUCE.
- Audio input and output device configuration.
- Input channel selection:
  - Input 1
  - Input 2
  - Both inputs
- Basic input signal level monitoring.
- Initial Audio Engine implementation.
- Audio pass-through functionality with selectable input channels.
- Separation of audio processing logic from the main GUI component.

### In Development

- Improving the real-time audio processing architecture.
- Establishing the foundation for a modular DSP effects chain.
- Preparing the processing pipeline for guitar effects.

### Planned

- Noise Gate.
- Equalizer.
- Overdrive and Distortion.
- Chorus, Delay, and Reverb.
- Amplifier simulation.
- Cabinet simulation and IR loading.
- NAM integration research.
- MIDI control.
- Preset management.
- Hardware feasibility research.

**Current limitation:** SonicCore can receive audio from an audio interface, monitor input levels, and route the selected input to the output through a basic pass-through implementation. Guitar effects and tone processing have not yet been implemented.

---

## Getting Started

### Requirements

To build SonicCore on Windows, you will need:

- Windows 10 or later.
- Git.
- CMake 3.22 or later.
- Visual Studio with C++ desktop development tools.
- Windows SDK.

### Clone the Repository

```bash
git clone --recurse-submodules https://github.com/zFPNCk/SonicCore.git
cd SonicCore
```

If you have already cloned the repository without its submodules:

```bash
git submodule update --init --recursive
```

### Configure the Project

```bash
cmake -S . -B build -G "Visual Studio 18 2026" -A x64
```

### Build

```bash
cmake --build build --config Debug
```

### Run

The generated executable is located at:

```text
build/SonicCore_artefacts/Debug/SonicCore.exe
```

---

## Repository Structure

```text
SonicCore/
│
├── external/
│   └── JUCE/                    # JUCE framework submodule
│
├── src/
│   ├── AudioEngine/
│   │   ├── AudioEngine.h        # Audio engine interface
│   │   └── AudioEngine.cpp      # Audio processing implementation
│   │
│   ├── main.cpp                 # Application entry point
│   ├── MainComponent.h          # Main GUI component
│   └── MainComponent.cpp        # GUI and audio device integration
│
├── CMakeLists.txt
├── .gitmodules
├── .gitignore
└── README.md
```

The repository structure will expand as new processing modules and application features are implemented.

---

## Development Roadmap

| Stage | Focus | Status |
|---|---|---|
| 01 | Project foundation | Completed |
| 02 | JUCE desktop application | Completed |
| 03 | Audio device management and input monitoring | Completed |
| 04 | Initial Audio Engine and pass-through | Completed |
| 05 | Modular DSP processing architecture | In Progress |
| 06 | Initial guitar effects | Planned |
| 07 | Amplifier and cabinet simulation | Planned |
| 08 | IR and NAM research | Planned |
| 09 | Presets and MIDI | Planned |
| 10 | Hardware research | Planned |

The roadmap is subject to change as technical research and development progress.

---

## Hardware Research

In addition to desktop development, SonicCore includes a long-term research direction focused on dedicated digital guitar processing hardware.

This research explores:

- Embedded audio processing architectures.
- DSP and processor capabilities.
- Audio codec technologies.
- Real-time processing constraints.
- Hardware/software integration.

Hardware compatibility and custom firmware development are research topics only. No third-party device compatibility is currently guaranteed.

---

## Open Source Philosophy

SonicCore is intended to be an open-source project developed through experimentation, documentation, and community collaboration.

The project values:

- Modular and maintainable code.
- Technical transparency.
- Clear documentation.
- Respect for third-party licenses.
- Reproducible development processes.
- Community contributions.

---

## Contributing

Contributions, technical discussions, suggestions, and ideas are welcome as the project matures.

Potential contribution areas include:

- Digital Signal Processing (DSP).
- Audio software architecture.
- Guitar effects development.
- Amplifier and cabinet modeling.
- MIDI integration.
- Embedded audio research.
- Documentation and testing.

Please open an issue before starting substantial changes so development efforts can remain coordinated.

---

## License

The project license has not yet been selected.

A license will be added before establishing the project's contribution and redistribution terms.

---

**SonicCore — Exploring the future of open-source digital guitar processing.**