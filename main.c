/**
 * ESL Lab, IIT Dharwad – Lab 10 Assignment
 * Author(s):
 *   1) Pranav Deshpande (EE25DP004)
 *   2) Sujit Nayak (EE25MR009)
 *
 * Objective:
 *   Implement a recursive function series_sum(int k) = 1 + 2 + 3 + … + k.
 *   Declare N dummy volatile variables to observe stack growth.
 *   Run on Tiva C board and watch SP (R13) in CCS debugger.
 */

#include <stdint.h>

volatile int funCallCount = 0;

// ------------------------------------------------------
// Recursive function: sum of series 1 + 2 + … + k
// ------------------------------------------------------
// Recursive function with dummy operations
int series_sum(int k)
{
    funCallCount++;
    // 10 dummy volatile variables
    volatile int a=1, b=2, c=3, d=4, e=5, f=6, g=7, h=8, i=9, j=10;

    // Dummy operations to prevent optimization
    a += b; b += c; c += d; d += e; e += f;
    f += g; g += h; h += i; i += j; j += a;

    a = a +b; b = b +c; c = c + d; d = d + e;
    e = e + f; f = f + g; g = g + h; h = h + i; i = i + j; j = j + a;

    // Prevent unused variable warning
    volatile int sum_dummy = a + b + c + d + e + f + g + h + i + j;

    if (k == 0)
        return 0;
    else
        return k + series_sum(k - 1);
}


// ------------------------------------------------------
// Main
// ------------------------------------------------------
int main(void)
{
    volatile int result;

    // Change 'k' to test different recursion depths
    int k = 20;

    result = series_sum(k);

    // Stop here → inspect SP in CCS Registers view
    while (1);

    return 0;
}
