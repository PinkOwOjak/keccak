/*
 * Minimal test: Just 1 round with Seed 1
 */

#include <stdio.h>
#include <stdint.h>
#include <string.h>
#include <inttypes.h>
#include "keccak_types.h"
#include "theta.h"
#include "rho_pi.h"
#include "chi.h"
#include "iota.h"

int main(void) {
    printf("=== MINIMAL 1-ROUND TEST ===\n\n");
    
    // Initial state
    keccak_state state1, state2;
    memset(state1, 0, sizeof(state1));
    memset(state2, 0, sizeof(state2));
    state1[0][0] = 0x9999999999999999ULL;
    state2[0][0] = 0x9999999999999999ULL;
    
    printf("Initial: state[0][0] = 0x%016" PRIx64 "\n\n", state1[0][0]);
    
    // Apply Round 0 manually for "Seed 1": order=8, variants=[θ1, ρπ2, χ2, ι0]
    // Order 8 = [ι, ρπ, θ, χ]
    
    printf("=== FIRST RUN ===\n");
    printf("Applying: ι0 → ρπ2 → θ1 → χ2\n\n");
    
    iota_step(state1, 0, 0);         // ι0, round 0
    printf("After ι0:  state1[0][0] = 0x%016" PRIx64 "\n", state1[0][0]);
    
    rho_pi2_step(state1, 0);         // ρπ2
    printf("After ρπ2: state1[0][0] = 0x%016" PRIx64 "\n", state1[0][0]);
    
    theta1_step(state1, 0);          // θ1
    printf("After θ1:  state1[0][0] = 0x%016" PRIx64 "\n", state1[0][0]);
    
    chi2_step(state1, 0);            // χ2
    printf("After χ2:  state1[0][0] = 0x%016" PRIx64 "\n\n", state1[0][0]);
    
    printf("=== SECOND RUN ===\n");
    printf("Applying: ι0 → ρπ2 → θ1 → χ2\n\n");
    
    iota_step(state2, 0, 0);         // ι0, round 0
    printf("After ι0:  state2[0][0] = 0x%016" PRIx64 "\n", state2[0][0]);
    
    rho_pi2_step(state2, 0);         // ρπ2
    printf("After ρπ2: state2[0][0] = 0x%016" PRIx64 "\n", state2[0][0]);
    
    theta1_step(state2, 0);          // θ1
    printf("After θ1:  state2[0][0] = 0x%016" PRIx64 "\n", state2[0][0]);
    
    chi2_step(state2, 0);            // χ2
    printf("After χ2:  state2[0][0] = 0x%016" PRIx64 "\n\n", state2[0][0]);
    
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
