/*
 * Comprehensive Determinism and Collision Test
 * Tests repeated execution with various inputs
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
        if (A[i] != B[i]) return 0;
    }
    return 1;
}

// Helper to print hash (first 32 bytes from state)
static void print_hash(const uint64_t A[25], const char* label) {
    printf("%s: ", label);
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 8; j++) {
            uint8_t byte = (A[i] >> (j * 8)) & 0xFF;
            printf("%02x", byte);
        }
    }
    printf("\n");
}

int main(void) {
    printf("=================================================================\n");
    printf("Comprehensive Determinism Test\n");
    printf("=================================================================\n\n");

    int total_tests = 0;
    int passed_tests = 0;

    // Test set 1: Repeated execution with same input
    printf("Test Set 1: Repeated Execution (5 times each)\n");
    printf("-----------------------------------------------------------------\n");
    
    const char* test_messages[] = {
        "Hello, World!",
        "Test message 123",
        "",  // Empty string
        "A",  // Single character
        "The quick brown fox jumps over the lazy dog",
        "1234567890",
        "!@#$%^&*()",
        "Multi\nLine\nTest"
    };
    
    int num_messages = sizeof(test_messages) / sizeof(test_messages[0]);
    
    for (int msg_idx = 0; msg_idx < num_messages; msg_idx++) {
        const char* msg = test_messages[msg_idx];
        printf("\nMessage %d: \"%s\"\n", msg_idx + 1, 
               strlen(msg) == 0 ? "(empty)" : msg);
        
        // Generate seed
        uint8_t seed[32];
        sha256_hash((const uint8_t*)msg, strlen(msg), seed);
        
        // Run 5 times
        uint64_t states[5][25];
        for (int run = 0; run < 5; run++) {
            memset(states[run], 0, sizeof(states[run]));
            states[run][0] = 0xDEADBEEFCAFEBABEULL;
            states[run][1] = 0x0123456789ABCDEFULL;
            keccak_f_variant(states[run], seed);
        }
        
        // Compare all runs
        int all_match = 1;
        for (int i = 1; i < 5; i++) {
            if (!compare_states(states[0], states[i])) {
                all_match = 0;
                break;
            }
        }
        
        total_tests++;
        if (all_match) {
            printf("  ✓ PASS: All 5 runs identical\n");
            print_hash(states[0], "  Hash");
            passed_tests++;
        } else {
            printf("  ✗ FAIL: Runs differ!\n");
            for (int i = 0; i < 5; i++) {
                char label[32];
                sprintf(label, "  Run %d", i + 1);
                print_hash(states[i], label);
            }
        }
    }

    // Test set 2: Similar inputs should produce different outputs
    printf("\n\nTest Set 2: Similar Inputs Produce Different Outputs\n");
    printf("-----------------------------------------------------------------\n");
    
    const char* similar_msgs[][2] = {
        {"Hello, World!", "Hello, World?"},
        {"Test", "test"},
        {"ABC", "ABD"},
        {"12345", "123456"},
        {"a", "A"}
    };
    
    int num_pairs = sizeof(similar_msgs) / sizeof(similar_msgs[0]);
    
    for (int pair_idx = 0; pair_idx < num_pairs; pair_idx++) {
        const char* msg1 = similar_msgs[pair_idx][0];
        const char* msg2 = similar_msgs[pair_idx][1];
        
        printf("\nPair %d: \"%s\" vs \"%s\"\n", pair_idx + 1, msg1, msg2);
        
        uint8_t seed1[32], seed2[32];
        sha256_hash((const uint8_t*)msg1, strlen(msg1), seed1);
        sha256_hash((const uint8_t*)msg2, strlen(msg2), seed2);
        
        uint64_t state1[25], state2[25];
        memset(state1, 0, sizeof(state1));
        memset(state2, 0, sizeof(state2));
        state1[0] = state2[0] = 0x1111111111111111ULL;
        
        keccak_f_variant(state1, seed1);
        keccak_f_variant(state2, seed2);
        
        total_tests++;
        if (!compare_states(state1, state2)) {
            printf("  ✓ PASS: Different outputs\n");
            print_hash(state1, "  Hash 1");
            print_hash(state2, "  Hash 2");
            passed_tests++;
        } else {
            printf("  ✗ FAIL: Identical outputs (collision!)\n");
        }
    }

    // Test set 3: Different initial states with same seed
    printf("\n\nTest Set 3: Different Initial States with Same Seed\n");
    printf("-----------------------------------------------------------------\n");
    
    const char* fixed_msg = "Fixed seed message";
    uint8_t fixed_seed[32];
    sha256_hash((const uint8_t*)fixed_msg, strlen(fixed_msg), fixed_seed);
    
    printf("Using message: \"%s\"\n", fixed_msg);
    
    uint64_t init_patterns[][2] = {
        {0x0000000000000000ULL, 0x0000000000000000ULL},
        {0xFFFFFFFFFFFFFFFFULL, 0xFFFFFFFFFFFFFFFFULL},
        {0x123456789ABCDEF0ULL, 0xFEDCBA9876543210ULL},
        {0x5555555555555555ULL, 0xAAAAAAAAAAAAAAAAULL},
        {0x0123456789ABCDEFULL, 0xFEDCBA9876543210ULL}
    };
    
    int num_patterns = sizeof(init_patterns) / sizeof(init_patterns[0]);
    uint64_t results[5][25];
    
    for (int p = 0; p < num_patterns; p++) {
        memset(results[p], 0, sizeof(results[p]));
        results[p][0] = init_patterns[p][0];
        results[p][1] = init_patterns[p][1];
        keccak_f_variant(results[p], fixed_seed);
        
        char label[64];
        sprintf(label, "\nPattern %d (0x%016" PRIx64 ", 0x%016" PRIx64 ")", 
                p + 1, init_patterns[p][0], init_patterns[p][1]);
        print_hash(results[p], label);
    }
    
    // Check all different
    int all_different = 1;
    for (int i = 0; i < num_patterns; i++) {
        for (int j = i + 1; j < num_patterns; j++) {
            if (compare_states(results[i], results[j])) {
                all_different = 0;
                printf("  Warning: Pattern %d and %d produced same result!\n", i+1, j+1);
            }
        }
    }
    
    total_tests++;
    if (all_different) {
        printf("\n  ✓ PASS: All patterns produce different outputs\n");
        passed_tests++;
    } else {
        printf("\n  ✗ FAIL: Some patterns produced identical outputs\n");
    }

    // Test set 4: Sequential runs don't affect each other
    printf("\n\nTest Set 4: Sequential Runs Don't Interfere\n");
    printf("-----------------------------------------------------------------\n");
    
    const char* seq_msg = "Sequential test";
    uint8_t seq_seed[32];
    sha256_hash((const uint8_t*)seq_msg, strlen(seq_msg), seq_seed);
    
    // Run once
    uint64_t state_a[25];
    memset(state_a, 0, sizeof(state_a));
    state_a[0] = 0xAAAAAAAAAAAAAAAAULL;
    keccak_f_variant(state_a, seq_seed);
    
    // Run with different input
    uint64_t state_b[25];
    memset(state_b, 0, sizeof(state_b));
    state_b[0] = 0xBBBBBBBBBBBBBBBBULL;
    uint8_t other_seed[32];
    sha256_hash((const uint8_t*)"Other message", 13, other_seed);
    keccak_f_variant(state_b, other_seed);
    
    // Run first input again
    uint64_t state_c[25];
    memset(state_c, 0, sizeof(state_c));
    state_c[0] = 0xAAAAAAAAAAAAAAAAULL;
    keccak_f_variant(state_c, seq_seed);
    
    total_tests++;
    if (compare_states(state_a, state_c)) {
        printf("  ✓ PASS: First run matches third run (no interference)\n");
        print_hash(state_a, "  Run 1 & 3");
        print_hash(state_b, "  Run 2 (different)");
        passed_tests++;
    } else {
        printf("  ✗ FAIL: First and third runs differ!\n");
        print_hash(state_a, "  Run 1");
        print_hash(state_b, "  Run 2");
        print_hash(state_c, "  Run 3");
    }

    // Final summary
    printf("\n=================================================================\n");
    printf("FINAL RESULTS: %d / %d tests passed\n", passed_tests, total_tests);
    printf("=================================================================\n");
    
    if (passed_tests == total_tests) {
        printf("\n✓✓✓ ALL TESTS PASSED ✓✓✓\n");
        printf("Determinism fully verified across:\n");
        printf("  - Multiple runs with same input\n");
        printf("  - Similar inputs producing different outputs\n");
        printf("  - Different initial states\n");
        printf("  - Sequential execution without interference\n");
    } else {
        printf("\n✗✗✗ SOME TESTS FAILED ✗✗✗\n");
        printf("Determinism issues detected!\n");
    }
    
    printf("=================================================================\n");

    return (passed_tests == total_tests) ? 0 : 1;
}
