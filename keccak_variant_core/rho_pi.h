/*
 * Rho-Pi Step Implementation
 * Combined rotation and permutation step
 */

#ifndef RHO_PI_H
#define RHO_PI_H

#include "keccak_types.h"

// Rho-Pi transformation step (combined)
void rho_pi_step(keccak_state state, int show_details);

// Rho-Pi variant 1: Offset delta + standard π
// Adds small per-lane delta to rotation offsets
void rho_pi1_step(keccak_state state, int show_details);

// Rho-Pi variant 2: Alternative π (affine on (x,y)) + standard offsets
// Uses affine map: (x', y') = ((x + 2y) mod 5, (3x + y) mod 5)
void rho_pi2_step(keccak_state state, int show_details);

// Rho-Pi variant 3: Compose two simple permutations ("snake") + tiny offset tweak
// Uses linearized snake mapping with i' = (11*i) mod 25
void rho_pi3_step(keccak_state state, int show_details);

#endif // RHO_PI_H
