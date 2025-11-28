/*
 * Theta Step Implementation
 * Provides column-w            uint64_t before = state[x][y];
            state[x][y] ^= D[x];
            if (show_details) {
                printf("A'[%d,%d] = 0x%016" PRIx64 " ⊕ 0x%016" PRIx64 " = 0x%016" PRIx64 "\n",
                       x, y, before, D[x], 
                       state[x][y]);
            }fusion
 */

#include "theta.h"
#include <stdio.h>
#include <inttypes.h>

void theta_step(keccak_state state, int show_details) {
    uint64_t C[5] = {0};
    uint64_t D[5] = {0};
    
    if (show_details) {
        printf("=== THETA STEP ===\n");
        printf("Phase 1: Calculate column parities C[x]\n");
    }
    
    // Calculate column parities
    for (int x = 0; x < 5; x++) {
        C[x] = state[x][0] ^ state[x][1] ^ state[x][2] ^ state[x][3] ^ state[x][4];
        if (show_details) {
            printf("C[%d] = 0x%016" PRIx64 " ⊕ 0x%016" PRIx64 " ⊕ 0x%016" PRIx64 " ⊕ 0x%016" PRIx64 " ⊕ 0x%016" PRIx64 " = 0x%016" PRIx64 "\n",
                   x, state[x][0], state[x][1], 
                   state[x][2], state[x][3], 
                   state[x][4], C[x]);
        }
    }
    
    if (show_details) {
        printf("\nPhase 2: Calculate D[x] = C[(x-1) mod 5] ⊕ ROL(C[(x+1) mod 5], 1)\n");
    }
    
    // Calculate D values
    for (int x = 0; x < 5; x++) {
        uint64_t left_col = C[(x + 4) % 5];
        uint64_t right_col = C[(x + 1) % 5];
        uint64_t rotated_right = ROTLEFT(right_col, 1);
        D[x] = left_col ^ rotated_right;
        
        if (show_details) {
            printf("D[%d] = C[%d] ⊕ ROL(C[%d], 1) = 0x%016" PRIx64 " ⊕ 0x%016" PRIx64 " = 0x%016" PRIx64 "\n",
                   x, (x + 4) % 5, (x + 1) % 5, 
                   left_col, rotated_right, 
                   D[x]);
        }
    }
    
    if (show_details) {
        printf("\nPhase 3: Update each lane A'[x,y] = A[x,y] ⊕ D[x]\n");
    }
    
    // Apply theta transformation
    for (int x = 0; x < 5; x++) {
        for (int y = 0; y < 5; y++) {
            uint64_t original = state[x][y];
            state[x][y] ^= D[x];
            if (show_details) {
                printf("A'[%d,%d] = 0x%016llx ⊕ 0x%016llx = 0x%016llx\n",
                       x, y, (unsigned long long)original, (unsigned long long)D[x], 
                       (unsigned long long)state[x][y]);
            }
        }
    }
    
    if (show_details) {
        printf("=== THETA COMPLETE ===\n\n");
    }
}

// Theta variant 1: Swap parity neighbors (conjugate θ)
// D[x] = ROTLEFT(C[x-1], 1) ^ C[x+1]
void theta1_step(keccak_state state, int show_details) {
    uint64_t C[5] = {0};  // Initialize to zero!
    uint64_t D[5] = {0};  // Initialize to zero!
    
    if (show_details) {
        printf("=== THETA1 STEP (Swapped Neighbors) ===\n");
        printf("Phase 1: Calculate column parities C[x]\n");
    }
    
    // Calculate column parities
    for (int x = 0; x < 5; x++) {
        C[x] = state[x][0] ^ state[x][1] ^ state[x][2] ^ state[x][3] ^ state[x][4];
        if (show_details) {
            printf("C[%d] = 0x%016" PRIx64 "\n", x, C[x]);
        }
    }
    
    if (show_details) {
        printf("\nPhase 2: Calculate D[x] = ROL(C[(x-1) mod 5], 1) ⊕ C[(x+1) mod 5] (SWAPPED)\n");
    }
    
    // Calculate D values with swapped rotation
    for (int x = 0; x < 5; x++) {
        uint64_t left_col = C[(x + 4) % 5];
        uint64_t right_col = C[(x + 1) % 5];
        uint64_t rotated_left = ROTLEFT(left_col, 1);  // Rotate the left side now
        D[x] = rotated_left ^ right_col;  // Right side unrotated
        
        if (show_details) {
            printf("D[%d] = ROL(C[%d], 1) ⊕ C[%d] = 0x%016" PRIx64 " ⊕ 0x%016" PRIx64 " = 0x%016" PRIx64 "\n",
                   x, (x + 4) % 5, (x + 1) % 5, 
                   rotated_left, right_col, 
                   D[x]);
        }
    }
    
    if (show_details) {
        printf("\nPhase 3: Update each lane A'[x,y] = A[x,y] ⊕ D[x]\n");
    }
    
    // Apply theta transformation
    for (int x = 0; x < 5; x++) {
        for (int y = 0; y < 5; y++) {
            state[x][y] ^= D[x];
        }
    }
    
    if (show_details) {
        printf("=== THETA1 COMPLETE ===\n\n");
    }
}

// Theta variant 2: Change rotation distances
// D[x] = ROTLEFT(C[x-1], 3) ^ ROTLEFT(C[x+1], 2)
void theta2_step(keccak_state state, int show_details) {
    uint64_t C[5] = {0};  // Initialize to zero!
    uint64_t D[5] = {0};  // Initialize to zero!
    
    if (show_details) {
        printf("=== THETA2 STEP (Different Rotations) ===\n");
        printf("Phase 1: Calculate column parities C[x]\n");
    }
    
    // Calculate column parities
    for (int x = 0; x < 5; x++) {
        C[x] = state[x][0] ^ state[x][1] ^ state[x][2] ^ state[x][3] ^ state[x][4];
        if (show_details) {
            printf("C[%d] = 0x%016" PRIx64 "\n", x, C[x]);
        }
    }
    
    if (show_details) {
        printf("\nPhase 2: Calculate D[x] = ROL(C[(x-1) mod 5], 3) ⊕ ROL(C[(x+1) mod 5], 2)\n");
    }
    
    // Calculate D values with different rotation amounts
    for (int x = 0; x < 5; x++) {
        uint64_t left_col = C[(x + 4) % 5];
        uint64_t right_col = C[(x + 1) % 5];
        uint64_t rotated_left = ROTLEFT(left_col, 3);   // Rotate by 3
        uint64_t rotated_right = ROTLEFT(right_col, 2);  // Rotate by 2
        D[x] = rotated_left ^ rotated_right;
        
        if (show_details) {
            printf("D[%d] = ROL(C[%d], 3) ⊕ ROL(C[%d], 2) = 0x%016" PRIx64 " ⊕ 0x%016" PRIx64 " = 0x%016" PRIx64 "\n",
                   x, (x + 4) % 5, (x + 1) % 5, 
                   rotated_left, rotated_right, 
                   D[x]);
        }
    }
    
    if (show_details) {
        printf("\nPhase 3: Update each lane A'[x,y] = A[x,y] ⊕ D[x]\n");
    }
    
    // Apply theta transformation
    for (int x = 0; x < 5; x++) {
        for (int y = 0; y < 5; y++) {
            state[x][y] ^= D[x];
        }
    }
    
    if (show_details) {
        printf("=== THETA2 COMPLETE ===\n\n");
    }
}

// Theta variant 3: Column reindex conjugation
// Work in relabeled space: x' = (x + 2) mod 5
void theta3_step(keccak_state state, int show_details) {
    uint64_t C_prime[5] = {0};
    uint64_t D_prime[5] = {0};
    
    if (show_details) {
        printf("=== THETA3 STEP (Column Reindex x'=(x+2) mod 5) ===\n");
        printf("Phase 1: Calculate column parities in relabeled space\n");
    }
    
    // Calculate column parities in relabeled space
    // C'[x] corresponds to column x' = (x + 2) mod 5 in original space
    for (int x = 0; x < 5; x++) {
        int x_prime = (x + 2) % 5;  // Relabeled column index
        C_prime[x] = state[x_prime][0] ^ state[x_prime][1] ^ state[x_prime][2] ^ 
                     state[x_prime][3] ^ state[x_prime][4];
        if (show_details) {
            printf("C'[%d] (column x'=%d in original) = 0x%016" PRIx64 "\n", 
                   x, x_prime, C_prime[x]);
        }
    }
    
    if (show_details) {
        printf("\nPhase 2: Calculate D'[x] in relabeled space\n");
    }
    
    // Calculate D values in relabeled space
    for (int x = 0; x < 5; x++) {
        uint64_t left_col = C_prime[(x + 4) % 5];
        uint64_t right_col = C_prime[(x + 1) % 5];
        uint64_t rotated_right = ROTLEFT(right_col, 1);
        D_prime[x] = left_col ^ rotated_right;
        
        if (show_details) {
            printf("D'[%d] = C'[%d] ⊕ ROL(C'[%d], 1) = 0x%016" PRIx64 "\n",
                   x, (x + 4) % 5, (x + 1) % 5, D_prime[x]);
        }
    }
    
    if (show_details) {
        printf("\nPhase 3: Apply in relabeled space (automatically maps back)\n");
    }
    
    // Apply theta transformation in relabeled space
    // D_prime[x] applies to column x' = (x + 2) mod 5
    for (int x = 0; x < 5; x++) {
        int x_prime = (x + 2) % 5;  // Relabeled column index
        for (int y = 0; y < 5; y++) {
            state[x_prime][y] ^= D_prime[x];
        }
    }
    
    if (show_details) {
        printf("=== THETA3 COMPLETE ===\n\n");
    }
}
