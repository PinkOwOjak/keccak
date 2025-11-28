/*
 * Variant Wrappers - Adapters between step variants and function pointer tables
 * Converts between 2D state (keccak_state) and 1D array (uint64_t A[25])
 */

#ifndef VARIANT_WRAPPERS_H
#define VARIANT_WRAPPERS_H

#include <stdint.h>
#include "keccak_f_variant.h"

// Initialize the function pointer tables
void init_variant_tables(void);

#endif // VARIANT_WRAPPERS_H
