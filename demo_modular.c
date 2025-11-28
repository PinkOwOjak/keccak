/*
 * Demo program for modular SHA3-256 Keccak implementation
 * Demonstrates the usage of the modularized code
 */

#include <stdio.h>
#include <string.h>
#include "sha3_keccak_modular.h"

int main() {
    printf("╔════════════════════════════════════════════════════════════╗\n");
    printf("║   SHA3-256 KECCAK - MODULAR IMPLEMENTATION DEMO            ║\n");
    printf("╚════════════════════════════════════════════════════════════╝\n\n");
    
    printf("Code Organization:\n");
    printf("==================\n");
    printf("✓ keccak_types.c/h     - Common types and constants\n");
    printf("✓ seed_generator.c/h   - SHA-256 seed generation\n");
    printf("✓ randomization.c/h    - Step sequence randomization\n");
    printf("✓ theta.c/h            - Theta transformation\n");
    printf("✓ rho_pi.c/h           - Rho-Pi transformation\n");
    printf("✓ chi.c/h              - Chi transformation\n");
    printf("✓ iota.c/h             - Iota transformation\n");
    printf("✓ sha3_keccak_modular.c/h - Main integration\n\n");
    
    // Run the demo
    run_demo();
    
    return 0;
}
