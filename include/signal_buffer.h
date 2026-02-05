#ifndef EEG_SIGNAL_BUFFER_H
#define EEG_SIGNAL_BUFFER_H

#include <vector>
#include <string>

namespace eeg {

/**
 * @brief Simple container for multi-channel EEG signal data
 */
class SignalBuffer {
public:
    SignalBuffer(int num_channels, int num_samples, double sample_rate);
    
    // Data access
    double& at(int channel, int sample);
    const double& at(int channel, int sample) const;
    
    // Get raw pointer to channel data (for algorithms)
    double* get_channel(int channel);
    const double* get_channel(int channel) const;
    
    // Metadata
    int get_num_channels() const { return num_channels_; }
    int get_num_samples() const { return num_samples_; }
    double get_sample_rate() const { return sample_rate_; }
    
    // Channel labels
    void set_channel_label(int channel, const std::string& label);
    std::string get_channel_label(int channel) const;
    
private:
    int num_channels_;
    int num_samples_;
    double sample_rate_;
    std::vector<double> data_;  // Stored channel-by-channel
    std::vector<std::string> channel_labels_;
};

} // namespace eeg

#endif // EEG_SIGNAL_BUFFER_H
