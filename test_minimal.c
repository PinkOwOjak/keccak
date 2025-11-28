/*
 * Minimal bug reproducer with detailed logging
 */

#include <stdio.h>
#include <stdint.h>
#include <string.h>
#include <inttypes.h>
#include "keccak_f_variant.h"
#include "seed_generator.h"

void hexdump(const char* label, const uint64_t A[25], int n) {
    printf("%s: ", label);
    for (int i = 0; i < n && i < 25; i++) {
        printf("%016" PRIx64 " ", A[i]);
    }
    printf("\n");
}

int main(void) {
    const char* msg = "Test";
    uint8_t seed[32];
    sha256_hash((const uint8_t*)msg, strlen(msg), seed);
    
    printf("Seed: ");
    for (int i = 0; i < 8; i++) printf("%02x", seed[i]);
    printf("...\n\n");
    
    // Call 1
    printf("====== CALL 1 ======\n");
    uint64_t state1[25];
    memset(state1, 0, sizeof(state1));
    state1[0] = 0xAAAAAAAAAAAAAAAAULL;
    hexdump("Before", state1, 3);
    keccak_f_variant(state1, seed);
    hexdump("After ", state1, 3);
    
    // Call 2 (different)
    printf("\n====== CALL 2 (different input) ======\n");
    uint64_t state2[25];
    memset(state2, 0, sizeof(state2));
    state2[0] = 0xBBBBBBBBBBBBBBBBULL;
    uint8_t seed2[32];
    sha256_hash((const uint8_t*)"Other", 5, seed2);
    hexdump("Before", state2, 3);
    keccak_f_variant(state2, seed2);
    hexdump("After ", state2, 3);
    
    // Call 3 (same as Call 1)
    printf("\n====== CALL 3 (same as Call 1) ======\n");
    uint64_t state3[25];
    memset(state3, 0, sizeof(state3));
    state3[0] = 0xAAAAAAAAAAAAAAAAULL;
    hexdump("Before", state3, 3);
    keccak_f_variant(state3, seed);
    hexdump("After ", state3, 3);
    
    // Compare
    printf("\n====== COMPARISON ======\n");
    int match = 1;
    for (int i = 0; i < 25; i++) {
        if (state1[i] != state3[i]) {
            match = 0;
            printf("Diff at [%d]: %016" PRIx64 " vs %016" PRIx64 "\n",
                   i, state1[i], state3[i]);
        }
    }
    
    if (match) {
        printf("✓ MATCH: Deterministic\n");
    } else {
        printf("✗ MISMATCH: Non-deterministic!\n");
    }
    
    return match ? 0 : 1;
}
