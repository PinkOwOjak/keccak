#!/bin/bash
# ============================================================================
#  Compile and Run All C Programs - Linux/Unix Bash Script
#  Location: keccak_variant_core/
#  Usage: chmod +x compile_and_run.sh && ./compile_and_run.sh
# ============================================================================

# Colors for better output
RED='\033[0;31m'
GREEN='\033[0;32m'
YELLOW='\033[1;33m'
BLUE='\033[0;34m'
NC='\033[0m' # No Color

echo ""
echo "========================================================================"
echo "  KECCAK VARIANT CORE - COMPILE AND RUN ALL PROGRAMS"
echo "========================================================================"
echo ""

# Check if GCC is available
if ! command -v gcc &> /dev/null; then
    echo -e "${RED}[ERROR]${NC} GCC compiler not found! Please install gcc."
    echo ""
    exit 1
fi

echo -e "${GREEN}[INFO]${NC} GCC compiler found!"
echo ""

# ============================================================================
#  PROGRAM 1: EXAMPLE.C - Basic Usage Example
# ============================================================================

echo "------------------------------------------------------------------------"
echo -e " ${BLUE}[1/2]${NC} Compiling example.c..."
echo "------------------------------------------------------------------------"

gcc -O2 -Wall -o example example.c \
    keccak_f_variant.c seed_generator.c theta.c rho_pi.c chi.c iota.c \
    variant_wrappers.c keccak_types.c randomization.c -lbcrypt

if [ $? -ne 0 ]; then
    echo -e "${RED}[ERROR]${NC} Failed to compile example.c"
    echo ""
    exit 1
fi

echo -e "${GREEN}[SUCCESS]${NC} example compiled successfully!"
echo ""

echo "Running example with test messages..."
echo "========================================================================"
echo ""

echo "--- Test 1: Default Message ---"
./example
echo ""

echo "--- Test 2: Custom Message \"Hello World\" ---"
./example "Hello World"
echo ""

echo "--- Test 3: Custom Message \"Keccak Variant Test\" ---"
./example "Keccak Variant Test"
echo ""

echo "--- Test 4: Short Message \"Test\" ---"
./example "Test"
echo ""

# ============================================================================
#  PROGRAM 2: TEST_COLLISION.C - Collision Test
# ============================================================================

echo "------------------------------------------------------------------------"
echo -e " ${BLUE}[2/2]${NC} Compiling test_collision.c..."
echo "------------------------------------------------------------------------"

gcc -O2 -Wall -o test_collision test_collision.c \
    keccak_f_variant.c seed_generator.c theta.c rho_pi.c chi.c iota.c \
    variant_wrappers.c keccak_types.c randomization.c -lbcrypt

if [ $? -ne 0 ]; then
    echo -e "${RED}[ERROR]${NC} Failed to compile test_collision.c"
    echo ""
    exit 1
fi

echo -e "${GREEN}[SUCCESS]${NC} test_collision compiled successfully!"
echo ""

echo "Running test_collision..."
echo "========================================================================"
echo ""

./test_collision

echo ""

# ============================================================================
#  SUMMARY
# ============================================================================

echo "========================================================================"
echo "  COMPILATION AND EXECUTION COMPLETE"
echo "========================================================================"
echo ""
echo -e "${GREEN}[✓]${NC} All programs compiled successfully"
echo -e "${GREEN}[✓]${NC} All tests executed"
echo ""
echo "Generated executables:"
echo "  - example"
echo "  - test_collision"
echo ""
echo "You can run them individually:"
echo "  ./example \"Your Message Here\""
echo "  ./test_collision"
echo ""
