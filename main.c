/**
 * ESL Lab, IIT Dharwad – Lab 11 Assignment
 * Author(s):
 *   1) Pranav Deshpande (EE25DP004)
 *   2) Sujit Nayak (EE25MR009)
 *
 * Objective:
 *   Configure UART communication on the Tiva TM4C123 microcontroller.
 *   Transmit data bytes (0x55 and 0xAA) at 9600 baud, 8N1.
 *   Verify using serial terminal.
 */

#include <stdint.h>
#include "tm4c123gh6pm.h"
#include "uart_ee627.h"

void LED_setup(void)
{
    SYSCTL_RCGCGPIO_R |= 0x20;          // Enable clock to Port F
    while((SYSCTL_PRGPIO_R & 0x20)==0); // Wait for activation

    // Unlock PF0 (NMI pin)
    GPIO_PORTF_LOCK_R = 0x4C4F434B;
    GPIO_PORTF_CR_R  |= 0x1F;

    GPIO_PORTF_DIR_R |= 0x02;   // PF1 (Red LED) output
    GPIO_PORTF_DEN_R |= 0x02;   // Enable digital function
}

int main(void)
{
    UART_setup();
    LED_setup();

    volatile int i;

    while(1)
    {
        GPIO_PORTF_DATA_R ^= 0x02; // Toggle LED

        UART_send('A');
        for(i=0;i<200000;i++);

        UART_send('B');
        for(i=0;i<200000;i++);
    }
}
