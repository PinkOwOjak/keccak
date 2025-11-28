/*
 * Debug rho_pi2 -> theta1 sequence
 */

#include <stdio.h>
#include <stdint.h>
#include <string.h>
#include <inttypes.h>
#include "keccak_types.h"
#include "theta.h"
#include "rho_pi.h"
#include "iota.h"

void print_full_state(const char* label, keccak_state state) {
    printf("%s:\n", label);
    for (int y = 0; y < 5; y++) {
        printf("  y=%d: ", y);
        for (int x = 0; x < 5; x++) {
            printf("%016" PRIx64 " ", state[x][y]);
        }
        printf("\n");
    }
    printf("\n");
}

int main(void) {
    printf("=== RHO_PI2 -> THETA1 DEBUG TEST ===\n\n");
    
    // Initial state
    keccak_state state1, state2;
    memset(state1, 0, sizeof(state1));
    memset(state2, 0, sizeof(state2));
    state1[0][0] = 0x9999999999999999ULL;
    state2[0][0] = 0x9999999999999999ULL;
    
    printf("=== FIRST RUN ===\n");
    print_full_state("After init", state1);
    
    iota_step(state1, 0, 0);
    print_full_state("After ι0", state1);
    
    rho_pi2_step(state1, 0);
    print_full_state("After ρπ2", state1);
    
    theta1_step(state1, 1);
    print_full_state("After θ1", state1);
    
    printf("\n=== SECOND RUN ===\n");
    print_full_state("After init", state2);
    
    iota_step(state2, 0, 0);
    print_full_state("After ι0", state2);
    
    rho_pi2_step(state2, 0);
    print_full_state("After ρπ2", state2);
    
    theta1_step(state2, 1);
    print_full_state("After θ1", state2);
    
    // Compare full states
    int matches = 1;
    for (int x = 0; x < 5; x++) {
        for (int y = 0; y < 5; y++) {
            if (state1[x][y] != state2[x][y]) {
                printf("MISMATCH at [%d][%d]: 0x%016" PRIx64 " != 0x%016" PRIx64 "\n",
                       x, y, state1[x][y], state2[x][y]);
                matches = 0;
            }
        }
    }
    
    if (matches) {
        printf("\n✓ PASS: Both runs match!\n");
        return 0;
    } else {
        printf("\n✗ FAIL: Runs differ!\n");
        return 1;
    }
}
