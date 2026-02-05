#ifndef EEG_POWER_SPECTRUM_H
#define EEG_POWER_SPECTRUM_H

#include <vector>
#include <map>
#include <string>

namespace eeg {

/**
 * @brief Power spectral density and band power calculations
 * 
 * YOU WILL IMPLEMENT THIS!
 */
class PowerSpectrum {
public:
    /**
     * @brief Compute power spectral density using FFT
     * @param signal Input signal
     * @param length Number of samples
     * @param sample_rate Sample rate in Hz
     * @return Vector of power values (dB or linear)
     */
    static std::vector<double> compute_psd(const double* signal, int length,
                                           double sample_rate);
    
    /**
     * @brief Get frequency bins corresponding to PSD
     */
    static std::vector<double> get_frequency_bins(int fft_length, double sample_rate);
    
    /**
     * @brief Compute power in specific frequency band
     * @param psd Power spectral density
     * @param freqs Frequency bins
     * @param low_freq Lower bound (Hz)
     * @param high_freq Upper bound (Hz)
     * @return Total power in band
     */
    static double compute_band_power(const std::vector<double>& psd,
                                     const std::vector<double>& freqs,
                                     double low_freq, double high_freq);
    
    /**
     * @brief Compute all standard EEG band powers
     * Returns map with keys: "delta", "theta", "alpha", "beta", "gamma"
     */
    static std::map<std::string, double> compute_all_bands(const double* signal,
                                                           int length,
                                                           double sample_rate);
    
    // Standard EEG frequency bands (Hz)
    struct Bands {
        static constexpr double DELTA_LOW = 0.5;
        static constexpr double DELTA_HIGH = 4.0;
        static constexpr double THETA_LOW = 4.0;
        static constexpr double THETA_HIGH = 8.0;
        static constexpr double ALPHA_LOW = 8.0;
        static constexpr double ALPHA_HIGH = 13.0;
        static constexpr double BETA_LOW = 13.0;
        static constexpr double BETA_HIGH = 30.0;
        static constexpr double GAMMA_LOW = 30.0;
        static constexpr double GAMMA_HIGH = 100.0;
    };
    
private:
    // TODO: Implement windowing functions
    static std::vector<double> apply_hanning_window(const double* signal, int length);
    static std::vector<double> apply_hamming_window(const double* signal, int length);
};

} // namespace eeg

#endif // EEG_POWER_SPECTRUM_H
