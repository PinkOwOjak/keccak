/*
 * Seed Generator Module
 * Uses SHA-256 to generate deterministic seeds from input
 */

#ifndef SEED_GENERATOR_H
#define SEED_GENERATOR_H

#include <stdint.h>
#include <stddef.h>

// Generate 32-byte SHA-256 hash from input data
void sha256_hash(const uint8_t* data, size_t len, uint8_t hash[32]);

#endif // SEED_GENERATOR_H
