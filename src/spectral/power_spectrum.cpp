#include "power_spectrum.h"
#include "fft.h"
#include <cmath>
#include <stdexcept>

namespace eeg {

std::vector<double> PowerSpectrum::compute_psd(const double* signal, int length,
                                               double sample_rate) {
    // TODO: Implement power spectral density computation
    //
    // Steps:
    // 1. Apply window function (Hanning or Hamming) to reduce spectral leakage
    // 2. Pad signal to next power of 2 if needed
    // 3. Compute FFT
    // 4. Compute power: |X[k]|^2 / N
    // 5. Convert to dB: 10 * log10(power) (optional)
    //
    // The PSD shows how power is distributed across frequencies
    
    throw std::runtime_error("PowerSpectrum::compute_psd() not implemented yet!");
    
    // Hint:
    // std::vector<double> windowed = apply_hanning_window(signal, length);
    // auto fft_result = FFT::compute(windowed.data(), length);
    // std::vector<double> psd(length/2 + 1);
    // for (int i = 0; i < psd.size(); i++) {
    //     psd[i] = std::norm(fft_result[i]) / length;
    // }
    // return psd;
}

std::vector<double> PowerSpectrum::get_frequency_bins(int fft_length, double sample_rate) {
    int num_bins = fft_length / 2 + 1;
    std::vector<double> freqs(num_bins);
    
    double freq_resolution = sample_rate / fft_length;
    for (int i = 0; i < num_bins; i++) {
        freqs[i] = i * freq_resolution;
    }
    
    return freqs;
}

double PowerSpectrum::compute_band_power(const std::vector<double>& psd,
                                        const std::vector<double>& freqs,
                                        double low_freq, double high_freq) {
    // TODO: Integrate power over frequency band
    //
    // Find indices where freqs[i] is in [low_freq, high_freq]
    // Sum up psd[i] for those indices
    
    throw std::runtime_error("PowerSpectrum::compute_band_power() not implemented yet!");
}

std::map<std::string, double> PowerSpectrum::compute_all_bands(const double* signal,
                                                               int length,
                                                               double sample_rate) {
    // TODO: Compute power in all standard EEG bands
    //
    // 1. Compute PSD
    // 2. Get frequency bins
    // 3. Compute band power for each standard band
    
    std::map<std::string, double> band_powers;
    
    // Example structure:
    // auto psd = compute_psd(signal, length, sample_rate);
    // auto freqs = get_frequency_bins(length, sample_rate);
    // 
    // band_powers["delta"] = compute_band_power(psd, freqs, Bands::DELTA_LOW, Bands::DELTA_HIGH);
    // band_powers["theta"] = compute_band_power(psd, freqs, Bands::THETA_LOW, Bands::THETA_HIGH);
    // ... etc
    
    throw std::runtime_error("PowerSpectrum::compute_all_bands() not implemented yet!");
    
    return band_powers;
}

// Private helper methods

std::vector<double> PowerSpectrum::apply_hanning_window(const double* signal, int length) {
    // TODO: Implement Hanning window
    // w[n] = 0.5 * (1 - cos(2*pi*n/(N-1)))
    
    std::vector<double> windowed(length);
    
    for (int i = 0; i < length; i++) {
        double window_value = 0.5 * (1.0 - std::cos(2.0 * M_PI * i / (length - 1)));
        windowed[i] = signal[i] * window_value;
    }
    
    return windowed;
}

std::vector<double> PowerSpectrum::apply_hamming_window(const double* signal, int length) {
    // TODO: Implement Hamming window
    // w[n] = 0.54 - 0.46 * cos(2*pi*n/(N-1))
    
    std::vector<double> windowed(length);
    
    for (int i = 0; i < length; i++) {
        double window_value = 0.54 - 0.46 * std::cos(2.0 * M_PI * i / (length - 1));
        windowed[i] = signal[i] * window_value;
    }
    
    return windowed;
}

} // namespace eeg
