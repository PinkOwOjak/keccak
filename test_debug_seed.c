/*
 * Debug test for Test 5 failure
 */

#include <stdio.h>
#include <stdint.h>
#include <string.h>
#include <inttypes.h>
#include "keccak_f_variant.h"
#include "seed_generator.h"

static int compare_states(const uint64_t A[25], const uint64_t B[25]) {
    for (int i = 0; i < 25; i++) {
        if (A[i] != B[i]) return 0;
    }
    return 1;
}

int main(void) {
    printf("Debug Test: Checking Seed 1 determinism\n");
    printf("========================================\n\n");
    
    char seed_msg[32];
    snprintf(seed_msg, sizeof(seed_msg), "Seed %d", 1);
    
    printf("Message: \"%s\"\n", seed_msg);
    
    uint8_t test_seed[32];
    sha256_hash((const uint8_t*)seed_msg, strlen(seed_msg), test_seed);
    
    printf("SHA-256 seed: ");
    for (int i = 0; i < 32; i++) printf("%02x", test_seed[i]);
    printf("\n\n");
    
    // First run
    uint64_t state1[25];
    memset(state1, 0, sizeof(state1));
    state1[0] = 0x9999999999999999ULL;
    printf("Before run 1: state[0] = 0x%016" PRIx64 "\n", state1[0]);
    keccak_f_variant(state1, test_seed);
    printf("After run 1:  state[0] = 0x%016" PRIx64 "\n", state1[0]);
    printf("              state[1] = 0x%016" PRIx64 "\n", state1[1]);
    printf("              state[2] = 0x%016" PRIx64 "\n\n", state1[2]);
    
    // Second run
    uint64_t state2[25];
    memset(state2, 0, sizeof(state2));
    state2[0] = 0x9999999999999999ULL;
    printf("Before run 2: state[0] = 0x%016" PRIx64 "\n", state2[0]);
    keccak_f_variant(state2, test_seed);
    printf("After run 2:  state[0] = 0x%016" PRIx64 "\n", state2[0]);
    printf("              state[1] = 0x%016" PRIx64 "\n", state2[1]);
    printf("              state[2] = 0x%016" PRIx64 "\n\n", state2[2]);
    
    // Third run
    uint64_t state3[25];
    memset(state3, 0, sizeof(state3));
    state3[0] = 0x9999999999999999ULL;
    printf("Before run 3: state[0] = 0x%016" PRIx64 "\n", state3[0]);
    keccak_f_variant(state3, test_seed);
    printf("After run 3:  state[0] = 0x%016" PRIx64 "\n", state3[0]);
    printf("              state[1] = 0x%016" PRIx64 "\n", state3[1]);
    printf("              state[2] = 0x%016" PRIx64 "\n\n", state3[2]);
    
    // Compare
    printf("Comparison:\n");
    if (compare_states(state1, state2)) {
        printf("✓ Run 1 == Run 2\n");
    } else {
        printf("✗ Run 1 != Run 2\n");
    }
    
    if (compare_states(state2, state3)) {
        printf("✓ Run 2 == Run 3\n");
    } else {
        printf("✗ Run 2 != Run 3\n");
    }
    
    if (compare_states(state1, state3)) {
        printf("✓ Run 1 == Run 3\n");
    } else {
        printf("✗ Run 1 != Run 3\n");
    }
    
    int all_match = compare_states(state1, state2) && compare_states(state2, state3);
    printf("\n%s\n", all_match ? "✓ ALL DETERMINISTIC" : "✗ NON-DETERMINISTIC");
    
    return all_match ? 0 : 1;
}
