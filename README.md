# x86-64 vs C: Distance Kernel

**Name:** [Your name] · **Section:** [Section] · LBYARCH

Computes the Euclidean distance between point pairs, in single-precision float:

Z[i] = sqrt((X2[i] − X1[i])² + (Y2[i] − Y1[i])²)

Two kernels do the same work:
- **C kernel** (`dist_c` in `main.c`)
- **x86-64 kernel** (`dist_asm` in `asmfunc.asm`), written in NASM with scalar SIMD floating-point instructions (`movss`, `subss`, `mulss`, `addss`, `sqrtss`)

`main.c` fills X1, X2, Y1 and Y2 with random values from 0 to 1, runs both kernels, times them, and checks that every x86-64 result matches the C result.

## Video
[Link to video]

## Execution time (Release build, x64, average of 30 runs)

| n | C kernel | x86-64 kernel |
|---|---|---|
| 2²⁰ (1,048,576) | 0.678 ms | 1.282 ms |
| 2²⁴ (16,777,216) | 13.475 ms | 19.838 ms |
| 2²⁹ (536,870,912) | 441.140 ms | 656.344 ms |

**Note on 2³⁰:** n = 2³⁰ needs about 24 GB for the six arrays, which is more than this laptop's RAM. The run started swapping to disk (the C kernel took 2811 ms and the x86-64 kernel did not finish), so 2²⁹ is the largest size used, as the spec allows.

## Analysis

**C is faster in Release mode.** With optimizations on, the MSVC compiler auto-vectorizes the C loop: it uses packed SIMD instructions (such as `sqrtps`) that process 4 or more floats per instruction. The x86-64 kernel uses scalar instructions as required, which process one float at a time, so it runs more instructions for the same work.

**The gap shrinks as n grows.** At 2²⁰, C is about 1.9× faster. At 2²⁴ and 2²⁹, it is only about 1.5× faster. The larger arrays (hundreds of MB to GB) do not fit in the CPU cache, so both kernels spend more time waiting on RAM. Packed SIMD speeds up the math but not memory, so its advantage gets smaller.

**Time scales with n.** Going from 2²⁴ to 2²⁹ (32× more data) makes both kernels about 33× slower, which shows the work grows linearly with n.

*(For reference: in a Debug build at 2²⁰, the x86-64 kernel was faster, 1.27 ms vs 4.93 ms, because Debug compiles C without optimizations.)*

## Output and correctness check

Each run prints the first 10 results of both kernels and compares all n values. All runs print "x86-64 output is correct".

**n = 2²⁰**
![n = 2^20](screenshots/n20.png)

**n = 2²⁴**
![n = 2^24](screenshots/n24.png)

**n = 2²⁹**
![n = 2^29](screenshots/n29.png)

## How to build and run
1. Open `x86-C-distance-kernel.slnx` in Visual Studio (x64).
2. `asmfunc.asm` builds with a Custom Build step: `nasm -f win64 asmfunc.asm`.
3. Select **Release** and press Ctrl+F5. Change `n` at the top of `main()` to test other sizes.
