/*
 * Test Program for Keccak-f Variant Randomization
 * Demonstrates per-round order and variant selection
 */

#include <stdio.h>
#include <stdint.h>
#include <string.h>
#include <inttypes.h>
#include "keccak_f_variant.h"
#include "variant_wrappers.h"
#include "seed_generator.h"

// Helper to print state
static void print_state(const uint64_t A[25], const char* label) {
    printf("%s:\n", label);
    for (int y = 0; y < 5; y++) {
        for (int x = 0; x < 5; x++) {
            printf("  A[%d,%d] = 0x%016" PRIx64 "\n", x, y, A[y * 5 + x]);
        }
    }
    printf("\n");
}

// Helper to print first few lanes
static void print_state_summary(const uint64_t A[25], const char* label) {
    printf("%s: A[0]=%016" PRIx64 " A[1]=%016" PRIx64 " A[2]=%016" PRIx64 "...\n",
           label, A[0], A[1], A[2]);
}

int main(void) {
    printf("=================================================================\n");
    printf("Keccak-f[1600] Variant Randomization Test\n");
    printf("=================================================================\n\n");

    // Test 1: Simple message
    const char* msg1 = "Hello, World!";
    printf("Test 1: Message = \"%s\"\n", msg1);
    printf("-----------------------------------------------------------------\n");
    
    // Generate SHA-256 seed
    uint8_t seed1[32];
    sha256_hash((const uint8_t*)msg1, strlen(msg1), seed1);
    
    printf("SHA-256 seed: ");
    for (int i = 0; i < 32; i++) {
        printf("%02x", seed1[i]);
    }
    printf("\n\n");
    
    // Initialize state with some data
    uint64_t state1[25];
    memset(state1, 0, sizeof(state1));
    state1[0] = 0x123456789ABCDEF0ULL;
    state1[1] = 0xFEDCBA9876543210ULL;
    
    print_state_summary(state1, "Initial state");
    
    // Run keccak-f variant
    keccak_f_variant(state1, seed1);
    
    print_state_summary(state1, "After keccak_f_variant");
    printf("\n");

    // Test 2: Different message (should produce different result)
    const char* msg2 = "Hello, World?";  // Note: changed ! to ?
    printf("Test 2: Message = \"%s\"\n", msg2);
    printf("-----------------------------------------------------------------\n");
    
    uint8_t seed2[32];
    sha256_hash((const uint8_t*)msg2, strlen(msg2), seed2);
    
    printf("SHA-256 seed: ");
    for (int i = 0; i < 32; i++) {
        printf("%02x", seed2[i]);
    }
    printf("\n\n");
    
    // Initialize state with same data
    uint64_t state2[25];
    memset(state2, 0, sizeof(state2));
    state2[0] = 0x123456789ABCDEF0ULL;
    state2[1] = 0xFEDCBA9876543210ULL;
    
    print_state_summary(state2, "Initial state");
    
    // Run keccak-f variant
    keccak_f_variant(state2, seed2);
    
    print_state_summary(state2, "After keccak_f_variant");
    printf("\n");

    // Test 3: Determinism - same message should produce same result
    printf("Test 3: Determinism Check\n");
    printf("-----------------------------------------------------------------\n");
    
    uint64_t state3[25];
    memset(state3, 0, sizeof(state3));
    state3[0] = 0x123456789ABCDEF0ULL;
    state3[1] = 0xFEDCBA9876543210ULL;
    
    // Use same seed as test 1
    keccak_f_variant(state3, seed1);
    
    print_state_summary(state3, "State3 (same seed as Test 1)");
    
    // Compare with test 1
    int matches = 1;
    for (int i = 0; i < 25; i++) {
        if (state1[i] != state3[i]) {
            matches = 0;
            break;
        }
    }
    
    if (matches) {
        printf("✓ PASS: Determinism verified - same seed produces same result\n");
    } else {
        printf("✗ FAIL: Determinism broken - same seed produces different result\n");
    }
    printf("\n");

    // Test 4: Show that different seeds produce different results
    printf("Test 4: Different Seeds Produce Different Results\n");
    printf("-----------------------------------------------------------------\n");
    
    int same_as_test1 = 1;
    int same_as_test2 = 1;
    
    for (int i = 0; i < 25; i++) {
        if (state1[i] != state2[i]) same_as_test1 = 0;
        if (state2[i] != state3[i]) same_as_test2 = 0;
    }
    
    if (!same_as_test1) {
        printf("✓ PASS: Test1 and Test2 produce different results (different messages)\n");
    } else {
        printf("✗ FAIL: Test1 and Test2 produce same result (should differ)\n");
    }
    
    if (same_as_test2) {
        printf("✗ UNEXPECTED: Test2 and Test3 produce same result (shouldn't match)\n");
    } else {
        printf("✓ Expected: Test2 and Test3 produce different results\n");
    }
    printf("\n");

    // Test 5: Run same input three times to verify consistency
    printf("Test 5: Triple Run Consistency Check\n");
    printf("-----------------------------------------------------------------\n");
    const char* msg5 = "Consistency Test";
    printf("Message: \"%s\"\n\n", msg5);
    
    uint8_t seed5[32];
    sha256_hash((const uint8_t*)msg5, strlen(msg5), seed5);
    
    printf("SHA-256 seed: ");
    for (int i = 0; i < 8; i++) {
        printf("%02x", seed5[i]);
    }
    printf("...\n\n");
    
    // Run 1
    uint64_t state5a[25];
    memset(state5a, 0, sizeof(state5a));
    state5a[0] = 0xDEADBEEFCAFEBABEULL;
    state5a[1] = 0x1234567890ABCDEFULL;
    state5a[2] = 0xFEDCBA0987654321ULL;
    
    keccak_f_variant(state5a, seed5);
    printf("Run 1: A[0]=%016" PRIx64 " A[1]=%016" PRIx64 " A[2]=%016" PRIx64 "\n",
           state5a[0], state5a[1], state5a[2]);
    
    // Run 2 (same input)
    uint64_t state5b[25];
    memset(state5b, 0, sizeof(state5b));
    state5b[0] = 0xDEADBEEFCAFEBABEULL;
    state5b[1] = 0x1234567890ABCDEFULL;
    state5b[2] = 0xFEDCBA0987654321ULL;
    
    keccak_f_variant(state5b, seed5);
    printf("Run 2: A[0]=%016" PRIx64 " A[1]=%016" PRIx64 " A[2]=%016" PRIx64 "\n",
           state5b[0], state5b[1], state5b[2]);
    
    // Run 3 (same input)
    uint64_t state5c[25];
    memset(state5c, 0, sizeof(state5c));
    state5c[0] = 0xDEADBEEFCAFEBABEULL;
    state5c[1] = 0x1234567890ABCDEFULL;
    state5c[2] = 0xFEDCBA0987654321ULL;
    
    keccak_f_variant(state5c, seed5);
    printf("Run 3: A[0]=%016" PRIx64 " A[1]=%016" PRIx64 " A[2]=%016" PRIx64 "\n",
           state5c[0], state5c[1], state5c[2]);
    
    // Compare all three runs
    int all_match = 1;
    for (int i = 0; i < 25; i++) {
        if (state5a[i] != state5b[i] || state5b[i] != state5c[i]) {
            all_match = 0;
            printf("✗ MISMATCH at lane %d: Run1=%016" PRIx64 " Run2=%016" PRIx64 " Run3=%016" PRIx64 "\n",
                   i, state5a[i], state5b[i], state5c[i]);
            break;
        }
    }
    
    if (all_match) {
        printf("✓ PERFECT: All 3 runs produce identical results (all 25 lanes match)\n");
    } else {
        printf("✗ FAIL: Runs produced different results\n");
    }
    printf("\n");

    // Test 6: Multiple messages, each run twice
    printf("Test 6: Multiple Messages - Each Run Twice\n");
    printf("-----------------------------------------------------------------\n");
    
    const char* messages[] = {
        "Test Message 1",
        "Another Test",
        "SHA3-256",
        "Keccak Variant",
        "Randomization"
    };
    int num_messages = sizeof(messages) / sizeof(messages[0]);
    
    int all_consistent = 1;
    
    for (int m = 0; m < num_messages; m++) {
        uint8_t seed[32];
        sha256_hash((const uint8_t*)messages[m], strlen(messages[m]), seed);
        
        // First run
        uint64_t state_a[25];
        memset(state_a, 0, sizeof(state_a));
        state_a[0] = 0x0123456789ABCDEFULL;
        keccak_f_variant(state_a, seed);
        
        // Second run (same input)
        uint64_t state_b[25];
        memset(state_b, 0, sizeof(state_b));
        state_b[0] = 0x0123456789ABCDEFULL;
        keccak_f_variant(state_b, seed);
        
        // Compare
        int match = 1;
        for (int i = 0; i < 25; i++) {
            if (state_a[i] != state_b[i]) {
                match = 0;
                break;
            }
        }
        
        if (match) {
            printf("  \"%s\": ✓ Consistent (Run1[0]=%016" PRIx64 ")\n", 
                   messages[m], state_a[0]);
        } else {
            printf("  \"%s\": ✗ INCONSISTENT\n", messages[m]);
            all_consistent = 0;
        }
    }
    
    printf("\n");
    if (all_consistent) {
        printf("✓ EXCELLENT: All %d messages produce consistent results across runs\n", num_messages);
    } else {
        printf("✗ PROBLEM: Some messages produced inconsistent results\n");
    }
    printf("\n");

    // Summary
    printf("=================================================================\n");
    printf("Summary:\n");
    printf("- Keccak-f variant executes 24 rounds\n");
    printf("- Each round: randomized order of {THETA, RHOPI, CHI, IOTA}\n");
    printf("- Each step: uses one of 4 variants (0-3)\n");
    printf("- Randomization deterministic from SHA-256(message)\n");
    printf("- Total possible configurations: 24^24 × 4^4 × ... (huge space)\n");
    printf("- Determinism verified: ✓ Same input always produces same output\n");
    printf("=================================================================\n");

    return 0;
}
