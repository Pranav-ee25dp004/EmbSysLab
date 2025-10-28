/**
 * ESL Lab, IIT Dharwad – Lab 8 Assignment
 * Author(s):
 *   1) Pranav Deshpande (EE25DP004)
 *   2) Sujit Nayak (EE25MR009)
 *
 * Objective:
 *   To generate a PWM signal using one of the Tiva TM4C123GH6PM General-Purpose Timers (not SysTick).
 */

/**
 * PWM Signal Generation using General-Purpose Timer (GPTM)
 * Modified Version - With Added Comments
 */

#include <stdint.h>
#include <stdlib.h>
#include "tm4c123gh6pm.h"

#define CORE_CLK        16000000UL     // System clock: 16 MHz internal oscillator
#define PWM_TARGET_HZ   50000UL        // Desired PWM frequency: 50 kHz

// Timer load value calculated to achieve target PWM frequency
#define LOAD_VALUE      ((CORE_CLK / PWM_TARGET_HZ) - 1)
#define PERIOD_VALUE    (LOAD_VALUE + 1)

// Pushbutton definitions on Port F
#define BUTTON_DEC      (1 << 4)       // PF4 - decrement duty
#define BUTTON_INC      (1 << 0)       // PF0 - increment duty

// Global variable to track duty cycle percentage
static volatile uint32_t pwm_duty = 50;

/**
 * Delay_ms()
 * Simple delay loop for debouncing and visible effect.
 */
void Delay_ms(volatile uint32_t time_ms) {
    volatile uint32_t i;
    while (time_ms--) {
        for (i = 0; i < 2666; i++) {
            __asm(" nop");  // No Operatoin delay
        }
    }
}

/**
 * System_PWM_Init()
 * Configures:
 * - Port B pin PB6 as Timer0 PWM output (T0CCP0)
 * - Port F pins PF0 & PF4 as inputs for pushbuttons
 * - Timer0 in PWM mode using Match register
 */
void System_PWM_Init(void)
{
    /* Enable clock to Port B for PWM output */
    SYSCTL_RCGCGPIO_R |= (1 << 1);
    while(!(SYSCTL_PRGPIO_R & (1 << 1)));

    // Configure PB6 (T0CCP0 alternate function)
    GPIO_PORTB_AFSEL_R |= (1 << 6);
    GPIO_PORTB_DEN_R   |= (1 << 6);
    GPIO_PORTB_PCTL_R   = (GPIO_PORTB_PCTL_R & ~(0xF << 24)) | (0x7 << 24);
    GPIO_PORTB_DIR_R   |= (1 << 6);

    /* Enable clock to Port F for buttons */
    SYSCTL_RCGCGPIO_R |= (1 << 5);
    while(!(SYSCTL_PRGPIO_R & (1 << 5)));

    GPIO_PORTF_LOCK_R = 0x4C4F434B;    // Unlock PF0
    GPIO_PORTF_CR_R  |= BUTTON_INC;    // Allow configuration changes

    GPIO_PORTF_DIR_R &= ~(BUTTON_DEC | BUTTON_INC); // Input
    GPIO_PORTF_DEN_R |=  (BUTTON_DEC | BUTTON_INC); // Digital enable
    GPIO_PORTF_PUR_R |=  (BUTTON_DEC | BUTTON_INC); // Enable internal pull-ups

    /* Enable Timer 0 module */
    SYSCTL_RCGCTIMER_R |= (1 << 0);
    while(!(SYSCTL_PRTIMER_R & (1 << 0)));

    TIMER0_CTL_R  &= ~(1 << 0);        // Disable Timer A during config
    TIMER0_CFG_R   = 0x4;              // Configure for 16-bit timer mode (A only)

    /*
     * Timer A Mode:
     * - PWM mode using match register
     * - Count down mode
     */
    TIMER0_TAMR_R  = (1 << 3) | 0x2;   // TACMR (bit3)=1 (PWM), TAMR (bits 1:0)=10 (periodic)

    TIMER0_CTL_R  |= (1 << 6);         // Invert PWM output polarity for correct duty output

    TIMER0_TAILR_R = LOAD_VALUE;       // Set PWM period
    TIMER0_TAMATCHR_R = (PERIOD_VALUE / 2); // Start at 50% duty

    TIMER0_CTL_R  |= (1 << 0);         // Enable Timer A
}

/**
 * PWM_UpdateDuty(duty_val)
 * Changes PWM duty cycle dynamically by adjusting match register value.
 * duty_val is input duty cycle percentage (0–100%).
 */
void PWM_UpdateDuty(uint32_t duty_val) {
    if (duty_val > 100) duty_val = 100; // Limit at 100%
    pwm_duty = duty_val;

    // Compute PWM HIGH duration
    uint32_t high_time = (PERIOD_VALUE * duty_val) / 100;
    uint32_t match_val = (PERIOD_VALUE - 1) - high_time;

    // Update Timer A match register (controls duty)
    TIMER0_TAMATCHR_R = match_val;
}

/**
 * main()
 * Monitors button input:
 *  - PF4 decreases duty cycle by 5%
 *  - PF0 increases duty cycle by 5%
 * Debounce delay included after each press.
 */
int main(void)
{
    System_PWM_Init();
    PWM_UpdateDuty(50); // Start at 50% duty cycle

    while(1)
    {
        /* Check decrease button (PF4 pressed) */
        if ((GPIO_PORTF_DATA_R & BUTTON_DEC) == 0) {
            if (pwm_duty >= 5) PWM_UpdateDuty(pwm_duty - 5);
            Delay_ms(200); // debounce
            while((GPIO_PORTF_DATA_R & BUTTON_DEC) == 0);
            Delay_ms(20);
        }

        /* Check increase button (PF0 pressed) */
        if ((GPIO_PORTF_DATA_R & BUTTON_INC) == 0) {
            if (pwm_duty <= 95) PWM_UpdateDuty(pwm_duty + 5);
            Delay_ms(200); // debounce
            while((GPIO_PORTF_DATA_R & BUTTON_INC) == 0);
            Delay_ms(20);
        }
    }
}
