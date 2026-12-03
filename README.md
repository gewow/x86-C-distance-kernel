
# x86-64 vs C: Distance Kernel

**Name:** Melangelo P. Guanzon  
**Section:** S30C  
**Course:** LBYARCH

## Project Overview

This project calculates the Euclidean distance between two points using single-precision floating-point values. The formula is:

\[
Z[i] = \sqrt{(X2[i]-X1[i])^2 + (Y2[i]-Y1[i])^2}
\]

The project has two implementations that perform the same calculation:

- **C Kernel** (`dist_c` in `main.c`)
- **x86-64 Kernel** (`dist_asm` in `asmfunc.asm`), written in NASM using scalar SIMD floating-point instructions such as `movss`, `subss`, `mulss`, `addss`, and `sqrtss`.

In `main.c`, the input arrays X1, X2, Y1, and Y2 are filled with random values ranging from 0 to 1. Both kernels are then executed and timed to compare their performance. The program also checks whether the results from the x86-64 implementation match the C implementation for every element.

## Video

https://drive.google.com/file/d/1UWDgI3238ZVk-_wXiJPfOoskNqSAsivU/view?usp=sharing

## Execution Time

**Configuration:** Release build, x64, average of 30 runs.

| Input Size (n) | C Kernel | x86-64 Kernel |
|---|---:|---:|
| 2²⁰ (1,048,576) | 0.678 ms | 1.282 ms |
| 2²⁴ (16,777,216) | 13.475 ms | 19.838 ms |
| 2²⁹ (536,870,912) | 441.140 ms | 656.344 ms |

**Note on 2³⁰:** Running n = 2³⁰ requires approximately 24 GB of memory for the six arrays, which exceeds this laptop's available RAM. When I attempted to run it, the system started swapping data to disk. The C kernel took 2811 ms, while the x86-64 kernel did not finish. Because of this, 2²⁹ was used as the largest input size, as allowed by the specifications.

## Performance Analysis

### 1. The C implementation is faster in Release mode.

Based on the results, the C kernel performs better than the x86-64 kernel in all three test cases. This is because the MSVC compiler can automatically optimize and vectorize the C loop when building in Release mode. It uses packed SIMD instructions, such as `sqrtps`, which can process four or more floats at once. Meanwhile, the x86-64 implementation uses scalar instructions as required, meaning it processes one float at a time. Because of this, the assembly implementation needs more instructions to perform the same calculations.

### 2. The performance gap becomes smaller as the input size increases.

At 2²⁰, the C kernel is approximately 1.9 times faster than the x86-64 kernel. However, at 2²⁴ and 2²⁹, the difference decreases to around 1.5 times. This happens because larger arrays no longer fit in the CPU cache, causing both implementations to spend more time accessing data from RAM. While packed SIMD instructions can speed up the calculations, they cannot eliminate memory access delays. As a result, the performance advantage of the C implementation becomes smaller as the input size increases.

### 3. Execution time increases proportionally with the input size.

When the input size increases from 2²⁴ to 2²⁹, the amount of data increases by 32 times. Both implementations also become approximately 33 times slower. This shows that the execution time generally scales linearly with the number of elements being processed.

*For reference, in a Debug build using an input size of 2²⁰, the x86-64 kernel was actually faster than the C kernel, taking 1.27 ms compared to 4.93 ms. This is because Debug builds compile C code without the same optimizations enabled in Release mode.*

## Output and Correctness Check

For each test case, the program displays the first 10 results from both implementations and compares all n elements to check if their outputs match.

All three test cases successfully passed the correctness check and printed:

`x86-64 output is correct`

### n = 2²⁰

![n = 2^20](screenshots/n20.png)

### n = 2²⁴

![n = 2^24](screenshots/n24.png)

### n = 2²⁹

![n = 2^29](screenshots/n29.png)

## How to Build and Run

1. Open `x86-C-distance-kernel.slnx` in Visual Studio.
2. Make sure the platform is set to **x64**.
3. The `asmfunc.asm` file uses a Custom Build Step that runs `nasm -f win64 asmfunc.asm`.
4. Select **Release** configuration.
5. Press **Ctrl + F5** to build and run the program.
6. To test different input sizes, change the value of `n` at the beginning of `main()`.
