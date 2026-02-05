#include <iostream>
#include <cmath>
#include "fft.h"

#define EXPECT_TRUE(cond) \
    if (!(cond)) { \
        std::cerr << "FAILED: " << #cond \
                  << " at " << __FILE__ << ":" << __LINE__ << "\n"; \
        return false; \
    }

bool test_fft_ifft_identity() {
    FFT fft;

    std::vector<double> input = {1, 2, 3, 4, 5, 6, 7, 8};
    auto freq = fft.forward(input);
    auto output = fft.inverse(freq);

    for (size_t i = 0; i < input.size(); i++) {
        EXPECT_TRUE(nearly_equal(input[i], output[i]));
    }
    return true;
}


bool test_fft_impulse() {
    FFT fft;

    std::vector<double> input = {1, 0, 0, 0};
    auto out = fft.forward(input);

    for (auto& c : out) {
        EXPECT_TRUE(nearly_equal(c.real(), 1.0));
        EXPECT_TRUE(nearly_equal(c.imag(), 0.0));
    }
    return true;
}

bool test_fft_constant() {
    FFT fft;

    std::vector<double> input = {1, 1, 1, 1};
    auto out = fft.forward(input);

    EXPECT_TRUE(nearly_equal(out[0].real(), 4.0));
    for (size_t i = 1; i < out.size(); i++) {
        EXPECT_TRUE(nearly_equal(out[i].real(), 0.0));
        EXPECT_TRUE(nearly_equal(out[i].imag(), 0.0));
    }
    return true;
}
