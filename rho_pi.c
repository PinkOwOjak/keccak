/*
 * Rho-Pi Step Implementation
 * Provides rotation and permutation of lanes
 */

#include "rho_pi.h"
#include <stdio.h>
#include <string.h>
#include <inttypes.h>

// Canonical rho (ρ) offsets per lane [x][y]
static const int rho[5][5] = {
    {  0, 36,  3, 41, 18},
    {  1, 44, 10, 45,  2},
    { 62,  6, 43, 15, 61},
    { 28, 55, 25, 21, 56},
    { 27, 20, 39,  8, 14}
};

void rho_pi_step(keccak_state state, int show_details) {
    if (show_details) {
        printf("=== RHO-PI STEP (Combined) ===\n");
    }
    
    uint64_t state_1d[25] = {0};
    state_2d_to_1d(state, state_1d);
    
    uint64_t t = state_1d[1];
    if (show_details) {
        printf("Initial: t = state[1] = 0x%016" PRIx64 "\n", t);
    }
    
    for (int i = 0; i < 24; i++) {
        int j = keccakf_piln[i];
        uint64_t temp = state_1d[j];
        state_1d[j] = ROTLEFT(t, keccakf_rotc[i]);
        if (show_details) {
            printf("Step %d: state[%d] = ROL(0x%016" PRIx64 ", %d) = 0x%016" PRIx64 "\n", 
                   i, j, t, keccakf_rotc[i], state_1d[j]);
        }
        t = temp;
    }
    
    state_1d_to_2d(state_1d, state);
    
    if (show_details) {
        printf("=== RHO-PI COMPLETE ===\n\n");
    }
}

// Rho-Pi variant 1: Offset delta + standard π
// Adds small per-lane delta to rotation offsets
void rho_pi1_step(keccak_state state, int show_details) {
    // Define small delta table (fixed constants per lane)
    static const int delta[5][5] = {
        {0, 1, 2, 3, 0},
        {1, 2, 3, 0, 1},
        {2, 3, 0, 1, 2},
        {3, 0, 1, 2, 3},
        {0, 1, 2, 3, 0}
    };
    
    if (show_details) {
        printf("=== RHO-PI1 STEP (Offset Delta) ===\n");
        printf("Using delta offsets [0-3] added to standard rotation constants\n");
    }
    
    uint64_t state_1d[25] = {0};
    state_2d_to_1d(state, state_1d);
    
    uint64_t t = state_1d[1];
    if (show_details) {
        printf("Initial: t = state[1] = 0x%016" PRIx64 "\n", t);
    }
    
    for (int i = 0; i < 24; i++) {
        int j = keccakf_piln[i];
        int x = j % 5;
        int y = j / 5;
        int modified_rotc = (keccakf_rotc[i] + delta[x][y]) & 63;  // Add delta and mask to [0,63]
        
        uint64_t temp = state_1d[j];
        state_1d[j] = ROTLEFT(t, modified_rotc);
        
        if (show_details) {
            printf("Step %d: state[%d] (x=%d,y=%d) = ROL(0x%016" PRIx64 ", %d+%d=%d) = 0x%016" PRIx64 "\n", 
                   i, j, x, y, t, keccakf_rotc[i], delta[x][y], 
                   modified_rotc, state_1d[j]);
        }
        t = temp;
    }
    
    state_1d_to_2d(state_1d, state);
    
    if (show_details) {
        printf("=== RHO-PI1 COMPLETE ===\n\n");
    }
}

// Rho-Pi variant 2: Alternative π (affine on (x,y)) + standard offsets
// Uses affine map: (x', y') = ((x + 2y) mod 5, (3x + y) mod 5)
void rho_pi2_step(keccak_state state, int show_details) {
    if (show_details) {
        printf("=== RHO-PI2 STEP (Alternative Affine π) ===\n");
        printf("Using permutation: (x', y') = ((x + 2y) mod 5, (3x + y) mod 5)\n");
    }
    
    uint64_t B[5][5] = {{0}};
    
    // Apply combined rotation and alternative permutation
    for (int x = 0; x < 5; x++) {
        for (int y = 0; y < 5; y++) {
            // Compute alternative π permutation (affine map)
            int x_prime = (x + 2 * y) % 5;
            int y_prime = (3 * x + y) % 5;
            
            // Use canonical rho offset for this lane
            int rot_amount = rho[x][y];
            
            // Rotate and place in permuted position
            B[x_prime][y_prime] = ROTLEFT(state[x][y], rot_amount);
            
            if (show_details) {
                printf("A[%d,%d] -> B[%d,%d]: ROL(0x%016" PRIx64 ", %d) = 0x%016" PRIx64 "\n",
                       x, y, x_prime, y_prime, state[x][y], 
                       rot_amount, B[x_prime][y_prime]);
            }
        }
    }
    
    // Copy result back to state
    memcpy(state, B, sizeof(B));
    
    if (show_details) {
        printf("=== RHO-PI2 COMPLETE ===\n\n");
    }
}

// Rho-Pi variant 3: Compose two simple permutations ("snake") + tiny offset tweak
// Uses linearized snake mapping with i' = (11*i) mod 25
void rho_pi3_step(keccak_state state, int show_details) {
    if (show_details) {
        printf("=== RHO-PI3 STEP (Snake Permutation) ===\n");
        printf("Using snake mapping: i' = (11*i) mod 25, with rotation offset XOR 1\n");
    }
    
    uint64_t state_1d[25] = {0};
    uint64_t B_1d[25] = {0};
    state_2d_to_1d(state, state_1d);
    
    // Apply snake permutation with tweaked rotation offsets
    for (int x = 0; x < 5; x++) {
        for (int y = 0; y < 5; y++) {
            // Linear index
            int i = y * 5 + x;
            
            // Snake permutation: i' = (11 * i) mod 25 (11 is coprime with 25)
            int i_prime = (11 * i) % 25;
            
            // Extract destination coordinates
            int x_prime = i_prime % 5;
            int y_prime = i_prime / 5;
            int dest_1d = y_prime * 5 + x_prime;
            
            // Use canonical rho offset for this lane and toggle lowest bit
            int rot_amount = rho[x][y];
            int tweaked_rot = rot_amount ^ 1;  // XOR with 1 to toggle lowest bit
            
            // Rotate and place in permuted position
            B_1d[dest_1d] = ROTLEFT(state_1d[i], tweaked_rot);
            
            if (show_details) {
                printf("i=%d (x=%d,y=%d) -> i'=%d (x'=%d,y'=%d): ROL(0x%016" PRIx64 ", %d^1=%d) = 0x%016" PRIx64 "\n",
                       i, x, y, i_prime, x_prime, y_prime, state_1d[i], 
                       rot_amount, tweaked_rot, B_1d[dest_1d]);
            }
        }
    }
    
    // Copy result back
    memcpy(state_1d, B_1d, sizeof(B_1d));
    state_1d_to_2d(state_1d, state);
    
    if (show_details) {
        printf("=== RHO-PI3 COMPLETE ===\n\n");
    }
}
