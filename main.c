/**
 * ESL Lab, IIT Dharwad - Lab 9 Assignment
 * Author(s): 1) Pranav Deshpande (EE25DP004), 2) Sujit Nayak (EE25MR009)
 * Problem:
 *   - Floating point addition without FPU.
 */

#include <stdint.h>

#ifdef __GNUC__
  #include <stdio.h>
  #include <inttypes.h>
  #define PRINTF_SUPPORTED 1
  #define UINT32_HEX_FMT "0x%08" PRIx32
#elif defined(__TI_ARM__)
  // TI ARM Compiler (Code Composer Studio)
  #include <stdio.h>
  #define PRINTF_SUPPORTED 0
  #define UINT32_HEX_FMT "0x%08X"
#else
  // No standard I/O available (bare-metal mode)
  #define PRINTF_SUPPORTED 0
#endif

struct
{
    uint32_t u;  // 32-bit IEEE format computed by fadd
    float f;     // reference result computed by C
} buf[0x100];
int idx;

uint32_t fadd(uint32_t a, uint32_t b);

void fadd_test(float a, float b)
{
    union
    {
        uint32_t u;
        float f;
    } A, B, C;

    float c;

    A.f = a;
    B.f = b;

    C.u = fadd(A.u, B.u);
    c = a + b;

    if (idx < 0x100)
    {
        buf[idx].u = C.u;
        buf[idx].f = c;
        idx++;
    }

#if PRINTF_SUPPORTED
    printf("Test %d:\n", idx);
    printf("  Input A = %f (" UINT32_HEX_FMT ")\n", a, A.u);
    printf("  Input B = %f (" UINT32_HEX_FMT ")\n", b, B.u);
    printf("  fadd()  = %f (" UINT32_HEX_FMT ")\n", *(float *)&C.u, C.u);
    printf("  C ref   = %f (" UINT32_HEX_FMT ")\n", c, *(uint32_t *)&c);
    printf("  Error   = %e\n\n", c - (*(float *)&C.u));
#endif
}

int main(void)
{
    fadd_test(100.0f, 0.25f);
    fadd_test(1.5f, 1.5f);
    fadd_test(2.75f, 1.5f);
    fadd_test(1024.0f, 1.0f);
    fadd_test(1.0f, 0.125f);
    fadd_test(65536.0f, 256.0f);

#if PRINTF_SUPPORTED
    return 0;
#else
    while (1);  // Keep MCU alive
#endif
}

// ---------------- fadd implementation ----------------
uint32_t fadd(uint32_t a, uint32_t b)
{
    uint32_t sign_a = (a >> 31) & 0x1;
    uint32_t exp_a  = (a >> 23) & 0xFF;
    uint32_t mntsa_a = (a & 0x7FFFFF) | 0x800000;

    uint32_t sign_b = (b >> 31) & 0x1;
    uint32_t exp_b  = (b >> 23) & 0xFF;
    uint32_t mntsa_b = (b & 0x7FFFFF) | 0x800000;

    uint32_t sign_r, exp_r, mntsa_r;

    // Align exponents
    if (exp_a > exp_b)
    {
        uint32_t diff = exp_a - exp_b;
        mntsa_b >>= diff;
        exp_r = exp_a;
    }
    else
    {
        uint32_t diff = exp_b - exp_a;
        mntsa_a >>= diff;
        exp_r = exp_b;
    }

    // Add or subtract mantissas
    if (sign_a == sign_b)
    {
        sign_r = sign_a;
        mntsa_r = mntsa_a + mntsa_b;

        // Normalize if carry out
        if (mntsa_r & 0x1000000)
        {
            mntsa_r >>= 1;
            exp_r += 1;
        }
    }
    else
    {
        // Different signs → subtraction
        if (mntsa_a > mntsa_b)
        {
            sign_r = sign_a;
            mntsa_r = mntsa_a - mntsa_b;
        }
        else
        {
            sign_r = sign_b;
            mntsa_r = mntsa_b - mntsa_a;
        }

        // Normalize after subtraction
        while ((mntsa_r & 0x800000) == 0 && exp_r > 0)
        {
            mntsa_r <<= 1;
            exp_r -= 1;
        }
    }

    // Handle overflow/underflow
    if (exp_r >= 255)
    {
        return (sign_r << 31) | (0xFF << 23); // infinity
    }
    if (exp_r == 0)
    {
        return (sign_r << 31); // zero
    }

    // Pack final result
    uint32_t res = (sign_r << 31) | (exp_r << 23) | (mntsa_r & 0x7FFFFF);
    return res;
}

