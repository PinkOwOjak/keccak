/*
 * Debug: Test iota wrapper with fixed round parameter
 */

#include <stdio.h>
#include <stdint.h>
#include <string.h>
#include <inttypes.h>
#include "keccak_f_variant.h"
#include "seed_generator.h"

int main(void) {
    printf("=== IOTA WRAPPER DEBUG TEST ===\n\n");
    
    // Simple test state
    uint64_t state[25];
    memset(state, 0, sizeof(state));
    state[0] = 0x0123456789ABCDEFULL;
    state[1] = 0xFEDCBA9876543210ULL;
    
    // Test seed
    uint8_t seed[32];
    sha256_hash((const uint8_t*)"Test", 4, seed);
    
    printf("Initial state[0] = 0x%016" PRIx64 "\n", state[0]);
    printf("Initial state[1] = 0x%016" PRIx64 "\n\n", state[1]);
    
    // First call
    printf("=== FIRST CALL ===\n");
    uint64_t state1[25];
    memcpy(state1, state, sizeof(state));
    keccak_f_variant(state1, seed);
    printf("After keccak_f: state1[0] = 0x%016" PRIx64 "\n", state1[0]);
    printf("After keccak_f: state1[1] = 0x%016" PRIx64 "\n\n", state1[1]);
    
    // Second call
    printf("=== SECOND CALL (should match first) ===\n");
    uint64_t state2[25];
    memcpy(state2, state, sizeof(state));
    keccak_f_variant(state2, seed);
    printf("After keccak_f: state2[0] = 0x%016" PRIx64 "\n", state2[0]);
    printf("After keccak_f: state2[1] = 0x%016" PRIx64 "\n\n", state2[1]);
    
    // Compare
    if (state1[0] == state2[0] && state1[1] == state2[1]) {
        printf("✓ PASS: Both calls match!\n");
        return 0;
    } else {
        printf("✗ FAIL: Calls differ!\n");
        printf("Difference in state[0]: 0x%016" PRIx64 " vs 0x%016" PRIx64 "\n", 
               state1[0], state2[0]);
        printf("Difference in state[1]: 0x%016" PRIx64 " vs 0x%016" PRIx64 "\n", 
               state1[1], state2[1]);
        return 1;
    }
}
