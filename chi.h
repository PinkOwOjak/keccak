/*
 * Chi Step Implementation
 * The only non-linear step in Keccak
 */

#ifndef CHI_H
#define CHI_H

#include "keccak_types.h"

// Chi transformation step
void chi_step(keccak_state state, int show_details);

// Chi variant 1: Pre-rotate row by +1, apply χ, unrotate
// Conjugation: P^(-1) · Chi · P where P is rotate by +1
void chi1_step(keccak_state state, int show_details);

// Chi variant 2: Pre-rotate row by +2, apply χ, unrotate
// Conjugation: P^(-1) · Chi · P where P is rotate by +2
void chi2_step(keccak_state state, int show_details);

// Chi variant 3: Post-rotate output row by +1
// Apply standard chi, then rotate output by +1
void chi3_step(keccak_state state, int show_details);

#endif // CHI_H
