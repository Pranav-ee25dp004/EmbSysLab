/**
 * ESL Lab, IIT Dharwad – Lab 11 Assignment
 * Author(s):
 *   1) Pranav Deshpande (EE25DP004)
 *   2) Sujit Nayak (EE25MR009)
 *
 * Objective:
 *   Configure UART communication on the Tiva TM4C123 microcontroller.
 *   Transmit data bytes (0x55 and 0xAA) at 9600 baud, 8 data bits, no parity, 1 stop bit.
 *   Observe and verify the transmitted waveform timings using an oscilloscope.
 *
 * Functions to implement:
 *   UART_setup() – Initializes UART0 pins and baud rate.
 *   UART_send(uint8_t data) – Sends one byte via UART0 TX line.
 */

#include "uart_ee627.h"
#include <stdint.h>
#include "tm4c123gh6pm.h"

void UART_setup(void)
{
    // Enable UART0 and GPIOA
    SYSCTL_RCGCUART_R |= (1<<0);
    SYSCTL_RCGCGPIO_R |= (1<<0);
    while((SYSCTL_PRGPIO_R & 0x01) == 0);

    // Configure PA0, PA1 for UART
    GPIO_PORTA_AFSEL_R |= 0x03;
    GPIO_PORTA_PCTL_R  &= ~0xFF;
    GPIO_PORTA_PCTL_R  |=  0x11;
    GPIO_PORTA_DEN_R   |= 0x03;

    UART0_CTL_R &= ~(1<<0);  // Disable UART

    //  Select PIOSC (16 MHz) as UART clock source
    UART0_CC_R = 0x0;

    // Baud Rate for 16 MHz clock, 9600 baud:
    // BRD = 16,000,000 / (16 * 9600) ≈ 104.166
    UART0_IBRD_R = 104;   // Integer part
    UART0_FBRD_R = 11;    // Fraction (0.166*64 = 10.6 ≈ 11)

    UART0_LCRH_R = (0x3 << 5);  // 8-bit, no parity, 1 stop, FIFO off

    UART0_CTL_R = (1<<0) | (1<<8) | (1<<9); // Enable UART, TX, RX
}



void UART_send(uint8_t data)
{
    while(UART0_FR_R & 0x20) {}; // Wait until TX FIFO not full
    UART0_DR_R = data;           // Transmit data
}
