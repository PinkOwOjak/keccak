/*
 * Chi Step Implementation
 * Provides non-linear transformation
 */

#include "chi.h"
#include <stdio.h>
#include <string.h>
#include <inttypes.h>

void chi_step(keccak_state state, int show_details) {
    if (show_details) {
        printf("=== CHI STEP ===\n");
    }
    
    keccak_state temp_state;
    memcpy(temp_state, state, sizeof(keccak_state));
    
    for (int y = 0; y < 5; y++) {
        if (show_details) {
            printf("Row %d transformation:\n", y);
        }
        for (int x = 0; x < 5; x++) {
            uint64_t original = temp_state[x][y];
            uint64_t next = temp_state[(x + 1) % 5][y];
            uint64_t next_next = temp_state[(x + 2) % 5][y];
            
            state[x][y] = original ^ ((~next) & next_next);
            
            if (show_details) {
                printf("  A'[%d,%d] = 0x%016" PRIx64 " ⊕ ((~0x%016" PRIx64 ") & 0x%016" PRIx64 ") = 0x%016" PRIx64 "\n",
                       x, y, original, next, next_next, state[x][y]);
            }
        }
    }
    
    if (show_details) {
        printf("=== CHI COMPLETE ===\n\n");
    }
}

// Chi variant 1: Pre-rotate row by +1, apply χ, unrotate
// Conjugation: P^(-1) · Chi · P where P is rotate by +1
void chi1_step(keccak_state state, int show_details) {
    if (show_details) {
        printf("=== CHI1 STEP (Pre-rotate +1, Chi, Unrotate) ===\n");
    }
    
    keccak_state temp_state;
    memcpy(temp_state, state, sizeof(keccak_state));
    
    for (int y = 0; y < 5; y++) {
        if (show_details) {
            printf("Row %d: Pre-rotate by +1, apply chi, unrotate:\n", y);
        }
        
        uint64_t R[5] = {0};
        uint64_t R_prime[5] = {0};
        
        // Pre-rotate input row by +1: R[k] = A[(k+1) mod 5, y]
        for (int k = 0; k < 5; k++) {
            R[k] = temp_state[(k + 1) % 5][y];
        }
        
        // Apply standard chi on R to produce R'
        for (int k = 0; k < 5; k++) {
            R_prime[k] = R[k] ^ ((~R[(k + 1) % 5]) & R[(k + 2) % 5]);
        }
        
        // Unrotate by -1 (write back): A[x,y] = R'[(x+4) mod 5]
        for (int x = 0; x < 5; x++) {
            state[x][y] = R_prime[(x + 4) % 5];  // (x-1) mod 5 = (x+4) mod 5
            
            if (show_details) {
                printf("  A'[%d,%d] = R'[%d] = 0x%016" PRIx64 "\n",
                       x, y, (x + 4) % 5, state[x][y]);
            }
        }
    }
    
    if (show_details) {
        printf("=== CHI1 COMPLETE ===\n\n");
    }
}

// Chi variant 2: Pre-rotate row by +2, apply χ, unrotate
// Conjugation: P^(-1) · Chi · P where P is rotate by +2
void chi2_step(keccak_state state, int show_details) {
    if (show_details) {
        printf("=== CHI2 STEP (Pre-rotate +2, Chi, Unrotate) ===\n");
    }
    
    keccak_state temp_state;
    memcpy(temp_state, state, sizeof(keccak_state));
    
    for (int y = 0; y < 5; y++) {
        if (show_details) {
            printf("Row %d: Pre-rotate by +2, apply chi, unrotate:\n", y);
        }
        
        uint64_t R[5] = {0};
        uint64_t R_prime[5] = {0};
        
        // Pre-rotate input row by +2: R[k] = A[(k+2) mod 5, y]
        for (int k = 0; k < 5; k++) {
            R[k] = temp_state[(k + 2) % 5][y];
        }
        
        // Apply standard chi on R to produce R'
        for (int k = 0; k < 5; k++) {
            R_prime[k] = R[k] ^ ((~R[(k + 1) % 5]) & R[(k + 2) % 5]);
        }
        
        // Unrotate by -2 (write back): A[x,y] = R'[(x+3) mod 5]
        for (int x = 0; x < 5; x++) {
            state[x][y] = R_prime[(x + 3) % 5];  // (x-2) mod 5 = (x+3) mod 5
            
            if (show_details) {
                printf("  A'[%d,%d] = R'[%d] = 0x%016" PRIx64 "\n",
                       x, y, (x + 3) % 5, state[x][y]);
            }
        }
    }
    
    if (show_details) {
        printf("=== CHI2 COMPLETE ===\n\n");
    }
}

// Chi variant 3: Post-rotate output row by +1
// Apply standard chi, then rotate output by +1
void chi3_step(keccak_state state, int show_details) {
    if (show_details) {
        printf("=== CHI3 STEP (Chi, then Post-rotate +1) ===\n");
    }
    
    keccak_state temp_state;
    memcpy(temp_state, state, sizeof(keccak_state));
    
    for (int y = 0; y < 5; y++) {
        if (show_details) {
            printf("Row %d: Apply chi, then post-rotate output:\n", y);
        }
        
        // Apply standard chi to produce R'
        uint64_t R_prime[5] = {0};
        for (int x = 0; x < 5; x++) {
            uint64_t original = temp_state[x][y];
            uint64_t next = temp_state[(x + 1) % 5][y];
            uint64_t next_next = temp_state[(x + 2) % 5][y];
            R_prime[x] = original ^ ((~next) & next_next);
        }
        
        // Write back shifted: A[(x+1) mod 5, y] = R'[x]
        for (int x = 0; x < 5; x++) {
            int dest_x = (x + 1) % 5;
            state[dest_x][y] = R_prime[x];
            
            if (show_details) {
                printf("  A'[%d,%d] = R'[%d] = 0x%016" PRIx64 "\n",
                       dest_x, y, x, state[dest_x][y]);
            }
        }
    }
    
    if (show_details) {
        printf("=== CHI3 COMPLETE ===\n\n");
    }
}
