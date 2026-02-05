#ifndef EEG_BDF_READER_H
#define EEG_BDF_READER_H

#include "signal_buffer.h"
#include <string>
#include <vector>

namespace eeg {

/**
 * @brief BDF/EDF file reader using EDFlib
 * 
 * This is the only class that uses external library (EDFlib)
 * All signal processing will be implemented by you!
 */
class BDFReader {
public:
    BDFReader() = default;
    ~BDFReader();
    
    // Open file and read header info
    bool open(const std::string& filename);
    
    // Close file
    void close();
    
    // Read all data from file into buffer
    SignalBuffer read_all_data();
    
    // Read specific time window (in seconds)
    SignalBuffer read_window(double start_sec, double duration_sec);
    
    // Header information
    int get_num_channels() const { return num_channels_; }
    double get_sample_rate() const { return sample_rate_; }
    double get_duration_sec() const { return duration_sec_; }
    std::vector<std::string> get_channel_labels() const { return channel_labels_; }
    
private:
    int handle_ = -1;  // EDFlib file handle
    int num_channels_ = 0;
    double sample_rate_ = 0.0;
    double duration_sec_ = 0.0;
    std::vector<std::string> channel_labels_;
};

} // namespace eeg

#endif // EEG_BDF_READER_H
