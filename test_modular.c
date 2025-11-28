/*
 * Test program for modular SHA3-256 Keccak implementation
 * Tests consistency and avalanche effect
 */

#include <stdio.h>
#include <string.h>
#include <stdint.h>
#include "sha3_keccak_modular.h"

// Compare two hashes and count bit differences
int count_bit_differences(const uint8_t* hash1, const uint8_t* hash2, size_t len) {
    int diff_count = 0;
    for (size_t i = 0; i < len; i++) {
        uint8_t xor_val = hash1[i] ^ hash2[i];
        // Count set bits
        while (xor_val) {
            diff_count += xor_val & 1;
            xor_val >>= 1;
        }
    }
    return diff_count;
}

void test_consistency() {
    printf("╔════════════════════════════════════════════════════════════╗\n");
    printf("║              DETERMINISM TEST                              ║\n");
    printf("╚════════════════════════════════════════════════════════════╝\n\n");
    
    const char* test_input = "Modular Implementation Test";
    uint8_t hash1[32], hash2[32], hash3[32];
    
    printf("Testing input: \"%s\"\n\n", test_input);
    
    sha3_256((uint8_t*)test_input, strlen(test_input), hash1, 0);
    sha3_256((uint8_t*)test_input, strlen(test_input), hash2, 0);
    sha3_256((uint8_t*)test_input, strlen(test_input), hash3, 0);
    
    printf("Hash 1: ");
    for (int i = 0; i < 32; i++) printf("%02x", hash1[i]);
    printf("\n");
    
    printf("Hash 2: ");
    for (int i = 0; i < 32; i++) printf("%02x", hash2[i]);
    printf("\n");
    
    printf("Hash 3: ");
    for (int i = 0; i < 32; i++) printf("%02x", hash3[i]);
    printf("\n\n");
    
    if (memcmp(hash1, hash2, 32) == 0 && memcmp(hash2, hash3, 32) == 0) {
        printf("✓ PASS: All hashes are identical (deterministic)\n\n");
    } else {
        printf("✗ FAIL: Hashes differ (non-deterministic)\n\n");
    }
}

void test_avalanche() {
    printf("╔════════════════════════════════════════════════════════════╗\n");
    printf("║              AVALANCHE EFFECT TEST                         ║\n");
    printf("╚════════════════════════════════════════════════════════════╝\n\n");
    
    struct {
        const char* input1;
        const char* input2;
    } test_pairs[] = {
        {"pranto", "pranti"},
        {"modular", "Modular"},
        {"test123", "test124"},
        {"a", "b"},
        {"hello", "hells"}
    };
    
    int num_tests = sizeof(test_pairs) / sizeof(test_pairs[0]);
    
    printf("Testing similar inputs for bit differences:\n\n");
    
    for (int i = 0; i < num_tests; i++) {
        uint8_t hash1[32], hash2[32];
        
        sha3_256((uint8_t*)test_pairs[i].input1, strlen(test_pairs[i].input1), hash1, 0);
        sha3_256((uint8_t*)test_pairs[i].input2, strlen(test_pairs[i].input2), hash2, 0);
        
        int bit_diff = count_bit_differences(hash1, hash2, 32);
        float percentage = (bit_diff * 100.0) / 256.0;
        
        printf("Test %d: \"%s\" vs \"%s\"\n", i + 1, test_pairs[i].input1, test_pairs[i].input2);
        printf("  Hash 1: ");
        for (int j = 0; j < 16; j++) printf("%02x", hash1[j]);
        printf("...\n");
        printf("  Hash 2: ");
        for (int j = 0; j < 16; j++) printf("%02x", hash2[j]);
        printf("...\n");
        printf("  Bit differences: %d / 256 (%.2f%%)\n", bit_diff, percentage);
        
        if (percentage >= 40.0 && percentage <= 60.0) {
            printf("  ✓ STRONG avalanche effect\n\n");
        } else if (percentage >= 30.0 && percentage <= 70.0) {
            printf("  ✓ GOOD avalanche effect\n\n");
        } else {
            printf("  ⚠ WEAK avalanche effect\n\n");
        }
    }
}

int main() {
    printf("\n");
    printf("╔════════════════════════════════════════════════════════════╗\n");
    printf("║   SHA3-256 KECCAK - MODULAR IMPLEMENTATION TESTS           ║\n");
    printf("╚════════════════════════════════════════════════════════════╝\n\n");
    
    test_consistency();
    test_avalanche();
    
    printf("╔════════════════════════════════════════════════════════════╗\n");
    printf("║              ALL TESTS COMPLETED                           ║\n");
    printf("╚════════════════════════════════════════════════════════════╝\n\n");
    
    return 0;
}
