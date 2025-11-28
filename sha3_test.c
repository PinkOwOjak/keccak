#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <stdint.h>
#include "sha3_keccak_complete.h"

#define HASH_SIZE 32  // Assuming 256-bit output
#define NUM_TESTS 10000

// Flip a bit at the given position
void flip_bit(uint8_t *data, size_t pos) {
    data[pos / 8] ^= (1 << (pos % 8));
}

// Calculate Hamming distance between two hashes
int hamming_distance(const uint8_t *a, const uint8_t *b) {
    int dist = 0;
    for (size_t i = 0; i < HASH_SIZE; i++) {
        uint8_t diff = a[i] ^ b[i];
        while (diff) {
            dist += diff & 1;
            diff >>= 1;
        }
    }
    return dist;
}

// Test avalanche effect for a given SHA-3 function
void test_avalanche(void (*func)(const uint8_t*, size_t, uint8_t*, int), 
                   const char *name) {
    uint8_t input[256];
    uint8_t original_hash[HASH_SIZE];
    uint8_t modified_hash[HASH_SIZE];
    int distances[NUM_TESTS] = {0};

    // Generate random initial input
    for (size_t i = 0; i < sizeof(input); i++) {
        input[i] = rand() % 256;
    }

    // Test avalanche effect
    for (int i = 0; i < NUM_TESTS; i++) {
        // Create modified input
        uint8_t test_input[sizeof(input)];
        memcpy(test_input, input, sizeof(input));
        flip_bit(test_input, rand() % (sizeof(input) * 8));

        // Get hashes
        func(input, sizeof(input), original_hash, 0);
        func(test_input, sizeof(input), modified_hash, 0);

        // Record distance
        distances[i] = hamming_distance(original_hash, modified_hash);
    }

    // Calculate statistics
    double sum = 0, sq_sum = 0;
    for (int i = 0; i < NUM_TESTS; i++) {
        sum += distances[i];
        sq_sum += distances[i] * distances[i];
    }

    double mean = sum / NUM_TESTS;
    double std_dev = sqrt(sq_sum/NUM_TESTS - mean*mean);

    // Expected values for ideal avalanche
    double ideal_mean = HASH_SIZE * 8 / 2.0;
    double ideal_std_dev = sqrt(HASH_SIZE * 8) / 2.0;

    printf("%s:\n", name);
    printf("  Mean bits changed: %.2f (ideal: %.2f)\n", mean, ideal_mean);
    printf("  Standard deviation: %.2f (ideal: %.2f)\n", std_dev, ideal_std_dev);
    printf("  Deviation from ideal: %.2f%%\n\n", 
           fabs(mean - ideal_mean)/ideal_mean * 100);
}

int main() {
    srand(0);  // Fixed seed for reproducibility

    test_avalanche(sha3_modify1, "sha3_modify1");
    test_avalanche(sha3_modify2, "sha3_modify2");

    return 0;
}