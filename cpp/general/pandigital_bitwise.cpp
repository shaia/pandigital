/**
 * @file pandigital_bitwise.cpp
 * @brief Bit manipulation optimized implementation
 *
 * Uses bitwise operations for fast digit checking
 * No SIMD required - works on any CPU
 */

#include <string>
#include <cstdint>
#include "calc_result.h"

namespace impl::bitwise {
    /**
     * @brief Fast pandigital check using bit manipulation
     * @param s String to check
     * @return true if pandigital
     */
    bool isPandigital(const std::string& s) {
        if (s.length() != 9) return false;

        uint32_t digit_mask = 0;
        const uint32_t expected_mask = 0x3FE; // Bits 1-9 set (0b1111111110)

        // Process characters and build bitmask
        for (char c : s) {
            uint32_t digit = c - '0';

            // Check if digit is 0 or already seen
            if (digit == 0 || (digit_mask & (1u << digit))) {
                return false;
            }

            digit_mask |= (1u << digit);
        }

        return digit_mask == expected_mask;
    }

    /**
     * @brief Optimized version with early exit
     */
    bool isPandigitalFast(const std::string& s) {
        if (s.length() != 9) return false;

        uint32_t digit_mask = 0;
        const char* data = s.data();

        // Unroll first few iterations for better performance
        for (int i = 0; i < 9; ++i) {
            uint32_t digit = data[i] - '0';

            // Combined check: digit == 0 OR already seen
            uint32_t bit = 1u << digit;
            if ((digit == 0) | ((digit_mask & bit) != 0)) {
                return false;
            }

            digit_mask |= bit;
        }

        // Check if exactly bits 1-9 are set
        return digit_mask == 0x3FE;
    }

    /**
     * @brief Lookup table + bit manipulation hybrid
     */
    bool isPandigitalHybrid(const std::string& s) {
        if (s.length() != 9) return false;

        // Use lookup table for character to digit conversion
        static const uint8_t char_to_digit[256] = {
            // Fill with appropriate values for '0'-'9'
            [48] = 0, [49] = 1, [50] = 2, [51] = 3, [52] = 4,
            [53] = 5, [54] = 6, [55] = 7, [56] = 8, [57] = 9
        };

        uint32_t digit_mask = 0;
        const uint8_t* data = reinterpret_cast<const uint8_t*>(s.data());

        for (int i = 0; i < 9; ++i) {
            uint8_t digit = char_to_digit[data[i]];

            if (digit == 0 || (digit_mask & (1u << digit))) {
                return false;
            }

            digit_mask |= (1u << digit);
        }

        return digit_mask == 0x3FE;
    }

    /**
     * @brief Bit manipulation main calculation
     * @return CalcResult
     */
    CalcResult calc() {
        CalcResult result = {0, 0, 2};

        for (int k = 1; k < 10000; ++k) {
            std::string concat = std::to_string(k) + std::to_string(k * 2);

            if (concat.length() == 9 && isPandigitalFast(concat)) {
                int val = std::stoi(concat);
                if (val > result.maxVal) {
                    result.maxVal = val;
                    result.bestK = k;
                }
            }
        }

        return result;
    }

    /**
     * @brief Optimized with proper digit count calculation
     */
    CalcResult calcOptimized() {
        CalcResult result = {0, 0, 2};

        // Helper function to count digits
        auto count_digits = [](int n) {
            if (n == 0) return 1;
            int count = 0;
            while (n > 0) {
                n /= 10;
                count++;
            }
            return count;
        };

        // Pre-compute which k values can produce 9-digit results
        for (int k = 1; k < 10000; ++k) {
            int k_digits = count_digits(k);
            int k2_digits = count_digits(k * 2);

            // Quick elimination - if clearly wrong, skip
            if (k_digits + k2_digits != 9) {
                continue;
            }

            std::string concat = std::to_string(k) + std::to_string(k * 2);

            if (isPandigitalHybrid(concat)) {
                int val = std::stoi(concat);
                if (val > result.maxVal) {
                    result.maxVal = val;
                    result.bestK = k;
                }
            }
        }

        return result;
    }

    /**
     * @brief Branch-free bit manipulation version
     */
    bool isPandigitalBranchless(const std::string& s) {
        if (s.length() != 9) return false;

        uint32_t digit_mask = 0;
        uint32_t error_mask = 0;

        for (char c : s) {
            uint32_t digit = c - '0';
            uint32_t bit = 1u << digit;

            // Accumulate errors: digit==0 OR already seen
            error_mask |= (digit == 0) ? 0xFFFFFFFF : 0;
            error_mask |= (digit_mask & bit) ? 0xFFFFFFFF : 0;

            digit_mask |= bit;
        }

        // No errors AND correct pattern
        return (error_mask == 0) && (digit_mask == 0x3FE);
    }

    /**
     * @brief Branch-free calculation
     */
    CalcResult calcBranchless() {
        CalcResult result = {0, 0, 2};

        for (int k = 1; k < 10000; ++k) {
            std::string concat = std::to_string(k) + std::to_string(k * 2);

            if (concat.length() == 9 && isPandigitalBranchless(concat)) {
                int val = std::stoi(concat);
                if (val > result.maxVal) {
                    result.maxVal = val;
                    result.bestK = k;
                }
            }
        }

        return result;
    }
}