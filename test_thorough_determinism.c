/*
 * Thorough Determinism Test for Keccak-f Variant
 * Tests multiple scenarios to ensure complete deterministic behavior
 */

#include <stdio.h>
#include <stdint.h>
#include <string.h>
#include <inttypes.h>
#include "keccak_f_variant.h"
#include "seed_generator.h"

// Helper to compare two states
static int compare_states(const uint64_t A[25], const uint64_t B[25]) {
    for (int i = 0; i < 25; i++) {
        if (A[i] != B[i]) return 0;
    }
    return 1;
}

// Helper to print full state
static void print_full_state(const uint64_t A[25], const char* label) {
    printf("%s:\n", label);
    for (int i = 0; i < 25; i++) {
        printf("  A[%2d] = 0x%016" PRIx64 "\n", i, A[i]);
    }
}

// Helper to print state summary
static void print_state_summary(const uint64_t A[25], const char* label) {
    printf("%s: A[0]=0x%016" PRIx64 ", A[1]=0x%016" PRIx64 ", A[24]=0x%016" PRIx64 "\n",
           label, A[0], A[1], A[24]);
}

int main(void) {
    printf("=================================================================\n");
    printf("THOROUGH DETERMINISM TEST\n");
    printf("=================================================================\n\n");

    int total_tests = 0;
    int passed_tests = 0;

    // Test 1: Multiple sequential runs with same input
    printf("Test 1: 10 Sequential Runs with Same Input\n");
    printf("-----------------------------------------------------------------\n");
    const char* msg1 = "Test message for determinism";
    uint8_t seed1[32];
    sha256_hash((const uint8_t*)msg1, strlen(msg1), seed1);
    
    printf("Message: \"%s\"\n", msg1);
    printf("Seed: ");
    for (int i = 0; i < 16; i++) printf("%02x", seed1[i]);
    printf("...\n\n");
    
    uint64_t states_test1[10][25];
    for (int run = 0; run < 10; run++) {
        memset(states_test1[run], 0, sizeof(states_test1[run]));
        states_test1[run][0] = 0xDEADBEEFCAFEBABEULL;
        states_test1[run][1] = 0x0123456789ABCDEFULL;
        keccak_f_variant(states_test1[run], seed1);
        
        if (run == 0) {
            print_state_summary(states_test1[run], "Run 1");
        }
    }
    
    int all_match = 1;
    for (int i = 1; i < 10; i++) {
        if (!compare_states(states_test1[0], states_test1[i])) {
            all_match = 0;
            printf("✗ FAIL: Run 1 and Run %d differ!\n", i + 1);
            char label[32];
            snprintf(label, sizeof(label), "Run %d", i + 1);
            print_state_summary(states_test1[i], label);
            break;
        }
    }
    
    total_tests++;
    if (all_match) {
        printf("✓ PASS: All 10 runs identical\n\n");
        passed_tests++;
    } else {
        printf("\n");
    }

    // Test 2: Interleaved runs with different inputs
    printf("Test 2: Interleaved Runs (A-B-A-B-A pattern)\n");
    printf("-----------------------------------------------------------------\n");
    const char* msgA = "Message A";
    const char* msgB = "Message B";
    uint8_t seedA[32], seedB[32];
    sha256_hash((const uint8_t*)msgA, strlen(msgA), seedA);
    sha256_hash((const uint8_t*)msgB, strlen(msgB), seedB);
    
    printf("Testing pattern: A -> B -> A -> B -> A\n\n");
    
    uint64_t stateA1[25], stateB1[25], stateA2[25], stateB2[25], stateA3[25];
    
    // Run A1
    memset(stateA1, 0, sizeof(stateA1));
    stateA1[0] = 0xAAAAAAAAAAAAAAAAULL;
    keccak_f_variant(stateA1, seedA);
    print_state_summary(stateA1, "A1");
    
    // Run B1
    memset(stateB1, 0, sizeof(stateB1));
    stateB1[0] = 0xBBBBBBBBBBBBBBBBULL;
    keccak_f_variant(stateB1, seedB);
    print_state_summary(stateB1, "B1");
    
    // Run A2
    memset(stateA2, 0, sizeof(stateA2));
    stateA2[0] = 0xAAAAAAAAAAAAAAAAULL;
    keccak_f_variant(stateA2, seedA);
    print_state_summary(stateA2, "A2");
    
    // Run B2
    memset(stateB2, 0, sizeof(stateB2));
    stateB2[0] = 0xBBBBBBBBBBBBBBBBULL;
    keccak_f_variant(stateB2, seedB);
    print_state_summary(stateB2, "B2");
    
    // Run A3
    memset(stateA3, 0, sizeof(stateA3));
    stateA3[0] = 0xAAAAAAAAAAAAAAAAULL;
    keccak_f_variant(stateA3, seedA);
    print_state_summary(stateA3, "A3");
    
    total_tests++;
    int test2_pass = compare_states(stateA1, stateA2) && 
                     compare_states(stateA2, stateA3) &&
                     compare_states(stateB1, stateB2);
    
    if (test2_pass) {
        printf("\n✓ PASS: A runs match (A1=A2=A3) and B runs match (B1=B2)\n\n");
        passed_tests++;
    } else {
        printf("\n✗ FAIL: Mismatch detected!\n");
        if (!compare_states(stateA1, stateA2)) printf("  A1 != A2\n");
        if (!compare_states(stateA2, stateA3)) printf("  A2 != A3\n");
        if (!compare_states(stateB1, stateB2)) printf("  B1 != B2\n");
        printf("\n");
    }

    // Test 3: Different initial states with same seed
    printf("Test 3: Various Initial States with Same Seed (10 patterns)\n");
    printf("-----------------------------------------------------------------\n");
    const char* fixed_msg = "Fixed seed for all runs";
    uint8_t fixed_seed[32];
    sha256_hash((const uint8_t*)fixed_msg, strlen(fixed_msg), fixed_seed);
    
    uint64_t init_values[] = {
        0x0000000000000000ULL,
        0xFFFFFFFFFFFFFFFFULL,
        0x123456789ABCDEF0ULL,
        0xFEDCBA9876543210ULL,
        0x5555555555555555ULL,
        0xAAAAAAAAAAAAAAAAULL,
        0x0123456789ABCDEFULL,
        0x1111111111111111ULL,
        0x8888888888888888ULL,
        0xCCCCCCCCCCCCCCCCULL
    };
    
    uint64_t results_test3[10][25];
    for (int i = 0; i < 10; i++) {
        memset(results_test3[i], 0, sizeof(results_test3[i]));
        results_test3[i][0] = init_values[i];
        keccak_f_variant(results_test3[i], fixed_seed);
    }
    
    // Run each twice to verify determinism
    int test3_pass = 1;
    for (int i = 0; i < 10; i++) {
        uint64_t rerun[25];
        memset(rerun, 0, sizeof(rerun));
        rerun[0] = init_values[i];
        keccak_f_variant(rerun, fixed_seed);
        
        if (!compare_states(results_test3[i], rerun)) {
            printf("✗ FAIL: Pattern %d (0x%016" PRIx64 ") not deterministic!\n", 
                   i + 1, init_values[i]);
            test3_pass = 0;
            break;
        }
    }
    
    // Ensure all patterns produce different results
    if (test3_pass) {
        for (int i = 0; i < 10; i++) {
            for (int j = i + 1; j < 10; j++) {
                if (compare_states(results_test3[i], results_test3[j])) {
                    printf("✗ FAIL: Pattern %d and %d produce identical results!\n", 
                           i + 1, j + 1);
                    test3_pass = 0;
                    break;
                }
            }
            if (!test3_pass) break;
        }
    }
    
    total_tests++;
    if (test3_pass) {
        printf("✓ PASS: All 10 patterns deterministic and produce unique outputs\n\n");
        passed_tests++;
    } else {
        printf("\n");
    }

    // Test 4: Rapid succession (100 runs)
    printf("Test 4: Rapid Succession (100 runs with same input)\n");
    printf("-----------------------------------------------------------------\n");
    const char* rapid_msg = "Rapid test";
    uint8_t rapid_seed[32];
    sha256_hash((const uint8_t*)rapid_msg, strlen(rapid_msg), rapid_seed);
    
    uint64_t reference_state[25];
    memset(reference_state, 0, sizeof(reference_state));
    reference_state[0] = 0x1234567890ABCDEFULL;
    keccak_f_variant(reference_state, rapid_seed);
    
    int test4_pass = 1;
    for (int i = 0; i < 100; i++) {
        uint64_t test_state[25];
        memset(test_state, 0, sizeof(test_state));
        test_state[0] = 0x1234567890ABCDEFULL;
        keccak_f_variant(test_state, rapid_seed);
        
        if (!compare_states(reference_state, test_state)) {
            printf("✗ FAIL: Run %d differs from reference!\n", i + 1);
            test4_pass = 0;
            break;
        }
    }
    
    total_tests++;
    if (test4_pass) {
        printf("✓ PASS: All 100 rapid runs identical\n\n");
        passed_tests++;
    } else {
        printf("\n");
    }

    // Test 5: Different seeds, same initial state
    printf("Test 5: Different Seeds, Same Initial State (20 seeds)\n");
    printf("-----------------------------------------------------------------\n");
    
    uint64_t seed_results[20][25];
    for (int i = 0; i < 20; i++) {
        char seed_msg[32];
        snprintf(seed_msg, sizeof(seed_msg), "Seed %d", i);
        uint8_t test_seed[32];
        sha256_hash((const uint8_t*)seed_msg, strlen(seed_msg), test_seed);
        
        memset(seed_results[i], 0, sizeof(seed_results[i]));
        seed_results[i][0] = 0x9999999999999999ULL;
        keccak_f_variant(seed_results[i], test_seed);
        
        // Verify determinism
        uint64_t rerun[25];
        memset(rerun, 0, sizeof(rerun));
        rerun[0] = 0x9999999999999999ULL;
        keccak_f_variant(rerun, test_seed);
        
        if (!compare_states(seed_results[i], rerun)) {
            printf("✗ FAIL: Seed %d not deterministic!\n", i);
            test4_pass = 0;
            break;
        }
    }
    
    // Ensure all different seeds produce different results
    int test5_pass = 1;
    for (int i = 0; i < 20; i++) {
        for (int j = i + 1; j < 20; j++) {
            if (compare_states(seed_results[i], seed_results[j])) {
                printf("✗ FAIL: Seed %d and %d produce identical results!\n", i, j);
                test5_pass = 0;
                break;
            }
        }
        if (!test5_pass) break;
    }
    
    total_tests++;
    if (test5_pass) {
        printf("✓ PASS: All 20 seeds deterministic and produce unique outputs\n\n");
        passed_tests++;
    } else {
        printf("\n");
    }

    // Test 6: Edge cases
    printf("Test 6: Edge Cases\n");
    printf("-----------------------------------------------------------------\n");
    
    // Empty message
    uint8_t empty_seed[32];
    sha256_hash((const uint8_t*)"", 0, empty_seed);
    
    uint64_t empty1[25], empty2[25], empty3[25];
    memset(empty1, 0, sizeof(empty1));
    memset(empty2, 0, sizeof(empty2));
    memset(empty3, 0, sizeof(empty3));
    
    keccak_f_variant(empty1, empty_seed);
    keccak_f_variant(empty2, empty_seed);
    keccak_f_variant(empty3, empty_seed);
    
    int empty_match = compare_states(empty1, empty2) && compare_states(empty2, empty3);
    
    // All zeros state
    uint8_t zero_seed[32] = {0};
    uint64_t zero1[25], zero2[25];
    memset(zero1, 0, sizeof(zero1));
    memset(zero2, 0, sizeof(zero2));
    
    keccak_f_variant(zero1, zero_seed);
    keccak_f_variant(zero2, zero_seed);
    
    int zero_match = compare_states(zero1, zero2);
    
    // All ones state
    uint8_t ones_seed[32];
    memset(ones_seed, 0xFF, 32);
    uint64_t ones1[25], ones2[25];
    memset(ones1, 0xFF, sizeof(ones1));
    memset(ones2, 0xFF, sizeof(ones2));
    
    keccak_f_variant(ones1, ones_seed);
    keccak_f_variant(ones2, ones_seed);
    
    int ones_match = compare_states(ones1, ones2);
    
    total_tests++;
    if (empty_match && zero_match && ones_match) {
        printf("✓ PASS: Empty message, all-zeros, and all-ones are deterministic\n\n");
        passed_tests++;
    } else {
        printf("✗ FAIL: Edge case mismatch!\n");
        if (!empty_match) printf("  Empty message not deterministic\n");
        if (!zero_match) printf("  All-zeros not deterministic\n");
        if (!ones_match) printf("  All-ones not deterministic\n");
        printf("\n");
    }

    // Test 7: Long sequence with state carried forward
    printf("Test 7: Long Sequence (50 iterations, each using previous output)\n");
    printf("-----------------------------------------------------------------\n");
    
    uint8_t seq_seed[32];
    sha256_hash((const uint8_t*)"Sequential", 10, seq_seed);
    
    uint64_t seq1[25], seq2[25];
    memset(seq1, 0, sizeof(seq1));
    memset(seq2, 0, sizeof(seq2));
    seq1[0] = seq2[0] = 0x1111111111111111ULL;
    
    for (int i = 0; i < 50; i++) {
        keccak_f_variant(seq1, seq_seed);
        keccak_f_variant(seq2, seq_seed);
        
        if (!compare_states(seq1, seq2)) {
            printf("✗ FAIL: Sequences diverge at iteration %d!\n", i + 1);
            test4_pass = 0;
            break;
        }
    }
    
    total_tests++;
    if (compare_states(seq1, seq2)) {
        printf("✓ PASS: 50 sequential iterations remain identical\n");
        print_state_summary(seq1, "Final state");
        printf("\n");
        passed_tests++;
    } else {
        printf("\n");
    }

    // Final summary
    printf("=================================================================\n");
    printf("FINAL RESULTS: %d / %d tests passed\n", passed_tests, total_tests);
    printf("=================================================================\n");
    
    if (passed_tests == total_tests) {
        printf("\n✓✓✓ ALL TESTS PASSED ✓✓✓\n");
        printf("\nDeterminism fully verified across:\n");
        printf("  • 10 sequential runs with same input\n");
        printf("  • Interleaved execution (A-B-A-B-A pattern)\n");
        printf("  • 10 different initial states with same seed\n");
        printf("  • 100 rapid succession runs\n");
        printf("  • 20 different seeds with same initial state\n");
        printf("  • Edge cases (empty, all-zeros, all-ones)\n");
        printf("  • 50-iteration sequential chain\n");
        printf("\nTotal operations tested: 200+ deterministic runs\n");
    } else {
        printf("\n✗✗✗ SOME TESTS FAILED ✗✗✗\n");
        printf("Determinism issues detected!\n");
    }
    
    printf("=================================================================\n");

    return (passed_tests == total_tests) ? 0 : 1;
}
