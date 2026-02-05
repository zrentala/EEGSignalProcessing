# Quick Start Guide

## Get Started in 3 Steps:

### 1. Install EDFlib
```bash
# Ubuntu/Debian
sudo apt-get install libedf-dev

# macOS  
brew install edflib
```

### 2. Build the Project
```bash
cd eeg_toolkit
mkdir build && cd build
cmake ..
make
```

### 3. Test with Your BDF File
```bash
./basic_example /path/to/your/file.bdf
```

## What You'll Implement (In Order):

### Week 1: Butterworth Filter
- **File**: `src/filters/butterworth.cpp`
- **Goal**: Design and apply IIR bandpass filter
- **Difficulty**: ⭐⭐⭐
- **Time**: 4-8 hours

### Week 2: FFT
- **File**: `src/spectral/fft.cpp`
- **Goal**: Implement Cooley-Tukey radix-2 FFT
- **Difficulty**: ⭐⭐⭐⭐
- **Time**: 6-12 hours

### Week 3: Power Spectrum
- **File**: `src/spectral/power_spectrum.cpp`
- **Goal**: Compute PSD and EEG band powers
- **Difficulty**: ⭐⭐
- **Time**: 2-4 hours

### Week 4: Artifact Detection
- **File**: `src/artifacts/detector.cpp`
- **Goal**: Detect eye blinks, muscle noise, flatlines
- **Difficulty**: ⭐⭐
- **Time**: 3-6 hours

## Tips:

1. **Read the TODOs** in each header file - they're detailed!
2. **Test incrementally** - don't write everything at once
3. **Compare with Python** - use scipy/numpy to verify your results
4. **Visualize** - plot your signals to debug
5. **Start simple** - 2nd order filter before 4th order

Have fun! 🚀
