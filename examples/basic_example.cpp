#include "bdf_reader.h"
#include "butterworth.h"
#include "power_spectrum.h"
#include "artifact_detector.h"
#include <iostream>
#include <iomanip>

int main(int argc, char** argv) {
    if (argc < 2) {
        std::cout << "Usage: " << argv[0] << " <bdf_file>" << std::endl;
        return 1;
    }
    
    std::string filename = argv[1];
    
    std::cout << "=== EEG Signal Processing Example ===" << std::endl;
    std::cout << std::endl;
    
    // Step 1: Read BDF file
    std::cout << "Step 1: Reading BDF file..." << std::endl;
    eeg::BDFReader reader;
    
    if (!reader.open(filename)) {
        std::cerr << "Failed to open file!" << std::endl;
        return 1;
    }
    
    // Read first 10 seconds
    auto buffer = reader.read_window(0, 10.0);
    std::cout << "Read " << buffer.get_num_samples() << " samples from " 
              << buffer.get_num_channels() << " channels" << std::endl;
    std::cout << std::endl;
    
    // Step 2: Apply bandpass filter (example - not implemented yet)
    std::cout << "Step 2: Applying bandpass filter (8-30 Hz for alpha/beta)..." << std::endl;
    try {
        eeg::ButterworthFilter filter;
        // Uncomment when you implement this:
        // filter.design_bandpass(4, 8.0, 30.0, buffer.get_sample_rate());
        // filter.apply(buffer.get_channel(0), buffer.get_num_samples());
        std::cout << "  [TODO: Implement Butterworth filter]" << std::endl;
    } catch (const std::exception& e) {
        std::cout << "  Not implemented yet: " << e.what() << std::endl;
    }
    std::cout << std::endl;
    
    // Step 3: Compute power spectrum (example - not implemented yet)
    std::cout << "Step 3: Computing power spectral density..." << std::endl;
    try {
        // Uncomment when you implement this:
        // auto band_powers = eeg::PowerSpectrum::compute_all_bands(
        //     buffer.get_channel(0),
        //     buffer.get_num_samples(),
        //     buffer.get_sample_rate()
        // );
        // 
        // std::cout << "Band powers:" << std::endl;
        // for (const auto& [band, power] : band_powers) {
        //     std::cout << "  " << band << ": " << power << " μV²" << std::endl;
        // }
        std::cout << "  [TODO: Implement FFT and power spectrum]" << std::endl;
    } catch (const std::exception& e) {
        std::cout << "  Not implemented yet: " << e.what() << std::endl;
    }
    std::cout << std::endl;
    
    // Step 4: Detect artifacts (example - not implemented yet)
    std::cout << "Step 4: Detecting artifacts..." << std::endl;
    try {
        // Uncomment when you implement this:
        // auto artifacts = eeg::ArtifactDetector::detect_amplitude_artifacts(
        //     buffer.get_channel(0),
        //     buffer.get_num_samples(),
        //     100.0  // 100 μV threshold
        // );
        // 
        // std::cout << "Found " << artifacts.size() << " artifacts" << std::endl;
        std::cout << "  [TODO: Implement artifact detection]" << std::endl;
    } catch (const std::exception& e) {
        std::cout << "  Not implemented yet: " << e.what() << std::endl;
    }
    std::cout << std::endl;
    
    std::cout << "=== Next Steps ===" << std::endl;
    std::cout << "1. Implement Butterworth filter in src/filters/butterworth.cpp" << std::endl;
    std::cout << "2. Implement FFT in src/spectral/fft.cpp" << std::endl;
    std::cout << "3. Implement power spectrum in src/spectral/power_spectrum.cpp" << std::endl;
    std::cout << "4. Implement artifact detection in src/artifacts/detector.cpp" << std::endl;
    std::cout << std::endl;
    std::cout << "Check the header files for detailed TODOs and algorithm hints!" << std::endl;
    
    reader.close();
    return 0;
}
