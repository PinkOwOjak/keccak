# Web Visualizer for Keccak-f Variant - Required Files & Architecture

## Overview
This document outlines all files needed to create a comprehensive web-based visualizer for the key-dependent Keccak-f variant, showing bit shuffling, round scheduling, and variant selection in real-time.

---

## Essential Core Files (C Backend)

### 1. Core Algorithm Files
These implement the actual Keccak-f variant logic:

```
✓ keccak_f_variant.c/h       - Main permutation with variant selection
✓ seed_generator.c/h          - SHA-256 seed generation from key
✓ theta.c/h                   - Theta step (4 variants: θ0, θ1, θ2, θ3)
✓ rho_pi.c/h                  - Rho-Pi step (4 variants: ρπ0, ρπ1, ρπ2, ρπ3)
✓ chi.c/h                     - Chi step (4 variants: χ0, χ1, χ2, χ3)
✓ iota.c/h                    - Iota step (4 variants: ι0, ι1, ι2, ι3)
✓ variant_wrappers.c/h        - Function pointer arrays for variants
✓ keccak_types.c/h            - Type definitions (StepType enum, etc.)
✓ randomization.c/h           - PRNG for variant/order selection
```

**Purpose for Visualizer:**
- Show actual bit transformations at each step
- Display which variant is selected
- Visualize state changes in real-time

### 2. Sponge Construction Files (Optional - if including absorption)
```
✓ sha3_variant.c/h            - Complete sponge with rate/capacity
```

**Purpose for Visualizer:**
- Show rate/capacity separation
- Visualize absorption of message blocks
- Display XOR operations on rate portion

---

## Visualization-Specific Components Needed

### 3. Backend Architecture

#### Option A: Python + Flask (Recommended)
```
app.py                         - Flask web server
keccak_backend.py             - Python wrapper for C functions (ctypes/cffi)
requirements.txt              - Flask, flask-cors, numpy, etc.
```

#### Option B: JavaScript-Only (Fully Client-Side)
```
keccak_variant.js             - Port C code to JavaScript
visualizer.js                 - Visualization logic
worker.js                     - Web Worker for heavy computation
```

---

## What to Visualize - Component Breakdown

### 4. Key Visualization Components

#### A. **Seed & PRNG Visualization**
**Files Needed:**
- `seed_generator.c/h` - SHA-256 from input string
- `randomization.c` - Splitmix64 PRNG initialization

**What to Show:**
```
Input: "MySecretKey"
    ↓
SHA-256 Seed: [32 bytes in hex]
    ↓
PRNG State:
  - s0 = 0x243F6A88... (low 128 bits ⊕ π constant)
  - s1 = 0x13198A2E... (high 128 bits ⊕ e constant)
    ↓
PRNG Outputs (24 rounds × 2 calls = 48 values):
  - Round 0: rv_order=0x... (→ order), rv_vars=0x... (→ variants)
  - Round 1: rv_order=0x..., rv_vars=0x...
  ...
```

#### B. **Round Schedule Visualization**
**Files Needed:**
- `keccak_f_variant.c` - `perm4_from_uint()` function
- `keccak_f_variant.c` - `pick_variants()` function

**What to Show:**
```
╔═══════════════════════════════════════════════════════════╗
║ ROUND 0 SCHEDULE                                          ║
╠═══════════════════════════════════════════════════════════╣
║ PRNG Output: 0xABCD1234567890EF                          ║
║   └─> Order Index: 17 (mod 24)                           ║
║        Lehmer Decode: [2, 1, 3, 0]                       ║
║        Step Order: χ → ρπ → ι → θ                        ║
║                                                            ║
║ PRNG Output: 0x9876543210FEDCBA                          ║
║   └─> Variant Bits: 0b10011101                           ║
║        θ variant:  bits[1:0] = 0b01 → θ₁                 ║
║        ρπ variant: bits[3:2] = 0b11 → ρπ₃                ║
║        χ variant:  bits[5:4] = 0b10 → χ₂                 ║
║        ι variant:  bits[7:6] = 0b10 → ι₂                 ║
╚═══════════════════════════════════════════════════════════╝
```

#### C. **State Transformation Visualization**
**Files Needed:**
- `theta.c/h` - All 4 variants
- `rho_pi.c/h` - All 4 variants
- `chi.c/h` - All 4 variants
- `iota.c/h` - All 4 variants

**What to Show:**
```
5×5 State Grid (25 lanes × 64 bits each):

Initial State:
┌────────┬────────┬────────┬────────┬────────┐
│ Lane 0 │ Lane 1 │ Lane 2 │ Lane 3 │ Lane 4 │
├────────┼────────┼────────┼────────┼────────┤
│ Lane 5 │ Lane 6 │ Lane 7 │ Lane 8 │ Lane 9 │
├────────┼────────┼────────┼────────┼────────┤
│ Lane10 │ Lane11 │ Lane12 │ Lane13 │ Lane14 │
├────────┼────────┼────────┼────────┼────────┤
│ Lane15 │ Lane16 │ Lane17 │ Lane18 │ Lane19 │
├────────┼────────┼────────┼────────┼────────┤
│ Lane20 │ Lane21 │ Lane22 │ Lane23 │ Lane24 │
└────────┴────────┴────────┴────────┴────────┘

After θ₁: [show changed lanes highlighted]
After ρπ₃: [show bit rotations and permutations]
After χ₂: [show nonlinear mixing]
After ι₂: [show XOR with round constant]
```

#### D. **Bit-Level Transformations**
**What to Show for Each Step:**

**Theta (θ) Step:**
```
Column Parity:
  C[x] = A[x,0] ⊕ A[x,1] ⊕ A[x,2] ⊕ A[x,3] ⊕ A[x,4]

Column Mixing:
  D[x] = C[x-1] ⊕ ROL(C[x+1], 1)

Update:
  A[x,y] = A[x,y] ⊕ D[x]

Variants:
  θ₀: Standard order
  θ₁: Different mixing pattern
  θ₂: Alternative parity computation
  θ₃: Modified diffusion
```

**Rho-Pi (ρπ) Step:**
```
Rotation Offsets (standard):
  [0, 1, 62, 28, 27, 36, 44, 6, 55, 20, 3, 10, 43, 25, 
   39, 41, 45, 15, 21, 8, 18, 2, 61, 56, 14]

Lane Permutation:
  A'[y, 2x+3y] = ROL(A[x,y], offset[x,y])

Variants:
  ρπ₀: Standard offsets
  ρπ₁: Modified rotation amounts
  ρπ₂: Different permutation pattern
  ρπ₃: Alternative rotation schedule
```

**Chi (χ) Step:**
```
Nonlinear Mixing:
  A'[x,y] = A[x,y] ⊕ ((¬A[x+1,y]) ∧ A[x+2,y])

Variants:
  χ₀: Standard AND-NOT
  χ₁: Different Boolean function
  χ₂: Alternative mixing
  χ₃: Modified nonlinearity
```

**Iota (ι) Step:**
```
Round Constant XOR:
  A[0,0] = A[0,0] ⊕ RC[round]

RC[0..23] = [0x0000000000000001, 0x0000000000008082, ...]

Variants:
  ι₀: Standard RC
  ι₁: Modified constants
  ι₂: Alternative XOR pattern
  ι₃: Different constant schedule
```

---

## File List Summary for Visualizer

### Minimum Essential Files (Core Computation)
```
1.  keccak_f_variant.c/h      ★ REQUIRED - Main algorithm
2.  seed_generator.c/h         ★ REQUIRED - Key → Seed
3.  theta.c/h                  ★ REQUIRED - θ step variants
4.  rho_pi.c/h                 ★ REQUIRED - ρπ step variants
5.  chi.c/h                    ★ REQUIRED - χ step variants
6.  iota.c/h                   ★ REQUIRED - ι step variants
7.  variant_wrappers.c/h       ★ REQUIRED - Function tables
8.  keccak_types.c/h           ★ REQUIRED - Types
9.  randomization.c/h          ★ REQUIRED - PRNG
```
**Total: 9 modules (18 files)**

### Optional (For Complete Sponge Visualization)
```
10. sha3_variant.c/h           ○ OPTIONAL - Rate/capacity, padding
```

### Existing Web Infrastructure
```
11. app.py                     - Flask server (already exists)
12. templates/                 - HTML templates
13. static/                    - CSS, JavaScript, images
```

---

## Visualization Features to Implement

### 1. **Input Panel**
```html
<input type="text" id="seed" placeholder="Enter seed/key">
<input type="text" id="message" placeholder="Enter message (optional)">
<button onclick="visualize()">Generate Visualization</button>

Options:
☑ Show bit-level details
☑ Animate transformations
☑ Step-by-step mode
☑ Show PRNG state evolution
```

### 2. **Seed & PRNG Section**
- SHA-256 seed display (hex)
- PRNG state initialization (s0, s1)
- All 48 PRNG outputs (24 rounds × 2)
- Lehmer code decoding for order
- Bit extraction for variants

### 3. **Round Schedule Table**
```
Round | Order Permutation | Variants [θ,ρπ,χ,ι] | PRNG Values
------|-------------------|---------------------|-------------
  0   | χ → ρπ → ι → θ   | [1, 3, 2, 2]       | 0xABCD..., 0x1234...
  1   | θ → χ → ι → ρπ   | [0, 2, 1, 3]       | 0x9876..., 0xFEDC...
 ...
 23   | ρπ → θ → χ → ι   | [2, 0, 3, 1]       | 0x5555..., 0xAAAA...
```

### 4. **State Visualization**
- 5×5 grid of 64-bit lanes
- Color-coded changes after each step
- Bit-level view (expandable)
- Hex/Binary/Decimal display modes
- Animation between states

### 5. **Step-by-Step View**
For each round:
```
Round 0, Step 1: θ₁
  Before: [State A]
  Operation: θ₁(A)
  Changes: Lanes [2, 5, 7, 11, 18] modified
  After: [State A']
  
Round 0, Step 2: ρπ₃
  Before: [State A']
  Operation: ρπ₃(A')
  Changes: All lanes rotated/permuted
  After: [State A'']
  
... (continue for all 4 steps in round)
```

### 6. **Comparison Mode**
```
Side-by-side comparison:
┌─────────────────┬─────────────────┐
│   Seed: "Key1"  │   Seed: "Key2"  │
├─────────────────┼─────────────────┤
│ Round 0: θ→ρπ→χ→ι │ Round 0: ι→χ→θ→ρπ │
│ Variants: [1,2,0,3] │ Variants: [3,1,2,0] │
│ ...               │ ...               │
└─────────────────┴─────────────────┘
```

---

## Implementation Approaches

### Approach 1: C Backend + Python Flask + JavaScript Frontend
**Pros:** Fast, accurate, uses existing C code
**Cons:** Requires compilation, more complex deployment

```
Flow:
User Input (Browser)
    ↓
JavaScript (AJAX)
    ↓
Flask Server (app.py)
    ↓
Python Wrapper (ctypes)
    ↓
C Functions (keccak_f_variant.c, etc.)
    ↓
Results JSON
    ↓
JavaScript Visualization
    ↓
Display in Browser
```

### Approach 2: Pure JavaScript Port
**Pros:** No backend needed, easy deployment
**Cons:** Need to port C code, potential performance issues

```
Flow:
User Input (Browser)
    ↓
JavaScript Implementation
    ↓
All computation in browser
    ↓
Direct visualization
```

### Approach 3: WebAssembly (Recommended for Performance)
**Pros:** Native speed, portable, secure
**Cons:** Requires compilation to WASM

```
Flow:
C Code
    ↓
Emscripten (compile to WASM)
    ↓
JavaScript Glue Code
    ↓
Browser execution
    ↓
Visualization
```

---

## Step-by-Step Implementation Plan

### Phase 1: Core Visualization (Minimal)
```
Files Needed:
✓ keccak_f_variant.c/h
✓ seed_generator.c/h
✓ All step files (theta, rho_pi, chi, iota)
✓ Supporting files (types, wrappers, randomization)

What to Show:
- Input seed
- Generated schedule for 24 rounds
- Final state after all rounds
```

### Phase 2: Enhanced Visualization
```
Add:
- State grid (5×5) visualization
- Step-by-step mode
- Highlighting of changes
- Animation between states
```

### Phase 3: Interactive Features
```
Add:
- Pause/resume animation
- Speed control
- Step forward/backward
- Compare different seeds
- Export trace as JSON
```

### Phase 4: Educational Features
```
Add:
- Explanations of each step
- Variant differences
- PRNG algorithm explanation
- Configuration space statistics
```

---

## Recommended Technology Stack

### Backend
```
Python 3.9+
Flask 2.0+
ctypes or cffi (for C binding)
NumPy (for matrix operations)
```

### Frontend
```
HTML5
CSS3 (with animations)
JavaScript ES6+
Libraries:
  - D3.js or Vis.js (for visualizations)
  - Bootstrap or Tailwind (for UI)
  - MathJax (for formulas)
```

### Build Tools
```
Webpack or Vite (bundling)
Babel (transpilation)
ESLint (code quality)
```

---

## File Dependencies Chart

```
Visualization Core Dependencies:

seed_generator.c/h
    ↓
randomization.c/h
    ↓
keccak_f_variant.c/h
    ├→ theta.c/h (4 variants)
    ├→ rho_pi.c/h (4 variants)
    ├→ chi.c/h (4 variants)
    ├→ iota.c/h (4 variants)
    ├→ variant_wrappers.c/h
    └→ keccak_types.c/h

Optional:
sha3_variant.c/h (for full sponge)
```

---

## Data Structures to Expose to Frontend

### 1. Seed Information
```json
{
  "input_string": "MySecretKey",
  "sha256_seed": "abc123...",
  "prng_s0": "0x243F6A88...",
  "prng_s1": "0x13198A2E..."
}
```

### 2. Round Schedule
```json
{
  "rounds": [
    {
      "round_number": 0,
      "prng_order": "0xABCD1234...",
      "prng_vars": "0x9876543210...",
      "order_index": 17,
      "step_order": ["chi", "rhopi", "iota", "theta"],
      "variants": {
        "theta": 1,
        "rhopi": 3,
        "chi": 2,
        "iota": 2
      }
    },
    ...
  ]
}
```

### 3. State Evolution
```json
{
  "round": 0,
  "steps": [
    {
      "step_name": "theta",
      "variant": 1,
      "state_before": [[...], [...], ...],  // 5×5 array
      "state_after": [[...], [...], ...],
      "changes": [2, 5, 7, 11, 18]  // indices of changed lanes
    },
    ...
  ]
}
```

---

## Quick Start Guide

### Minimum Files to Start
```
Required (9 modules):
1. keccak_f_variant.c/h
2. seed_generator.c/h
3. theta.c/h
4. rho_pi.c/h
5. chi.c/h
6. iota.c/h
7. variant_wrappers.c/h
8. keccak_types.c/h
9. randomization.c/h

Plus:
- app.py (Flask server)
- index.html (frontend)
- visualizer.js (JavaScript)
```

### First Visualization to Build
```
Show:
1. Input: Seed string
2. Output: 24-round schedule table
3. For each round:
   - Step order (4 steps)
   - Variant indices [θ, ρπ, χ, ι]
   - PRNG values that generated them
```

This gives immediate insight into how the seed
determines the entire permutation structure!

---

## Conclusion

**All 18 core files (9 modules) are needed** to accurately visualize the key-dependent Keccak-f variant. Each component plays a crucial role:

- **seed_generator**: Shows how key becomes deterministic seed
- **randomization**: Visualizes PRNG state evolution
- **keccak_f_variant**: Orchestrates the entire visualization
- **Step files**: Show actual bit transformations
- **Wrappers/types**: Enable dynamic variant selection

The visualizer should focus on making the **seed → schedule → transformation** pipeline transparent and interactive.

Would you like me to create a starter template or help implement any specific component?
