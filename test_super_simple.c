/*
 * Super simple determinism test
 */

#include <stdio.h>
#include <stdint.h>
#include <string.h>
#include <inttypes.h>
#include "keccak_f_variant.h"
#include "seed_generator.h"

int main(void) {
    printf("Super simple test\n\n");
    
    const char* msg = "Test";
    uint8_t seed[32];
    sha256_hash((const uint8_t*)msg, strlen(msg), seed);
    
    uint64_t s1[25], s2[25], s3[25];
    
    memset(s1, 0, 200);
    s1[0] = 0x9999999999999999ULL;
    keccak_f_variant(s1, seed);
    printf("s1[0] = 0x%016" PRIx64 "\n", s1[0]);
    
    memset(s2, 0, 200);
    s2[0] = 0x9999999999999999ULL;
    keccak_f_variant(s2, seed);
    printf("s2[0] = 0x%016" PRIx64 "\n", s2[0]);
    
    memset(s3, 0, 200);
    s3[0] = 0x9999999999999999ULL;
    keccak_f_variant(s3, seed);
    printf("s3[0] = 0x%016" PRIx64 "\n", s3[0]);
    
    if (s1[0] == s2[0] && s2[0] == s3[0]) {
        printf("\n✓ ALL MATCH\n");
        return 0;
    } else {
        printf("\n✗ MISMATCH\n");
        return 1;
    }
}
