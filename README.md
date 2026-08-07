# x86-64 Dot Product using Scalar SIMD

**Submitted by:** Justin John Abraham F. Sy  
**Section:** LBYARCH - S25E

## Project Description

This project compares the execution time and output of C and NASM x86-64 implementations of the single-precision floating-point dot product. The assembly kernel uses XMM registers and scalar SIMD floating-point instructions, including `MOVSS`, `MULSS`, and `ADDSS`.

---

## Dot Product Formula

$$
sdot = \sum_{i=1}^{n} a_i b_i
     = a_1b_1 + a_2b_2 + \cdots + a_nb_n
$$

---

## Files

- `main.c`
- `dotproduct.c`
- `dotproduct.asm`

---

## Test Sizes

- `2²⁰`
- `2²⁴`
- `2²⁸`

The original largest test size of `2³⁰` was reduced to `2²⁸` because the machine only has 8 GB of RAM. Two `float` vectors with `2³⁰` elements would already require 8 GiB of memory, not including the memory used by Windows, Visual Studio, and other running programs.

Each result is based on the average of 20 kernel executions.

---

## Performance Results

### Debug x64

| Vector Size | Average C Time (ms) | Average ASM Time (ms) |
|-------------|--------------------:|-----------------------:|
| `2²⁰` | 3.931495 | 1.661835 |
| `2²⁴` | 59.814845 | 27.105740 |
| `2²⁸` | 942.715260 | 423.433275 |

### Release x64

| Vector Size | Average C Time (ms) | Average ASM Time (ms) |
|-------------|--------------------:|-----------------------:|
| `2²⁰` | 1.642640 | 1.677165 |
| `2²⁴` | 25.109370 | 26.438115 |
| `2²⁸` | 403.035590 | 423.826570 |

---

## Performance Analysis

In Debug mode, the assembly version was faster for all three vector sizes. This is consistent with the C code having limited compiler optimization in Debug mode.

In Release mode, the C version became slightly faster than the assembly version. This was likely caused by the compiler optimizing the C loop, while the NASM code remained the same in both configurations.

For the `2²⁸` test, both versions returned `16777216.000000`. This happens because a single-precision `float` has limited precision. As the accumulated sum becomes larger, some smaller products no longer affect its stored value. Both versions produced the same single-precision result, so the assembly output matched the C reference.

---

## Correctness Check

The assembly output was compared with the C output for every vector size. All tests passed the correctness check.

---

## Program Output

Each screenshot shows the C result, assembly result, correctness check, and average execution time.

### Debug Mode Output

![Debug Mode Output](screenshots/debug_output.png)

### Release Mode Output

![Release Mode Output](screenshots/release_output.png)

---

## Demonstration Video

[Watch the demonstration video](https://youtu.be/XdduNpPLAJU)