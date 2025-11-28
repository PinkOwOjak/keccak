/*
 * Iota Step Implementation
 * Breaks symmetry by XORing round constant
 */

#ifndef IOTA_H
#define IOTA_H

#include "keccak_types.h"

// Iota transformation step
void iota_step(keccak_state state, int round, int show_details);

// Iota variant 1: Inject into a lane that moves with the round
// Round-dependent lane: x = (2*r + 1) % 5, y = (3*r + 2) % 5
void iota1_step(keccak_state state, int round, int show_details);

// Iota variant 2: Split RC across two lanes
// High/low halves into A[0,0] and A[1,1] with rotations
void iota2_step(keccak_state state, int round, int show_details);

// Iota variant 3: RC pre-transform + lane offset
// Rotate RC by (r mod 8), byte-swap, inject into round-dependent lane
void iota3_step(keccak_state state, int round, int show_details);

#endif // IOTA_H
