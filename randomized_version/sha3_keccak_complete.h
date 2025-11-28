#ifndef SHA3_KECCAK_COMPLETE_H
#define SHA3_KECCAK_COMPLETE_H

#include <stdint.h>
#include <stddef.h>

// Main SHA3-256 function
void sha3_256(const uint8_t* input, size_t input_len, uint8_t* output, int show_details);

// Wrapper functions for testing compatibility
void sha3_modify1(const uint8_t *input, size_t len, uint8_t *hash, int details);
void sha3_modify2(const uint8_t *input, size_t len, uint8_t *hash, int details);

// Demo function for standalone testing
void run_demo(void);

#endif // SHA3_KECCAK_COMPLETE_H
