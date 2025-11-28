/*
 * Standalone Test 5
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
    printf("Test 5: Different Seeds, Same Initial State (3 seeds for debugging)\n");
    printf("====================================================================\n\n");
    
    int test_pass = 1;
    uint64_t seed_results[3][25];
    
    for (int i = 0; i < 3; i++) {
        char seed_msg[32];
        snprintf(seed_msg, sizeof(seed_msg), "Seed %d", i);
        uint8_t test_seed[32];
        sha256_hash((const uint8_t*)seed_msg, strlen(seed_msg), test_seed);
        
        printf("Testing: \"%s\"\n", seed_msg);
        printf("SHA-256: ");
        for (int j = 0; j < 16; j++) printf("%02x", test_seed[j]);
        printf("...\n");
        
        // First run
        memset(seed_results[i], 0, sizeof(seed_results[i]));
        seed_results[i][0] = 0x9999999999999999ULL;
        keccak_f_variant(seed_results[i], test_seed);
        printf("  Run 1: A[0]=0x%016" PRIx64 "\n", seed_results[i][0]);
        
        // Second run (verify determinism)
        uint64_t rerun[25];
        memset(rerun, 0, sizeof(rerun));
        rerun[0] = 0x9999999999999999ULL;
        keccak_f_variant(rerun, test_seed);
        printf("  Run 2: A[0]=0x%016" PRIx64 "\n", rerun[0]);
        
        if (!compare_states(seed_results[i], rerun)) {
            printf("  ✗ FAIL: Not deterministic!\n\n");
            test_pass = 0;
        } else {
            printf("  ✓ PASS: Deterministic\n\n");
        }
    }
    
    // Check all different
    printf("Checking uniqueness...\n");
    for (int i = 0; i < 3; i++) {
        for (int j = i + 1; j < 3; j++) {
            if (compare_states(seed_results[i], seed_results[j])) {
                printf("✗ Seed %d and Seed %d produce identical results!\n", i, j);
                test_pass = 0;
            }
        }
    }
    
    if (test_pass) {
        printf("✓ All seeds deterministic and unique\n");
    }
    
    return test_pass ? 0 : 1;
}
