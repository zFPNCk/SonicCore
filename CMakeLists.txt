
cmake_minimum_required(VERSION 3.22)

project(SonicCore
    VERSION 0.1.0
    DESCRIPTION "Open-Source Digital Guitar Processing Platform"
    LANGUAGES C CXX
)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# JUCE Framework
add_subdirectory(external/JUCE)

# Main application
juce_add_gui_app(SonicCore
    PRODUCT_NAME "SonicCore"
    COMPANY_NAME "SonicCore Project"
    BUNDLE_ID "com.soniccore.app"
    VERSION "0.1.0"
)

# Generate JuceHeader.h
juce_generate_juce_header(SonicCore)

# Application source files
target_sources(SonicCore
    PRIVATE
        src/main.cpp
        src/MainComponent.h
        src/MainComponent.cpp

        # Audio Engine
        src/AudioEngine/AudioEngine.h
        src/AudioEngine/AudioEngine.cpp

        # Noise Gate
        src/Effects/NoiseGate/NoiseGate.h
        src/Effects/NoiseGate/NoiseGate.cpp

        # Limiter
        src/Effects/Limiter/Limiter.h
        src/Effects/Limiter/Limiter.cpp

        # User Interface - Effect Browser
        src/UI/EffectBrowser/EffectBrowser.h
        src/UI/EffectBrowser/EffectBrowser.cpp
)

# JUCE configuration
target_compile_definitions(SonicCore
    PRIVATE
        JUCE_WEB_BROWSER=0
        JUCE_USE_CURL=0
)

# JUCE modules
target_link_libraries(SonicCore
    PRIVATE
        juce::juce_gui_extra
        juce::juce_audio_utils
)

if(MSVC)
    target_compile_options(SonicCore PRIVATE /W4)
endif()
