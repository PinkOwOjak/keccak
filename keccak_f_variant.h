/*
 * Keccak-f[1600] Variant with Per-Round Randomization
 * Order and variant selection based on SHA-256 seed
 */

#ifndef KECCAK_F_VARIANT_H
#define KECCAK_F_VARIANT_H

#include <stdint.h>
#include "keccak_types.h"

// Use StepType from keccak_types.h
// Note: STEP_RHO_PI in keccak_types.h is equivalent to STEP_RHOPI

// Function pointer types for each step variant
typedef void (*theta_fn)(uint64_t A[25]);
typedef void (*rhopi_fn)(uint64_t A[25]);
typedef void (*chi_fn)(uint64_t A[25]);
typedef void (*iota_fn)(uint64_t A[25], int round);  // Pass round directly, not RC!

// External function tables (4 variants per step type)
extern theta_fn THETA[4];  // theta0..theta3
extern rhopi_fn RHOPI[4];  // rhopi0..rhopi3
extern chi_fn   CHI[4];    // chi0..chi3
extern iota_fn  IOTA[4];   // iota0..iota3

// Standard Keccak round constants
extern const uint64_t RC[24];

// Main entry point: execute 24 rounds with randomized order and variants
void keccak_f_variant(uint64_t A[25], const uint8_t sha256_seed[32]);

// Convenience wrapper: takes string seed instead of SHA-256 hash
void keccak_f_with_seed(uint64_t A[25], const char *seed_str);

#endif // KECCAK_F_VARIANT_H
