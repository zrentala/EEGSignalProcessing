#ifndef EEG_ARTIFACT_DETECTOR_H
#define EEG_ARTIFACT_DETECTOR_H

#include <vector>

namespace eeg {

/**
 * @brief Simple artifact detection algorithms
 * 
 * YOU WILL IMPLEMENT THIS!
 * 
 * Start with simple threshold-based methods, then add more sophisticated ones
 */
class ArtifactDetector {
public:
    struct ArtifactSegment {
        int start_sample;
        int end_sample;
        std::string type;  // "amplitude", "gradient", "flatline", etc.
        double confidence;
    };
    
    /**
     * @brief Detect artifacts based on amplitude threshold
     * Simple but effective for eye blinks, muscle artifacts
     */
    static std::vector<ArtifactSegment> detect_amplitude_artifacts(
        const double* signal, int length,
        double threshold_uv);
    
    /**
     * @brief Detect artifacts based on signal gradient/derivative
     * Catches sudden jumps in signal
     */
    static std::vector<ArtifactSegment> detect_gradient_artifacts(
        const double* signal, int length,
        double threshold);
    
    /**
     * @brief Detect flatline segments (electrode disconnection)
     */
    static std::vector<ArtifactSegment> detect_flatline(
        const double* signal, int length,
        int min_duration_samples);
    
    /**
     * @brief Simple moving average filter
     * Useful as preprocessing step
     */
    static void smooth_signal(double* signal, int length, int window_size);
    
private:
    // TODO: Helper functions you might need
    static double compute_rms(const double* signal, int length);
    static double compute_std_dev(const double* signal, int length);
    static std::vector<double> compute_gradient(const double* signal, int length);
};

} // namespace eeg

#endif // EEG_ARTIFACT_DETECTOR_H
