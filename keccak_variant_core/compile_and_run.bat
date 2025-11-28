@echo off
REM ============================================================================
REM  Compile and Run All C Programs - Windows Batch Script
REM  Location: keccak_variant_core/
REM  Usage: Double-click this file or run: compile_and_run.bat
REM ============================================================================

echo.
echo ========================================================================
echo   KECCAK VARIANT CORE - COMPILE AND RUN ALL PROGRAMS
echo ========================================================================
echo.

REM Set colors for better visibility (if supported)
color 0A

REM Check if GCC is available
where gcc >nul 2>&1
if %ERRORLEVEL% NEQ 0 (
    echo [ERROR] GCC compiler not found! Please install MinGW or similar.
    echo.
    pause
    exit /b 1
)

echo [INFO] GCC compiler found!
echo.

REM ============================================================================
REM  PROGRAM 1: EXAMPLE.C - Basic Usage Example
REM ============================================================================

echo ------------------------------------------------------------------------
echo  [1/2] Compiling example.c...
echo ------------------------------------------------------------------------

gcc -O2 -Wall -o example.exe example.c ^
    keccak_f_variant.c seed_generator.c theta.c rho_pi.c chi.c iota.c ^
    variant_wrappers.c keccak_types.c randomization.c -lbcrypt

if %ERRORLEVEL% NEQ 0 (
    echo [ERROR] Failed to compile example.c
    echo.
    pause
    exit /b 1
)

echo [SUCCESS] example.exe compiled successfully!
echo.

echo Running example.exe with test messages...
echo ========================================================================
echo.

echo --- Test 1: Default Message ---
example.exe
echo.

echo --- Test 2: Custom Message "Hello World" ---
example.exe "Hello World"
echo.

echo --- Test 3: Custom Message "Keccak Variant Test" ---
example.exe "Keccak Variant Test"
echo.

echo --- Test 4: Short Message "Test" ---
example.exe "Test"
echo.

REM ============================================================================
REM  PROGRAM 2: TEST_COLLISION.C - Collision Test
REM ============================================================================

echo ------------------------------------------------------------------------
echo  [2/2] Compiling test_collision.c...
echo ------------------------------------------------------------------------

gcc -O2 -Wall -o test_collision.exe test_collision.c ^
    keccak_f_variant.c seed_generator.c theta.c rho_pi.c chi.c iota.c ^
    variant_wrappers.c keccak_types.c randomization.c -lbcrypt

if %ERRORLEVEL% NEQ 0 (
    echo [ERROR] Failed to compile test_collision.c
    echo.
    pause
    exit /b 1
)

echo [SUCCESS] test_collision.exe compiled successfully!
echo.

echo Running test_collision.exe...
echo ========================================================================
echo.

test_collision.exe

echo.

REM ============================================================================
REM  SUMMARY
REM ============================================================================

echo ========================================================================
echo   COMPILATION AND EXECUTION COMPLETE
echo ========================================================================
echo.
echo [✓] All programs compiled successfully
echo [✓] All tests executed
echo.
echo Generated executables:
echo   - example.exe
echo   - test_collision.exe
echo.
echo You can run them individually:
echo   example.exe "Your Message Here"
echo   test_collision.exe
echo.

pause
