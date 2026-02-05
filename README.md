# EEG Signal Processing Toolkit

A modular C++ library for EEG signal processing - built from scratch to learn DSP algorithms!

## Features (To Be Implemented!)

- ✅ BDF/EDF file reading (using EDFlib)
- 🔨 Butterworth IIR filters (bandpass, lowpass, highpass)
- 🔨 Fast Fourier Transform (Cooley-Tukey algorithm)
- 🔨 Power spectral density & band power calculation
- 🔨 Artifact detection (amplitude, gradient, flatline)

🔨 = You get to implement these!

## Project Structure

```
eeg_toolkit/
├── include/              # Header files with interfaces
│   ├── signal_buffer.h   # Data container (✅ implemented)
│   ├── bdf_reader.h      # File I/O (✅ implemented)
│   ├── butterworth.h     # Filter interface (🔨 TODO)
│   ├── fft.h            # FFT interface (🔨 TODO)
│   ├── power_spectrum.h  # Spectral analysis (🔨 TODO)
│   └── artifact_detector.h # Artifact detection (🔨 TODO)
├── src/                 # Implementation files
│   ├── utils/           # SignalBuffer implementation
│   ├── io/              # BDF reader implementation
│   ├── filters/         # Filter implementations (🔨 TODO)
│   ├── spectral/        # FFT & spectral analysis (🔨 TODO)
│   └── artifacts/       # Artifact detection (🔨 TODO)
├── examples/            # Example programs
└── CMakeLists.txt       # Build configuration
```

## Prerequisites

### Install EDFlib

**Ubuntu/Debian:**
```bash
sudo apt-get update
sudo apt-get install libedf-dev
```

**macOS:**
```bash
brew install edflib
```

**Or build from source:**
```bash
wget https://www.teuniz.net/edflib/edflib-1.25.tar.gz
tar -xzf edflib-1.25.tar.gz
cd edflib-1.25
make
sudo make install
```

### Compiler

You need a C++17-compatible compiler:
- GCC 7+ or Clang 5+
- CMake 3.15+

## Building

```bash
cd eeg_toolkit
mkdir build
cd build
cmake ..
make
```

This will create:
- `libeeg_toolkit.a` - the static library
- `basic_example` - example program in `examples/`

## Running the Example

```bash
./basic_example /path/to/your/file.bdf
```

This will:
1. ✅ Read your BDF file
2. 🔨 Try to apply filters (not implemented yet!)
3. 🔨 Try to compute power spectrum (not implemented yet!)
4. 🔨 Try to detect artifacts (not implemented yet!)

## Implementation Guide

### Phase 1: Butterworth Filter (Start Here!)

**File:** `src/filters/butterworth.cpp`

**What to implement:**
1. `design()` - Design filter coefficients
2. `apply()` - Apply filter using difference equation

**Resources:**
- [Butterworth Filter Wiki](https://en.wikipedia.org/wiki/Butterworth_filter)
- [Bilinear Transform](https://en.wikipedia.org/wiki/Bilinear_transform)
- Search: "IIR filter implementation C++"

**Testing:**
```cpp
ButterworthFilter filter;
filter.design_bandpass(4, 8.0, 30.0, 256.0);  // 4th order, 8-30Hz, 256Hz sampling
double data[1000] = { /* your signal */ };
filter.apply(data, 1000);
```

**Tips:**
- Start with 2nd order lowpass (simpler math)
- Test with synthetic signals (sine waves)
- Compare output with Python scipy.signal.butter

### Phase 2: FFT

**File:** `src/spectral/fft.cpp`

**What to implement:**
1. `bit_reverse_copy()` - Rearrange array for FFT
2. `fft_recursive()` - Core FFT algorithm (iterative Cooley-Tukey)
3. `compute()` - Wrapper for real input

**Resources:**
- [Cooley-Tukey Algorithm](https://en.wikipedia.org/wiki/Cooley%E2%80%93Tukey_FFT_algorithm)
- Search: "radix-2 FFT implementation"

**Testing:**
```cpp
double signal[256];  // Must be power of 2!
// Fill with test signal (e.g., sine wave)
auto fft_result = FFT::compute(signal, 256);
// Check: DC component should be at index 0
```

**Tips:**
- Start with N=8 or N=16 for debugging
- Test with known signals (DC, sine wave)
- Verify Parseval's theorem: sum(x²) ≈ sum(|X|²)/N

### Phase 3: Power Spectrum

**File:** `src/spectral/power_spectrum.cpp`

**What to implement:**
1. `compute_psd()` - Power spectral density
2. `compute_band_power()` - Integrate power over frequency range
3. Window functions (already sketched out!)

**Testing:**
```cpp
double signal[1024];
auto psd = PowerSpectrum::compute_psd(signal, 1024, 256.0);
auto band_powers = PowerSpectrum::compute_all_bands(signal, 1024, 256.0);
// Check: alpha band (8-13 Hz) power
```

### Phase 4: Artifact Detection

**File:** `src/artifacts/detector.cpp`

**What to implement:**
1. `detect_amplitude_artifacts()` - Simple threshold
2. `detect_gradient_artifacts()` - Sudden jumps
3. `detect_flatline()` - Electrode disconnection
4. `smooth_signal()` - Moving average

**Testing:**
```cpp
double signal[1000];
auto artifacts = ArtifactDetector::detect_amplitude_artifacts(
    signal, 1000, 100.0  // 100 μV threshold
);
```

## EEG Frequency Bands

Your toolkit will analyze these standard bands:

- **Delta (0.5-4 Hz)**: Deep sleep
- **Theta (4-8 Hz)**: Drowsiness, meditation
- **Alpha (8-13 Hz)**: Relaxed, eyes closed
- **Beta (13-30 Hz)**: Active thinking, focus
- **Gamma (30-100 Hz)**: High-level processing

## Learning Resources

### DSP Fundamentals
- [The Scientist and Engineer's Guide to DSP](http://www.dspguide.com/) (free online book)
- [Understanding Digital Signal Processing by Lyons](https://www.amazon.com/Understanding-Digital-Signal-Processing-3rd/dp/0137027419)

### Implementation Tips
- **Start simple**: Get 2nd order filters working before 4th order
- **Test incrementally**: Each function should work in isolation
- **Use visualization**: Plot your signals to debug
- **Compare**: Use Python/MATLAB to verify your results

### Debugging
```bash
# Compile with debug symbols
cmake -DCMAKE_BUILD_TYPE=Debug ..
make

# Use gdb
gdb ./basic_example
```

## Next Steps After Basic Implementation

Once you have the basics working, try:

1. **Notch Filter**: Remove 60Hz power line noise
2. **ICA**: Independent Component Analysis for artifact removal
3. **Wavelet Transform**: Time-frequency analysis
4. **Real-time Processing**: Circular buffers, online filtering
5. **Optimization**: SIMD, multi-threading, cache efficiency

## Contributing Your Code

This is a learning project for you, but feel free to share your implementations!

## Questions?

Check the TODOs in each header file - they have detailed algorithm hints!

Good luck coding! 🧠⚡
