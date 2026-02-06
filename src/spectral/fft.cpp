#include "fft.h"
#include <cmath>
#include <stdexcept>
#include <algorithm>
using std::swap;

namespace eeg {

std::vector<std::complex<double>> FFT::compute(const double* input, int length) {
    // TODO: Implement Cooley-Tukey FFT algorithm
    //
    // Algorithm outline:
    // 1. Check that length is power of 2
    // 2. Convert real input to complex
    // 3. Apply bit-reversal permutation
    // 4. Perform FFT using butterfly operations
    //
    // The FFT recursively breaks down DFT:
    //   X[k] = E[k] + exp(-2πik/N) * O[k]
    // where E = FFT of even samples, O = FFT of odd samples
    //
    // Iterative implementation:
    // - Start with size-2 DFTs
    // - Combine into size-4, then size-8, etc.
    // - Each stage uses twiddle factors: W_N^k = exp(-2πik/N)
    
    if (!is_power_of_two(length)) {
        throw std::invalid_argument("FFT length must be power of 2");
    }
    std::vector<std::complex<double>> data(length);
    for (int i = 0; i < length; i++) {
        data[i] = std::complex<double>(input[i], 0.0);
    }
    bit_reverse_copy(data);
    fft_iterative(data);
    return data;
    
    
}

std::vector<double> FFT::inverse(const std::vector<std::complex<double>>& input) {
    // TODO: Implement inverse FFT
    //
    // IFFT is very similar to FFT:
    // 1. Take complex conjugate of input
    // 2. Apply FFT
    // 3. Take complex conjugate of result
    // 4. Divide by N
    //
    // Or equivalently: use same algorithm but with positive exponent in twiddle factors
    
    // get complex conjugate by negating teh imaginary part of complex number
    int n = input.size();
    std::vector<std::complex<double>> data(n);
    for (int i = 0; i < n; i++) {
        data[i] = std::conj(input[i]);
    }
    fft_iterative(data);
    std::vector<double> result(n);
    for (int i = 0; i < n; i++) {
        result[i] = std::conj(data[i]).real() / n;
    }
    return result;
}

bool FFT::is_power_of_two(int n) {
    return n > 0 && (n & (n - 1)) == 0;
}

int FFT::next_power_of_two(int n) {
    if (n <= 0) return 1;
    int power = 1;
    while (power < n) {
        power *= 2;
    }
    return power;
}

// Private methods - TODO: Implement these

void FFT::bit_reverse_copy(std::vector<std::complex<double>>& data) {
    // TODO: Implement bit-reversal permutation
    //
    // Example for N=8:
    // Index 0 (000) stays at 0 (000)
    // Index 1 (001) goes to 4 (100)
    // Index 2 (010) goes to 2 (010)
    // Index 3 (011) goes to 6 (110)
    // etc.
    //
    // Algorithm:
    // for i in 0..N-1:
    //     j = bit_reverse(i)
    //     if j > i:
    //         swap(data[i], data[j])
    unsigned int n = data.size();
    unsigned int mask;
    unsigned int j;

    for (unsigned int i = 0; i < n; i++) {
        // perform bit reversal by right-to-left shifting the bits
        if (j > i) {
            std::swap(data[i], data[j]);
        }

        mask = n >> 1;
        while (j & mask) {
                j &= ~mask;
                mask >>= 1;
            }
            j |= mask;
        
    }
}

using cpx = std::complex<double>;
static void fft_rec_it(std::vector<cpx>::iterator begin,
                       std::vector<cpx>::iterator end)
{
    int n = std::distance(begin, end);
    if (n == 1) return;

    auto mid = begin + n / 2;

    fft_rec_it(begin, mid);   // first half
    fft_rec_it(mid, end);     // second half

    for (int k = 0; k < n / 2; k++) {
        std::complex<double> p = begin[k];
        std::complex<double> q = twiddle_factor(k, n) * begin[k + n/2];
        begin[k] = p + q;
        begin[k + n / 2] = p - q;
    }
}



void FFT::fft_recursive(std::vector<std::complex<double>>& data, int n) {
    fft_rec_it(data.begin(), data.begin() + n);
}

void FFT::fft_iterative(std::vector<std::complex<double>>& data) {
    // TODO: Implement iterative FFT with butterfly operations
    //
    // Iterate through stages (log2(N) stages total)
    // At each stage s, combine pairs of s-point DFTs into 2s-point DFTs
    //
    // Butterfly operation:
    //   X[k]     = X_even[k] + W * X_odd[k]
    //   X[k+N/2] = X_even[k] - W * X_odd[k]
    // where W = twiddle factor
    int n = data.size();
    int m;
    std::complex<double> w_m;
    std::complex<double> w;
    std::complex<double> t;
    std::complex<double> u;
  
    // bit_reverse_copy(data); // get the odd indices on one side and even indices on the other
    int stages = static_cast<int>(std::log2(n));
    for (int s = 1; s < stages; s++) {
        m = 1 << s; // size of each divided sub-array
        w_m = twiddle_factor(n / m, n); // base 
        for (int k = 0; k < n; k+=m) { //for each sub-array
            w = 1;
            for (int j = 0; j < m / 2; j++) { // go to half of the array and do butterfly operation
                t = w * data[k + j + m / 2];
                u = data[k + j];
                data[k + j] = u + t;
                data[k + j + m / 2] = u - t;
                w *= w_m;
            }
        }
    }
}

std::complex<double> FFT::twiddle_factor(int k, int n) {
    // Twiddle factor: W_N^k = exp(-2πik/N)
    double angle = -2.0 * M_PI * k / n;
    return std::complex<double>(std::cos(angle), std::sin(angle));
}

} // namespace eeg
