/*
 * Randomization Module
 * Handles seed generation and step sequence randomization
 */

#ifndef RANDOMIZATION_H
#define RANDOMIZATION_H

#include "keccak_types.h"

// SplitMix128 PRNG structure for high-quality randomization
typedef struct {
    uint64_t state[2];  // 128-bit state (two 64-bit values)
} SplitMix128;

// Initialize SplitMix128 from 32-byte seed (preserves full entropy)
void splitmix128_init(SplitMix128* rng, const uint8_t seed[32]);

// Generate next random number from SplitMix128
uint64_t splitmix128_next(SplitMix128* rng);

// Fisher-Yates shuffle to generate unbiased permutation
void fisher_yates_shuffle(StepType* array, int n, SplitMix128* rng);

// Generate randomized step sequence with proper cryptographic structure
void generate_step_sequence(const uint8_t seed[32], StepType sequence[TOTAL_STEPS], int show_details);

#endif // RANDOMIZATION_H
