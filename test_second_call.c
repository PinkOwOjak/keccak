/*
 * Test: Does second call in same iteration work?
 */

#include <stdio.h>
#include <stdint.h>
#include <string.h>
#include <inttypes.h>
#include "keccak_f_variant.h"
#include "seed_generator.h"

int main(void) {
    printf("Testing: First call vs second call in same scope\n\n");
    
    const char* msg = "Seed 1";
    uint8_t seed[32];
    sha256_hash((const uint8_t*)msg, strlen(msg), seed);
    
    // First call
    uint64_t s1[25];
    memset(s1, 0, 200);
    s1[0] = 0x9999999999999999ULL;
    keccak_f_variant(s1, seed);
    printf("First call:  s1[0] = 0x%016" PRIx64 "\n", s1[0]);
    
    // Second call (immediate)
    uint64_t s2[25];
    memset(s2, 0, 200);
    s2[0] = 0x9999999999999999ULL;
    keccak_f_variant(s2, seed);
    printf("Second call: s2[0] = 0x%016" PRIx64 "\n", s2[0]);
    
    if (s1[0] == s2[0]) {
        printf("\n✓ MATCH\n");
        return 0;
    } else {
        printf("\n✗ MISMATCH\n");
        return 1;
    }
}
