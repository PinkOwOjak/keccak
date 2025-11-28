/*
 * Test program to verify deterministic behavior
 * Shows that same input always produces same hash
 */

#include <stdio.h>
#include <string.h>
#include "sha3_keccak_complete.h"

int main() {
    printf("========================================================\n");
    printf("CONSISTENCY TEST: Verifying Deterministic Behavior\n");
    printf("========================================================\n\n");
    
    const char* test_message = "Hello World";
    uint8_t hash1[32], hash2[32], hash3[32];
    
    printf("Testing with input: \"%s\"\n\n", test_message);
    
    // Run 1
    printf("--- RUN 1 ---\n");
    sha3_256((const uint8_t*)test_message, strlen(test_message), hash1, 0);
    printf("Hash 1: ");
    for (int i = 0; i < 32; i++) {
        printf("%02x", hash1[i]);
    }
    printf("\n\n");
    
    // Run 2
    printf("--- RUN 2 ---\n");
    sha3_256((const uint8_t*)test_message, strlen(test_message), hash2, 0);
    printf("Hash 2: ");
    for (int i = 0; i < 32; i++) {
        printf("%02x", hash2[i]);
    }
    printf("\n\n");
    
    // Run 3
    printf("--- RUN 3 ---\n");
    sha3_256((const uint8_t*)test_message, strlen(test_message), hash3, 0);
    printf("Hash 3: ");
    for (int i = 0; i < 32; i++) {
        printf("%02x", hash3[i]);
    }
    printf("\n\n");
    
    // Verify consistency
    printf("========================================================\n");
    printf("VERIFICATION:\n");
    printf("========================================================\n");
    
    int consistent = 1;
    for (int i = 0; i < 32; i++) {
        if (hash1[i] != hash2[i] || hash2[i] != hash3[i]) {
            consistent = 0;
            break;
        }
    }
    
    if (consistent) {
        printf("✓ SUCCESS: All three hashes are IDENTICAL\n");
        printf("✓ Same input produces same output (Deterministic)\n");
    } else {
        printf("✗ FAILURE: Hashes differ (Non-deterministic)\n");
    }
    
    printf("\n========================================================\n");
    printf("WHY IS IT DETERMINISTIC?\n");
    printf("========================================================\n");
    printf("1. SHA-256 seed generation is deterministic\n");
    printf("   Same input → Same 32-byte seed\n\n");
    printf("2. Step sequence generation uses fixed algorithm (LCG)\n");
    printf("   Same seed → Same step sequence every time\n\n");
    printf("3. Keccak-f permutation is deterministic\n");
    printf("   Same sequence + same input → Same output\n\n");
    
    // Now test with detailed output to show the seed
    printf("========================================================\n");
    printf("DETAILED RUN (showing seed and sequence):\n");
    printf("========================================================\n\n");
    uint8_t hash_detailed[32];
    sha3_256((const uint8_t*)test_message, strlen(test_message), hash_detailed, 1);
    
    return 0;
}
