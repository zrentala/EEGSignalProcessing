#include "signal_buffer.h"
#include <stdexcept>

namespace eeg {

SignalBuffer::SignalBuffer(int num_channels, int num_samples, double sample_rate)
    : num_channels_(num_channels)
    , num_samples_(num_samples)
    , sample_rate_(sample_rate)
    , data_(num_channels * num_samples, 0.0)
    , channel_labels_(num_channels)
{
    if (num_channels <= 0 || num_samples <= 0) {
        throw std::invalid_argument("Invalid buffer dimensions");
    }
}

double& SignalBuffer::at(int channel, int sample) {
    if (channel < 0 || channel >= num_channels_ || 
        sample < 0 || sample >= num_samples_) {
        throw std::out_of_range("Buffer index out of range");
    }
    return data_[channel * num_samples_ + sample];
}

const double& SignalBuffer::at(int channel, int sample) const {
    if (channel < 0 || channel >= num_channels_ || 
        sample < 0 || sample >= num_samples_) {
        throw std::out_of_range("Buffer index out of range");
    }
    return data_[channel * num_samples_ + sample];
}

double* SignalBuffer::get_channel(int channel) {
    if (channel < 0 || channel >= num_channels_) {
        throw std::out_of_range("Channel index out of range");
    }
    return &data_[channel * num_samples_];
}

const double* SignalBuffer::get_channel(int channel) const {
    if (channel < 0 || channel >= num_channels_) {
        throw std::out_of_range("Channel index out of range");
    }
    return &data_[channel * num_samples_];
}

void SignalBuffer::set_channel_label(int channel, const std::string& label) {
    if (channel >= 0 && channel < num_channels_) {
        channel_labels_[channel] = label;
    }
}

std::string SignalBuffer::get_channel_label(int channel) const {
    if (channel >= 0 && channel < num_channels_) {
        return channel_labels_[channel];
    }
    return "";
}

} // namespace eeg
