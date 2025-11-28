# Quick Compile and Run Scripts

This directory contains easy-to-use scripts that compile and run all C programs with a single click.

## 📁 Available Scripts

### Windows Users
- **`compile_and_run.bat`** - Double-click to compile and run all programs

### Linux/Mac Users
- **`compile_and_run.sh`** - Run in terminal: `./compile_and_run.sh`

## 🚀 What These Scripts Do

Both scripts will:
1. ✅ Check if GCC compiler is installed
2. ✅ Compile `example.c` (basic usage demonstration)
3. ✅ Run `example.exe` with 4 different test messages
4. ✅ Compile `test_collision.c` (collision detection test)
5. ✅ Run `test_collision.exe` (200,000 trials)
6. ✅ Display results and summary

**No makefiles, no manual compilation - just double-click and run!**

## 📝 Usage

### Windows
```batch
# Option 1: Double-click
compile_and_run.bat

# Option 2: Command line
cd keccak_variant_core
.\compile_and_run.bat
```

### Linux/Mac
```bash
# Make executable (first time only)
chmod +x compile_and_run.sh

# Run the script
./compile_and_run.sh
```

## 🎯 What Programs Are Compiled

### 1. example.exe / example
- **Purpose**: Demonstrates basic library usage
- **Tests**: 
  - Basic Keccak-f variant transformation
  - Different seed values produce different outputs
  - Determinism verification
  - Chaining multiple permutations
- **Runtime**: ~1 second

### 2. test_collision.exe / test_collision
- **Purpose**: Tests for hash collisions
- **Tests**: 200,000 random inputs
- **Runtime**: ~30-60 seconds
- **Expected**: Should find some collisions (due to simplified implementation)

## 📊 Example Output

```
========================================================================
  KECCAK VARIANT CORE - COMPILE AND RUN ALL PROGRAMS
========================================================================

[INFO] GCC compiler found!

------------------------------------------------------------------------
 [1/2] Compiling example.c...
------------------------------------------------------------------------
[SUCCESS] example.exe compiled successfully!

Running example.exe with test messages...
========================================================================

--- Test 1: Default Message ---
... (example output) ...

--- Test 2: Custom Message "Hello World" ---
... (example output) ...

------------------------------------------------------------------------
 [2/2] Compiling test_collision.c...
------------------------------------------------------------------------
[SUCCESS] test_collision.exe compiled successfully!

Running test_collision.exe...
========================================================================
... (collision test results) ...

========================================================================
  COMPILATION AND EXECUTION COMPLETE
========================================================================

[✓] All programs compiled successfully
[✓] All tests executed
```

## 🔧 Requirements

### Windows
- **GCC Compiler**: MinGW, MinGW-w64, or similar
- **bcrypt Library**: Usually included with Windows SDK

### Linux/Mac
- **GCC Compiler**: `sudo apt install gcc` (Ubuntu/Debian) or `sudo yum install gcc` (RedHat/CentOS)
- **bcrypt Library**: Usually available by default

## 🛠️ Troubleshooting

### "GCC compiler not found"
**Windows**: Install MinGW from https://www.mingw-w64.org/
**Linux**: Run `sudo apt install build-essential`
**Mac**: Install Xcode Command Line Tools: `xcode-select --install`

### "Permission denied" (Linux/Mac)
```bash
chmod +x compile_and_run.sh
```

### Compilation fails
Check that all source files are present:
- keccak_f_variant.c/h
- seed_generator.c/h
- theta.c/h
- rho_pi.c/h
- chi.c/h
- iota.c/h
- variant_wrappers.c/h
- keccak_types.c/h
- randomization.c/h

## 🎓 After Running

The scripts create two executables that you can run independently:

### Windows
```batch
# Run with custom message
example.exe "Your Message Here"

# Run collision test
test_collision.exe
```

### Linux/Mac
```bash
# Run with custom message
./example "Your Message Here"

# Run collision test
./test_collision
```

## 📂 Files Generated

After running the scripts:
- `example.exe` or `example` - Compiled example program
- `test_collision.exe` or `test_collision` - Compiled collision test

## 🔄 Comparison with Other Scripts

| Script | Purpose | Build Library? | Run Tests? |
|--------|---------|----------------|------------|
| `compile_and_run.bat/sh` | **Quick compile & run** | ❌ No | ✅ Yes |
| `build_only.bat/sh` | Build library only | ✅ Yes | ❌ No |
| `run_all.bat/sh` | Run existing executables | ❌ No | ✅ Yes |
| `test_custom.bat/sh` | Run with custom input | ❌ No | ✅ Yes |

**Use `compile_and_run` when you just want to see results immediately!**

## ⚡ Quick Start

**I just want to see it work:**
```
Windows: Double-click compile_and_run.bat
Linux:   ./compile_and_run.sh
```

That's it! Everything else is automatic.

## 📖 Related Documentation

- `README.md` - Main library documentation
- `QUICK_START.md` - Getting started guide
- `FILE_LIST.md` - Complete file listing
- `SCRIPTS_README.md` - All available scripts

---

**Need help?** Check the main README.md or see the parent directory for more examples.
