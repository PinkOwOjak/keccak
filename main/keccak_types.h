/*
 * Keccak Types and Constants
 * Common type definitions and constants used across all modules
 */

#ifndef KECCAK_TYPES_H
#define KECCAK_TYPES_H

#include <stdint.h>
#include <stddef.h>

// Type definition for Keccak state (5x5 array of 64-bit lanes)
typedef uint64_t keccak_state[5][5];

// Step type enumeration for randomization
typedef enum {
    STEP_THETA = 0,
    STEP_RHO_PI = 1,
    STEP_CHI = 2,
    STEP_IOTA = 3
} StepType;

// Constants
#define RATE_BYTES 136  // 1088 bits / 8 = 136 bytes for SHA3-256
#define NUM_ROUNDS 24   // Keccak-f[1600] has 24 rounds
#define STEPS_PER_ROUND 4  // Each round has 4 step types
#define TOTAL_STEPS (NUM_ROUNDS * STEPS_PER_ROUND)  // 96 total steps

// Keccak round constants
extern const uint64_t keccakf_rndc[24];

// Rotation offsets for rho-pi step
extern const int keccakf_rotc[24];

// Pi lane mappings
extern const int keccakf_piln[24];

// 64-bit left rotation macro
#define ROTLEFT(a,b) (((a) << (b)) | ((a) >> (64-(b))))

// Utility functions for state conversion
void state_2d_to_1d(keccak_state state_2d, uint64_t state_1d[25]);
void state_1d_to_2d(uint64_t state_1d[25], keccak_state state_2d);
void print_state_hex(keccak_state state);

#endif // KECCAK_TYPES_H
