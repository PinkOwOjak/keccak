/*
 * Keccak Types and Constants Implementation
 */

#include "keccak_types.h"
#include <stdio.h>
#include <string.h>

// Keccak round constants
const uint64_t keccakf_rndc[24] = {
    0x0000000000000001ULL, 0x0000000000008082ULL, 0x800000000000808aULL,
    0x8000000080008000ULL, 0x000000000000808bULL, 0x0000000080000001ULL,
    0x8000000080008081ULL, 0x8000000000008009ULL, 0x000000000000008aULL,
    0x0000000000000088ULL, 0x0000000080008009ULL, 0x000000008000000aULL,
    0x000000008000808bULL, 0x800000000000008bULL, 0x8000000000008089ULL,
    0x8000000000008003ULL, 0x8000000000008002ULL, 0x8000000000000080ULL,
    0x000000000000800aULL, 0x800000008000000aULL, 0x8000000080008081ULL,
    0x8000000000008080ULL, 0x0000000080000001ULL, 0x8000000080008008ULL
};

// Rotation offsets for rho-pi step
const int keccakf_rotc[24] = {
    1, 3, 6, 10, 15, 21, 28, 36, 45, 55, 2, 14, 27, 41, 56, 8, 25, 43, 62, 18, 39, 61, 20, 44
};

// Pi lane mappings
const int keccakf_piln[24] = {
    10, 7, 11, 17, 18, 3, 5, 16, 8, 21, 24, 4, 15, 23, 19, 13, 12, 2, 20, 14, 22, 9, 6, 1
};

// Convert 2D state to 1D for easier processing
void state_2d_to_1d(keccak_state state_2d, uint64_t state_1d[25]) {
    for (int x = 0; x < 5; x++) {
        for (int y = 0; y < 5; y++) {
            state_1d[y * 5 + x] = state_2d[x][y];
        }
    }
}

// Convert 1D state to 2D
void state_1d_to_2d(uint64_t state_1d[25], keccak_state state_2d) {
    for (int x = 0; x < 5; x++) {
        for (int y = 0; y < 5; y++) {
            state_2d[x][y] = state_1d[y * 5 + x];
        }
    }
}

// Print state in hexadecimal format
void print_state_hex(keccak_state state) {
    printf("State (hex):\n");
    for (int y = 0; y < 5; y++) {
        for (int x = 0; x < 5; x++) {
            printf("%016llx ", (unsigned long long)state[x][y]);
        }
        printf("\n");
    }
}
