cmake_minimum_required(VERSION 3.15)
project(EEGToolkit VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Option to build examples
option(BUILD_EXAMPLES "Build example programs" ON)

# Include directories
include_directories(${PROJECT_SOURCE_DIR}/include)

# Source files
set(SOURCES
    src/io/bdf_reader.cpp
    src/filters/butterworth.cpp
    src/spectral/fft.cpp
    src/spectral/power_spectrum.cpp
    src/artifacts/detector.cpp
    src/utils/signal_buffer.cpp
)

# Create library
add_library(eeg_toolkit STATIC ${SOURCES})

# Link EDFlib (you'll need to install this separately)
# On Ubuntu: sudo apt-get install libedf-dev
# Or download from: https://www.teuniz.net/edflib/
find_library(EDF_LIBRARY edf)
if(EDF_LIBRARY)
    target_link_libraries(eeg_toolkit ${EDF_LIBRARY})
else()
    message(WARNING "EDFlib not found. You'll need to install it or link manually.")
endif()

# Build examples
if(BUILD_EXAMPLES)
    add_subdirectory(examples)
endif()

# Installation
install(TARGETS eeg_toolkit DESTINATION lib)
install(DIRECTORY include/ DESTINATION include)
