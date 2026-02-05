#include "bdf_reader.h"
#include <edflib.h>
#include <iostream>
#include <cstring>

namespace eeg {

BDFReader::~BDFReader() {
    close();
}

bool BDFReader::open(const std::string& filename) {
    handle_ = edfopen_file_readonly(filename.c_str(), nullptr, 0);
    
    if (handle_ < 0) {
        std::cerr << "Failed to open BDF file: " << filename << std::endl;
        return false;
    }
    
    // Read header information
    num_channels_ = edflib_signals_in_file(handle_);
    
    if (num_channels_ <= 0) {
        std::cerr << "No signals found in file" << std::endl;
        close();
        return false;
    }
    
    // Get sample rate (assuming all channels have same rate)
    sample_rate_ = edflib_samplefrequency(handle_, 0);
    
    // Get recording duration
    duration_sec_ = edflib_file_duration(handle_) / 10000000.0;  // Convert from 100ns units
    
    // Get channel labels
    channel_labels_.resize(num_channels_);
    for (int i = 0; i < num_channels_; i++) {
        char label[17];
        edflib_signal_label(handle_, i, label);
        channel_labels_[i] = label;
    }
    
    std::cout << "Opened BDF file successfully:" << std::endl;
    std::cout << "  Channels: " << num_channels_ << std::endl;
    std::cout << "  Sample rate: " << sample_rate_ << " Hz" << std::endl;
    std::cout << "  Duration: " << duration_sec_ << " seconds" << std::endl;
    
    return true;
}

void BDFReader::close() {
    if (handle_ >= 0) {
        edfclose_file(handle_);
        handle_ = -1;
    }
}

SignalBuffer BDFReader::read_all_data() {
    if (handle_ < 0) {
        throw std::runtime_error("File not open");
    }
    
    int num_samples = static_cast<int>(duration_sec_ * sample_rate_);
    SignalBuffer buffer(num_channels_, num_samples, sample_rate_);
    
    // Read each channel
    for (int ch = 0; ch < num_channels_; ch++) {
        buffer.set_channel_label(ch, channel_labels_[ch]);
        
        double* channel_data = buffer.get_channel(ch);
        int samples_read = edfread_physical_samples(handle_, ch, num_samples, channel_data);
        
        if (samples_read != num_samples) {
            std::cerr << "Warning: Read " << samples_read << " samples, expected " 
                      << num_samples << " for channel " << ch << std::endl;
        }
    }
    
    return buffer;
}

SignalBuffer BDFReader::read_window(double start_sec, double duration_sec) {
    if (handle_ < 0) {
        throw std::runtime_error("File not open");
    }
    
    // Seek to start position
    long long start_sample = static_cast<long long>(start_sec * sample_rate_);
    edfseek(handle_, 0, start_sample, EDFSEEK_SET);
    
    int num_samples = static_cast<int>(duration_sec * sample_rate_);
    SignalBuffer buffer(num_channels_, num_samples, sample_rate_);
    
    // Read each channel
    for (int ch = 0; ch < num_channels_; ch++) {
        buffer.set_channel_label(ch, channel_labels_[ch]);
        
        double* channel_data = buffer.get_channel(ch);
        edfread_physical_samples(handle_, ch, num_samples, channel_data);
    }
    
    return buffer;
}

} // namespace eeg
