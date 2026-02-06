#ifndef EEG_FFT_H
#define EEG_FFT_H

#include <vector>
#include <complex>

namespace eeg {

/**
 * @brief Fast Fourier Transform implementation
 * 
 * YOU WILL IMPLEMENT THIS!
 * 
 * Start with Cooley-Tukey radix-2 algorithm
 * Resources:
 * - https://en.wikipedia.org/wiki/Cooley%E2%80%93Tukey_FFT_algorithm
 * - Requires input length to be power of 2
 * 
 * Steps to implement:
 * 1. Implement bit-reversal permutation
 * 2. Implement butterfly operations
 * 3. Build up from small DFTs to larger ones
 */
class FFT {
public:
    /**
     * @brief Compute FFT of real signal
     * @param input Real-valued input signal (length must be power of 2)
     * @param length Number of samples
     * @return Complex FFT result (length/2 + 1 bins for real input)
     */
    static std::vector<std::complex<double>> compute(const double* input, int length);
    
    /**
     * @brief Compute inverse FFT
     * @param input Complex frequency domain
     * @return Real-valued time domain signal
     */
    static std::vector<double> inverse(const std::vector<std::complex<double>>& input);
    
    /**
     * @brief Check if n is power of 2
     */
    static bool is_power_of_two(int n);
    
    /**
     * @brief Find next power of 2 >= n
     */
    static int next_power_of_two(int n);
    
private:
    // TODO: Implement these core functions
    
    /**
     * @brief Bit-reversal permutation
     * Rearrange array elements based on bit-reversed indices
     */
    static void bit_reverse_copy(std::vector<std::complex<double>>& data);
    
    /**
     * @brief Core FFT algorithm (Cooley-Tukey)
     * Performs recrusive FFT on data
     */
    static void fft_recursive(std::vector<std::complex<double>>& data, int n);

    /**
     * @brief Core FFT algorithm (Cooley-Tukey)
     * Performs in-place FFT on data
     */
    static void fft_iterative(std::vector<std::complex<double>>& data);
    
    /**
     * @brief Compute twiddle factors (complex exponentials)
     */
    static std::complex<double> twiddle_factor(int k, int n);
};

} // namespace eeg

#endif // EEG_FFT_H
