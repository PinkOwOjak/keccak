/*
 * Example: Basic usage of Keccak-f Variant Library
 * 
 * This demonstrates how to use the variant Keccak-f permutation
 * with different seeds to get different (but deterministic) outputs.
 */

#include <stdio.h>
#include <stdint.h>
#include <string.h>
#include <inttypes.h>
#include "keccak_f_variant.h"

void print_state(const uint64_t state[25], const char* label) {
    printf("%s:\n", label);
    printf("  state[0]  = 0x%016" PRIx64 "\n", state[0]);
    printf("  state[1]  = 0x%016" PRIx64 "\n", state[1]);
    printf("  state[24] = 0x%016" PRIx64 "\n", state[24]);
    printf("\n");
}

int main(void) {
    printf("=======================================================\n");
    printf("  Keccak-f Variant Library - Basic Example\n");
    printf("=======================================================\n\n");
    
    // Example 1: Basic usage
    printf("Example 1: Basic Usage\n");
    printf("----------------------\n");
    
    uint64_t state1[25] = {0};
    state1[0] = 0x0123456789ABCDEFULL;
    state1[1] = 0xFEDCBA9876543210ULL;
    
    print_state(state1, "Initial state");
    
    const char *seed1 = "MyApplicationSeed";
    keccak_f_with_seed(state1, seed1);
    
    print_state(state1, "After Keccak-f (seed: \"MyApplicationSeed\")");
    
    // Example 2: Different seed produces different output
    printf("\nExample 2: Different Seed = Different Output\n");
    printf("---------------------------------------------\n");
    
    uint64_t state2[25] = {0};
    state2[0] = 0x0123456789ABCDEFULL;
    state2[1] = 0xFEDCBA9876543210ULL;
    
    const char *seed2 = "DifferentSeed";
    keccak_f_with_seed(state2, seed2);
    
    print_state(state2, "After Keccak-f (seed: \"DifferentSeed\")");
    
    // Example 3: Determinism - same input + seed = same output
    printf("\nExample 3: Determinism Verification\n");
    printf("------------------------------------\n");
    
    uint64_t state3[25] = {0};
    state3[0] = 0x0123456789ABCDEFULL;
    state3[1] = 0xFEDCBA9876543210ULL;
    
    keccak_f_with_seed(state3, seed1);  // Same seed as Example 1
    
    if (memcmp(state1, state3, sizeof(state1)) == 0) {
        printf("✓ PASS: Same seed produces identical output\n");
        printf("  state1[0] = 0x%016" PRIx64 "\n", state1[0]);
        printf("  state3[0] = 0x%016" PRIx64 " (MATCH)\n\n", state3[0]);
    } else {
        printf("✗ FAIL: Outputs differ (non-deterministic!)\n\n");
    }
    
    // Example 4: Multiple rounds
    printf("\nExample 4: Chaining Multiple Permutations\n");
    printf("------------------------------------------\n");
    
    uint64_t state4[25] = {0};
    state4[0] = 0x9999999999999999ULL;
    
    printf("Initial:     0x%016" PRIx64 "\n", state4[0]);
    
    keccak_f_with_seed(state4, "Round1");
    printf("After Round 1: 0x%016" PRIx64 "\n", state4[0]);
    
    keccak_f_with_seed(state4, "Round2");
    printf("After Round 2: 0x%016" PRIx64 "\n", state4[0]);
    
    keccak_f_with_seed(state4, "Round3");
    printf("After Round 3: 0x%016" PRIx64 "\n\n", state4[0]);
    
    printf("=======================================================\n");
    printf("  All examples completed successfully!\n");
    printf("=======================================================\n");
    
    return 0;
}
