/*
 * Debug theta1 with detailed output
 */

#include <stdio.h>
#include <stdint.h>
#include <string.h>
#include <inttypes.h>
#include "keccak_types.h"
#include "theta.h"

int main(void) {
    printf("=== THETA1 DEBUG TEST ===\n\n");
    
    // Initial state
    keccak_state state1, state2;
    memset(state1, 0, sizeof(state1));
    memset(state2, 0, sizeof(state2));
    state1[0][0] = 0x9999999999999999ULL;
    state2[0][0] = 0x9999999999999999ULL;
    
    printf("Initial: state[0][0] = 0x%016" PRIx64 "\n\n", state1[0][0]);
    
    printf("=== FIRST RUN ===\n");
    theta1_step(state1, 1);  // show_details=1
    printf("After θ1:  state1[0][0] = 0x%016" PRIx64 "\n\n", state1[0][0]);
    
    printf("=== SECOND RUN ===\n");
    theta1_step(state2, 1);  // show_details=1
    printf("After θ1:  state2[0][0] = 0x%016" PRIx64 "\n\n", state2[0][0]);
    
    // Compare
    if (state1[0][0] == state2[0][0]) {
        printf("✓ PASS: Both runs match!\n");
        return 0;
    } else {
        printf("✗ FAIL: state1[0][0] != state2[0][0]\n");
        printf("  0x%016" PRIx64 " != 0x%016" PRIx64 "\n", 
               state1[0][0], state2[0][0]);
        return 1;
    }
}
