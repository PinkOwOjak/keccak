/*
 * Debug test for sequential execution issue
 */

#include <stdio.h>
#include <stdint.h>
#include <string.h>
#include <inttypes.h>
#include "keccak_f_variant.h"
#include "seed_generator.h"

int main(void) {
    const char* msg = "Test message";
    uint8_t seed[32];
    sha256_hash((const uint8_t*)msg, strlen(msg), seed);
    
    printf("Testing same input 3 times...\n");
    printf("Seed (first 16 bytes): ");
    for (int i = 0; i < 16; i++) printf("%02x", seed[i]);
    printf("\n\n");
    
    for (int run = 1; run <= 3; run++) {
        uint64_t state[25];
        memset(state, 0, sizeof(state));
        state[0] = 0xAAAAAAAAAAAAAAAAULL;
        
        printf("Run %d - Before keccak_f_variant: state[0] = 0x%016" PRIx64 "\n", 
               run, state[0]);
        
        keccak_f_variant(state, seed);
        
        printf("Run %d - After keccak_f_variant:  state[0] = 0x%016" PRIx64 "\n", 
               run, state[0]);
        printf("Run %d - state[1] = 0x%016" PRIx64 "\n", 
               run, state[1]);
        printf("Run %d - state[2] = 0x%016" PRIx64 "\n\n", 
               run, state[2]);
    }
    
    return 0;
}
