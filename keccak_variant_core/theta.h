/*
 * Theta Step Implementation
 * The theta step provides diffusion across columns
 * Includes 4 variants for randomization
 */

#ifndef THETA_H
#define THETA_H

#include "keccak_types.h"

// Theta transformation step (original)
void theta_step(keccak_state state, int show_details);

// Theta variant 1: Swap parity neighbors (conjugate θ)
void theta1_step(keccak_state state, int show_details);

// Theta variant 2: Change rotation distances
void theta2_step(keccak_state state, int show_details);

// Theta variant 3: Column reindex conjugation (x' = x+2 mod 5)
void theta3_step(keccak_state state, int show_details);

#endif // THETA_H
