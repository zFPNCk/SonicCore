# SonicCore

### An Open-Source Digital Guitar Processing Platform

SonicCore is an independent open-source project focused on developing a digital guitar processing platform, combining real-time audio processing, digital effects, amplifier simulation, cabinet modeling and MIDI control.

The project aims to explore a flexible and modular architecture for guitar signal processing, starting with a desktop application and investigating the possibilities of future embedded hardware implementations.

**Status:** Early Development  
**Version:** 0.1.0  
**Platform:** Windows (initial development environment)  
**Language:** C++  
**Build System:** CMake

---

## Project Vision

The goal of SonicCore is to develop an independent platform for digital guitar processing, providing a modular foundation for building and managing guitar tones.

The project is inspired by the possibilities of modern multi-effects processors and open-source audio technologies.

Rather than focusing exclusively on a graphical interface, SonicCore aims to develop its own audio processing architecture, allowing individual components to evolve independently.

## Main Goals

- Real-time digital audio processing.
- Modular guitar effects architecture.
- Amplifier simulation.
- Impulse Response (IR) support.
- Neural Amp Modeler (NAM) integration research.
- Preset management.
- MIDI control and communication.
- Desktop application with a graphical interface.
- Hardware architecture research.

## Architecture

SonicCore is planned around independent modules:

| Module | Responsibility |
|---|---|
| Audio Engine | Real-time audio processing |
| Effects Engine | Digital guitar effects |
| Amp Engine | Amplifier simulation |
| Cabinet Engine | IR and cabinet processing |
| MIDI Engine | MIDI communication and control |
| Preset System | Preset creation and management |
| User Interface | Graphical application and controls |
| Hardware Abstraction | Hardware-specific integration |

This modular approach is intended to make the platform easier to maintain, expand and adapt to different environments.

## Technology Stack

The project is being developed using:

- **C++** — Core development language.
- **CMake** — Build system and project configuration.
- **JUCE** — Planned framework for audio applications and DSP.
- **Git** — Version control.
- **Visual Studio / MSVC** — C++ compilation toolchain.

Additional technologies may be introduced as development progresses.

## Development Roadmap

### Phase 1 — Project Foundation
- [x] Initial repository structure.
- [x] CMake configuration.
- [x] C++ compiler setup.
- [x] First executable prototype.
- [ ] JUCE integration.

### Phase 2 — Desktop Audio Engine
- [ ] Audio device detection.
- [ ] Audio input and output.
- [ ] Real-time audio processing.
- [ ] Basic DSP architecture.
- [ ] Initial graphical interface.

### Phase 3 — Effects Processing
- [ ] Noise Gate.
- [ ] Equalizer.
- [ ] Overdrive and Distortion.
- [ ] Modulation effects.
- [ ] Delay and Reverb.

### Phase 4 — Advanced Processing
- [ ] Amplifier simulation.
- [ ] Impulse Response loading.
- [ ] NAM compatibility research.
- [ ] Advanced signal routing.

### Phase 5 — Platform Expansion
- [ ] Preset management improvements.
- [ ] MIDI integration.
- [ ] Hardware compatibility research.
- [ ] Embedded platform feasibility study.

*Roadmap items represent development goals, not currently available features.*

## Hardware Research

One of the project's research directions involves studying digital multi-effects hardware architectures, including the Sonicake Smart Box (QME-20).

This research aims to understand hardware limitations, audio processing capabilities, memory requirements and possible integration approaches.

SonicCore is an independent project. It does not currently provide custom firmware or confirmed compatibility with the Sonicake Smart Box.

## Open-Source Philosophy

SonicCore aims to be developed independently, with an emphasis on:

- Original and maintainable code.
- Modular architecture.
- Technical documentation.
- Transparency in development.
- Community collaboration.
- Respect for third-party licenses and intellectual property.

## Contributing

Contributions, suggestions and technical discussions will be welcome as the project matures.

Areas of interest include:

- Digital Signal Processing (DSP).
- C++ audio development.
- Guitar effects modeling.
- Audio hardware research.
- Embedded systems.
- Software architecture.

## Project Status

SonicCore is currently in its initial development stage.

The first milestone is establishing a working desktop application and building the foundations of its audio engine.

More information, documentation and development updates will be added as the project progresses.

---

**SonicCore — Building an independent platform for digital guitar processing.**