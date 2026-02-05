#ifndef EEG_BUTTERWORTH_H
#define EEG_BUTTERWORTH_H

#include <vector>

namespace eeg {

/**
 * @brief Butterworth IIR filter implementation
 * 
 * YOU WILL IMPLEMENT THIS!
 * 
 * Resources to help:
 * - Butterworth filter design: https://en.wikipedia.org/wiki/Butterworth_filter
 * - Bilinear transform for digital filter design
 * - IIR filter implementation (difference equation)
 */
class ButterworthFilter {
public:
    enum FilterType {
        LOWPASS,
        HIGHPASS,
        BANDPASS,
        BANDSTOP
    };
    
    /**
     * @brief Design Butterworth filter
     * @param type Filter type
     * @param order Filter order (start with 2 or 4)
     * @param cutoff_freq Cutoff frequency in Hz (for lowpass/highpass)
     * @param low_freq Low cutoff for bandpass/bandstop
     * @param high_freq High cutoff for bandpass/bandstop  
     * @param sample_rate Sample rate in Hz
     */
    void design(FilterType type, int order, double cutoff_freq, 
                double sample_rate);
    
    void design_bandpass(int order, double low_freq, double high_freq,
                        double sample_rate);
    
    /**
     * @brief Apply filter to signal (in-place)
     * @param data Input/output signal
     * @param length Number of samples
     */
    void apply(double* data, int length);
    
    /**
     * @brief Reset filter state (call between processing different signals)
     */
    void reset();
    
private:
    // TODO: Store filter coefficients here
    // You'll need 'a' coefficients (recursive) and 'b' coefficients (feedforward)
    std::vector<double> a_coeffs_;
    std::vector<double> b_coeffs_;
    
    // TODO: Store filter state (previous inputs and outputs)
    std::vector<double> state_x_;  // Previous inputs
    std::vector<double> state_y_;  // Previous outputs
    
    // TODO: Implement these helper functions
    void compute_analog_prototype(int order, double& omega_c);
    void bilinear_transform(double sample_rate);
    void apply_difference_equation(double* data, int length);
};

} // namespace eeg

#endif // EEG_BUTTERWORTH_H
