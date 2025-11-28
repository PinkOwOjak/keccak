/*
 * Test specifically for "Seed 1" determinism issue
 */

#include <stdio.h>
#include <stdint.h>
#include <string.h>
#include <inttypes.h>
#include "keccak_f_variant.h"
#include "seed_generator.h"

int main(void) {
    printf("=== SEED 1 DETERMINISM TEST ===\n\n");
    
    // Generate seed for "Seed 1"
    const char* msg = "Seed 1";
    uint8_t seed[32];
    sha256_hash((const uint8_t*)msg, strlen(msg), seed);
    
    printf("Message: \"%s\"\n", msg);
    printf("SHA-256 Seed: ");
    for (int i = 0; i < 32; i++) printf("%02x", seed[i]);
    printf("\n\n");
    
    // Initial state
    uint64_t state1[25], state2[25];
    memset(state1, 0, sizeof(state1));
    memset(state2, 0, sizeof(state2));
    state1[0] = 0x9999999999999999ULL;
    state2[0] = 0x9999999999999999ULL;
    
    // First call
    printf("=== FIRST CALL ===\n");
    keccak_f_variant(state1, seed);
    printf("state1[0] = 0x%016" PRIx64 "\n", state1[0]);
    printf("state1[1] = 0x%016" PRIx64 "\n", state1[1]);
    printf("state1[24] = 0x%016" PRIx64 "\n\n", state1[24]);
    
    // Second call
    printf("=== SECOND CALL ===\n");
    keccak_f_variant(state2, seed);
    printf("state2[0] = 0x%016" PRIx64 "\n", state2[0]);
    printf("state2[1] = 0x%016" PRIx64 "\n", state2[1]);
    printf("state2[24] = 0x%016" PRIx64 "\n\n", state2[24]);
    
    // Compare all 25 words
    int match = 1;
    for (int i = 0; i < 25; i++) {
        if (state1[i] != state2[i]) {
            printf("MISMATCH at state[%d]: 0x%016" PRIx64 " != 0x%016" PRIx64 "\n", 
                   i, state1[i], state2[i]);
            match = 0;
        }
    }
    
    if (match) {
        printf("✓ PASS: Both calls match perfectly!\n");
        return 0;
    } else {
        printf("\n✗ FAIL: Determinism broken for \"Seed 1\"!\n");
        return 1;
    }
}
