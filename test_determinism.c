/*
 * Enhanced Determinism Test for Keccak-f Variant
 * Tests multiple runs with same inputs to verify determinism
 */

#include <stdio.h>
#include <stdint.h>
#include <string.h>
#include <inttypes.h>
#include "keccak_f_variant.h"
#include "variant_wrappers.h"
#include "seed_generator.h"

// Helper to compare two states
static int compare_states(const uint64_t A[25], const uint64_t B[25]) {
    for (int i = 0; i < 25; i++) {
        if (A[i] != B[i]) {
            return 0; // Different
        }
    }
    return 1; // Same
}

// Helper to print state differences
static void print_differences(const uint64_t A[25], const uint64_t B[25], const char* label) {
    printf("%s:\n", label);
    for (int i = 0; i < 25; i++) {
        if (A[i] != B[i]) {
            printf("  Lane[%d]: 0x%016" PRIx64 " vs 0x%016" PRIx64 "\n", i, A[i], B[i]);
        }
    }
}

// Helper to print first few lanes
static void print_state_summary(const uint64_t A[25], const char* label) {
    printf("%s:\n", label);
    printf("  A[0] = 0x%016" PRIx64 "\n", A[0]);
    printf("  A[1] = 0x%016" PRIx64 "\n", A[1]);
    printf("  A[2] = 0x%016" PRIx64 "\n", A[2]);
}

int main(void) {
    printf("=================================================================\n");
    printf("Enhanced Determinism Test for Keccak-f Variant\n");
    printf("=================================================================\n\n");

    int total_tests = 0;
    int passed_tests = 0;

    // Test 1: Simple message, run 3 times
    printf("Test 1: Simple Message - Three Runs\n");
    printf("-----------------------------------------------------------------\n");
    
    const char* msg1 = "Hello, World!";
    uint8_t seed1[32];
    sha256_hash((const uint8_t*)msg1, strlen(msg1), seed1);
    
    printf("Message: \"%s\"\n", msg1);
    printf("SHA-256 seed: ");
    for (int i = 0; i < 32; i++) printf("%02x", seed1[i]);
    printf("\n\n");
    
    // Run 1
    uint64_t state1a[25];
    memset(state1a, 0, sizeof(state1a));
    state1a[0] = 0x123456789ABCDEF0ULL;
    state1a[1] = 0xFEDCBA9876543210ULL;
    keccak_f_variant(state1a, seed1);
    print_state_summary(state1a, "Run 1");
    
    // Run 2 (same initial state)
    uint64_t state1b[25];
    memset(state1b, 0, sizeof(state1b));
    state1b[0] = 0x123456789ABCDEF0ULL;
    state1b[1] = 0xFEDCBA9876543210ULL;
    keccak_f_variant(state1b, seed1);
    print_state_summary(state1b, "Run 2");
    
    // Run 3 (same initial state)
    uint64_t state1c[25];
    memset(state1c, 0, sizeof(state1c));
    state1c[0] = 0x123456789ABCDEF0ULL;
    state1c[1] = 0xFEDCBA9876543210ULL;
    keccak_f_variant(state1c, seed1);
    print_state_summary(state1c, "Run 3");
    
    total_tests++;
    if (compare_states(state1a, state1b) && compare_states(state1b, state1c)) {
        printf("✓ PASS: All three runs produce identical results\n\n");
        passed_tests++;
    } else {
        printf("✗ FAIL: Runs produce different results!\n");
        if (!compare_states(state1a, state1b)) {
            print_differences(state1a, state1b, "Differences between Run 1 and Run 2");
        }
        if (!compare_states(state1b, state1c)) {
            print_differences(state1b, state1c, "Differences between Run 2 and Run 3");
        }
        printf("\n");
    }

    // Test 2: Different message, also run 3 times
    printf("Test 2: Different Message - Three Runs\n");
    printf("-----------------------------------------------------------------\n");
    
    const char* msg2 = "Different input";
    uint8_t seed2[32];
    sha256_hash((const uint8_t*)msg2, strlen(msg2), seed2);
    
    printf("Message: \"%s\"\n", msg2);
    printf("SHA-256 seed: ");
    for (int i = 0; i < 32; i++) printf("%02x", seed2[i]);
    printf("\n\n");
    
    // Run 1
    uint64_t state2a[25];
    memset(state2a, 0, sizeof(state2a));
    state2a[0] = 0x123456789ABCDEF0ULL;
    state2a[1] = 0xFEDCBA9876543210ULL;
    keccak_f_variant(state2a, seed2);
    print_state_summary(state2a, "Run 1");
    
    // Run 2
    uint64_t state2b[25];
    memset(state2b, 0, sizeof(state2b));
    state2b[0] = 0x123456789ABCDEF0ULL;
    state2b[1] = 0xFEDCBA9876543210ULL;
    keccak_f_variant(state2b, seed2);
    print_state_summary(state2b, "Run 2");
    
    // Run 3
    uint64_t state2c[25];
    memset(state2c, 0, sizeof(state2c));
    state2c[0] = 0x123456789ABCDEF0ULL;
    state2c[1] = 0xFEDCBA9876543210ULL;
    keccak_f_variant(state2c, seed2);
    print_state_summary(state2c, "Run 3");
    
    total_tests++;
    if (compare_states(state2a, state2b) && compare_states(state2b, state2c)) {
        printf("✓ PASS: All three runs produce identical results\n\n");
        passed_tests++;
    } else {
        printf("✗ FAIL: Runs produce different results!\n");
        if (!compare_states(state2a, state2b)) {
            print_differences(state2a, state2b, "Differences between Run 1 and Run 2");
        }
        if (!compare_states(state2b, state2c)) {
            print_differences(state2b, state2c, "Differences between Run 2 and Run 3");
        }
        printf("\n");
    }

    // Test 3: Verify different messages produce different results
    printf("Test 3: Different Messages Should Produce Different Results\n");
    printf("-----------------------------------------------------------------\n");
    
    total_tests++;
    if (!compare_states(state1a, state2a)) {
        printf("✓ PASS: Different messages produce different results\n\n");
        passed_tests++;
    } else {
        printf("✗ FAIL: Different messages produce identical results!\n\n");
    }

    // Test 4: Zero initial state
    printf("Test 4: Zero Initial State - Three Runs\n");
    printf("-----------------------------------------------------------------\n");
    
    printf("Message: \"%s\" (reusing seed from Test 1)\n\n", msg1);
    
    uint64_t state4a[25], state4b[25], state4c[25];
    
    memset(state4a, 0, sizeof(state4a));
    keccak_f_variant(state4a, seed1);
    print_state_summary(state4a, "Run 1");
    
    memset(state4b, 0, sizeof(state4b));
    keccak_f_variant(state4b, seed1);
    print_state_summary(state4b, "Run 2");
    
    memset(state4c, 0, sizeof(state4c));
    keccak_f_variant(state4c, seed1);
    print_state_summary(state4c, "Run 3");
    
    total_tests++;
    if (compare_states(state4a, state4b) && compare_states(state4b, state4c)) {
        printf("✓ PASS: All three runs with zero state produce identical results\n\n");
        passed_tests++;
    } else {
        printf("✗ FAIL: Runs with zero state produce different results!\n");
        if (!compare_states(state4a, state4b)) {
            print_differences(state4a, state4b, "Differences between Run 1 and Run 2");
        }
        printf("\n");
    }

    // Summary
    printf("=================================================================\n");
    printf("Test Summary: %d / %d tests passed\n", passed_tests, total_tests);
    if (passed_tests == total_tests) {
        printf("✓ ALL TESTS PASSED - Determinism verified!\n");
    } else {
        printf("✗ SOME TESTS FAILED - Determinism issue detected!\n");
    }
    printf("=================================================================\n");

    return (passed_tests == total_tests) ? 0 : 1;
}
