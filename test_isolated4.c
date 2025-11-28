/*
 * Isolated Test Set 4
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
    printf("Isolated Test Set 4: Sequential Runs Don't Interfere\n");
    printf("----------------------------------------------------------------\n");
    
    const char* seq_msg = "Sequential test";
    uint8_t seq_seed[32];
    sha256_hash((const uint8_t*)seq_msg, strlen(seq_msg), seq_seed);
    
    printf("Seed: ");
    for (int i = 0; i < 32; i++) printf("%02x", seq_seed[i]);
    printf("\n\n");
    
    // Run once
    printf("RUN 1:\n");
    uint64_t state_a[25];
    memset(state_a, 0, sizeof(state_a));
    state_a[0] = 0xAAAAAAAAAAAAAAAAULL;
    printf("  Before: state[0] = 0x%016" PRIx64 "\n", state_a[0]);
    keccak_f_variant(state_a, seq_seed);
    printf("  After:  state[0] = 0x%016" PRIx64 "\n", state_a[0]);
    print_hash(state_a, "  Hash");
    
    // Run with different input
    printf("\nRUN 2 (different seed and initial state):\n");
    uint64_t state_b[25];
    memset(state_b, 0, sizeof(state_b));
    state_b[0] = 0xBBBBBBBBBBBBBBBBULL;
    uint8_t other_seed[32];
    sha256_hash((const uint8_t*)"Other message", 13, other_seed);
    printf("  Before: state[0] = 0x%016" PRIx64 "\n", state_b[0]);
    keccak_f_variant(state_b, other_seed);
    printf("  After:  state[0] = 0x%016" PRIx64 "\n", state_b[0]);
    print_hash(state_b, "  Hash");
    
    // Run first input again
    printf("\nRUN 3 (same as Run 1):\n");
    uint64_t state_c[25];
    memset(state_c, 0, sizeof(state_c));
    state_c[0] = 0xAAAAAAAAAAAAAAAAULL;
    printf("  Before: state[0] = 0x%016" PRIx64 "\n", state_c[0]);
    keccak_f_variant(state_c, seq_seed);
    printf("  After:  state[0] = 0x%016" PRIx64 "\n", state_c[0]);
    print_hash(state_c, "  Hash");
    
    printf("\n----------------------------------------------------------------\n");
    if (compare_states(state_a, state_c)) {
        printf("✓ PASS: Run 1 matches Run 3 (no interference)\n");
    } else {
        printf("✗ FAIL: Run 1 and Run 3 differ!\n");
        printf("\nDetailed comparison:\n");
        for (int i = 0; i < 25; i++) {
            if (state_a[i] != state_c[i]) {
                printf("  state[%d]: Run1=0x%016" PRIx64 ", Run3=0x%016" PRIx64 "\n",
                       i, state_a[i], state_c[i]);
            }
        }
    }
    printf("================================================================\n");

    return compare_states(state_a, state_c) ? 0 : 1;
}
