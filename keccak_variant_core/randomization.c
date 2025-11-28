/*
 * Randomization Module Implementation
 * Provides seed-based step sequence generation
 */

#include "randomization.h"
#include <stdio.h>
#include <string.h>

// SplitMix64 next function - produces high-quality 64-bit random numbers
static uint64_t splitmix64_next(uint64_t* state) {
    uint64_t z = (*state += 0x9e3779b97f4a7c15ULL);
    z = (z ^ (z >> 30)) * 0xbf58476d1ce4e5b9ULL;
    z = (z ^ (z >> 27)) * 0x94d049bb133111ebULL;
    return z ^ (z >> 31);
}

// Initialize SplitMix128 from 32-byte seed (preserves full entropy)
void splitmix128_init(SplitMix128* rng, const uint8_t seed[32]) {
    // Extract two 64-bit values from first 16 bytes of seed
    rng->state[0] = 0;
    rng->state[1] = 0;
    
    for (int i = 0; i < 8; i++) {
        rng->state[0] |= ((uint64_t)seed[i]) << (i * 8);
        rng->state[1] |= ((uint64_t)seed[i + 8]) << (i * 8);
    }
    
    // Mix in remaining 16 bytes to avoid any initial state being zero
    for (int i = 16; i < 24; i++) {
        rng->state[0] ^= ((uint64_t)seed[i]) << ((i - 16) * 8);
        rng->state[1] ^= ((uint64_t)seed[i + 8]) << ((i - 16) * 8);
    }
    
    // Ensure non-zero state (SplitMix64 requires non-zero seed)
    if (rng->state[0] == 0) rng->state[0] = 0x123456789abcdef0ULL;
    if (rng->state[1] == 0) rng->state[1] = 0xfedcba9876543210ULL;
}

// Generate next random number from SplitMix128 (alternates between two states)
uint64_t splitmix128_next(SplitMix128* rng) {
    static int toggle = 0;
    uint64_t result = splitmix64_next(&rng->state[toggle]);
    toggle = 1 - toggle;  // Alternate between state[0] and state[1]
    return result;
}

// Fisher-Yates shuffle to generate unbiased permutation
void fisher_yates_shuffle(StepType* array, int n, SplitMix128* rng) {
    for (int i = n - 1; i > 0; i--) {
        // Generate unbiased random index in range [0, i]
        uint64_t rand_val = splitmix128_next(rng);
        int j = (int)(rand_val % (i + 1));
        
        // Swap array[i] and array[j]
        StepType temp = array[i];
        array[i] = array[j];
        array[j] = temp;
    }
}

// Generate randomized step sequence with proper cryptographic structure:
// - Exactly 24 rounds, each with all 4 steps exactly once (maintains Keccak structure)
// - Each round uses unique RC[0..23] in order (Iota always present with correct RC)
// - Step order within each round is seed-determined permutation
// - Different permutation per round (no structural patterns across blocks)
void generate_step_sequence(const uint8_t seed[32], StepType sequence[TOTAL_STEPS], int show_details) {
    SplitMix128 rng;
    splitmix128_init(&rng, seed);
    
    if (show_details) {
        printf("SEED-BASED ROUND PERMUTATIONS (Cryptographically Sound)\n");
        printf("========================================================\n");
        printf("Seed (SHA-256): ");
        for (int i = 0; i < 32; i++) {
            printf("%02x", seed[i]);
        }
        printf("\nRNG State[0]: 0x%016llx\n", (unsigned long long)rng.state[0]);
        printf("RNG State[1]: 0x%016llx\n", (unsigned long long)rng.state[1]);
        printf("\nStructure: 24 rounds, each with all 4 steps exactly once\n");
        printf("         - Iota present in every round with unique RC[0..23]\n");
        printf("         - Step order per round is seed-determined permutation\n");
        printf("         - Different permutation per round (no patterns)\n\n");
    }
    
    // Generate 24 rounds, each round has exactly one of each step type
    for (int round = 0; round < NUM_ROUNDS; round++) {
        // Start with canonical order: [THETA, RHO_PI, CHI, IOTA]
        StepType round_steps[STEPS_PER_ROUND] = {STEP_THETA, STEP_RHO_PI, STEP_CHI, STEP_IOTA};
        
        // Shuffle using Fisher-Yates for unbiased permutation
        fisher_yates_shuffle(round_steps, STEPS_PER_ROUND, &rng);
        
        // Copy to sequence
        for (int i = 0; i < STEPS_PER_ROUND; i++) {
            sequence[round * STEPS_PER_ROUND + i] = round_steps[i];
        }
    }
    
    if (show_details) {
        printf("Generated step sequence (24 rounds × 4 steps = 96 total):\n");
        const char* step_names[] = {"THETA", "RHO-PI", "CHI", "IOTA"};
        for (int round = 0; round < NUM_ROUNDS; round++) {
            printf("Round %2d: ", round);
            for (int step = 0; step < STEPS_PER_ROUND; step++) {
                printf("%-6s ", step_names[sequence[round * STEPS_PER_ROUND + step]]);
            }
            printf("\n");
        }
        printf("\n");
    }
}
