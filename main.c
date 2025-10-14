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

// ------------------------------------------------------
// Recursive function: sum of series 1 + 2 + … + k
// ------------------------------------------------------
int series_sum(int k)
{
    // Declare dummy volatile variables to occupy stack
    volatile int a, b, c, d, e, f, g, h, i, j;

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
    int k = 10;

    result = series_sum(k);

    // Stop here → inspect SP in CCS Registers view
    while (1);

    return 0;
}
