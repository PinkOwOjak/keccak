/*
 * Debugging addresses test
 */

#include <stdio.h>
#include <stdint.h>
#include <string.h>
#include <inttypes.h>
#include "keccak_f_variant.h"
#include "seed_generator.h"

int main(void) {
    const char* msg = "Sequential test";
    uint8_t seed[32];
    sha256_hash((const uint8_t*)msg, strlen(msg), seed);
    
    printf("Seed (first 8 bytes): ");
    for (int i = 0; i < 8; i++) printf("%02x", seed[i]);
    printf("\n\n");
    
    // Call 1
    printf("========== CALL 1 ==========\n");
    uint64_t state1[25];
    memset(state1, 0, sizeof(state1));
    state1[0] = 0xAAAAAAAAAAAAAAAAULL;
    printf("Address of state1: %p\n", (void*)state1);
    printf("Before: state1[0] = 0x%016" PRIx64 "\n", state1[0]);
    keccak_f_variant(state1, seed);
    printf("After:  state1[0] = 0x%016" PRIx64 "\n\n", state1[0]);
    
    // Call 2 (different)
    printf("========== CALL 2 (different) ==========\n");
    uint64_t state2[25];
    memset(state2, 0, sizeof(state2));
    state2[0] = 0xBBBBBBBBBBBBBBBBULL;
    uint8_t seed2[32];
    sha256_hash((const uint8_t*)"Other message", 13, seed2);
    printf("Address of state2: %p\n", (void*)state2);
    printf("Before: state2[0] = 0x%016" PRIx64 "\n", state2[0]);
    keccak_f_variant(state2, seed2);
    printf("After:  state2[0] = 0x%016" PRIx64 "\n\n", state2[0]);
    
    // Call 3 (same as Call 1)
    printf("========== CALL 3 (same as Call 1) ==========\n");
    uint64_t state3[25];
    memset(state3, 0, sizeof(state3));
    state3[0] = 0xAAAAAAAAAAAAAAAAULL;
    printf("Address of state3: %p\n", (void*)state3);
    printf("Before: state3[0] = 0x%016" PRIx64 "\n", state3[0]);
    keccak_f_variant(state3, seed);
    printf("After:  state3[0] = 0x%016" PRIx64 "\n\n", state3[0]);
    
    // Compare
    printf("========== COMPARISON ==========\n");
    if (state1[0] == state3[0]) {
        printf("✓ state1[0] == state3[0]\n");
    } else {
        printf("✗ state1[0] != state3[0]\n");
        printf("  state1[0] = 0x%016" PRIx64 "\n", state1[0]);
        printf("  state3[0] = 0x%016" PRIx64 "\n", state3[0]);
    }
    
    int match = 1;
    for (int i = 0; i < 25; i++) {
        if (state1[i] != state3[i]) {
            match = 0;
            break;
        }
    }
    
    printf("%s\n", match ? "✓ ALL MATCH" : "✗ MISMATCH");
    
    return match ? 0 : 1;
}
