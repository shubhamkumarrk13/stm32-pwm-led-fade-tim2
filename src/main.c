#include <stdint.h>

// ═════════════════════════════════════════
// REGISTER ADDRESSES
// ═════════════════════════════════════════

// RCC
#define RCC_AHB1ENR     (*(volatile uint32_t *)0x40023830)
#define RCC_APB1ENR     (*(volatile uint32_t *)0x40023840)

// GPIOA
#define GPIOA_MODER     (*(volatile uint32_t *)0x40020000)
#define GPIOA_AFRL      (*(volatile uint32_t *)0x40020020)

// TIM2 (Full set including PWM registers)
#define TIM2_CR1        (*(volatile uint32_t *)0x40000000)
#define TIM2_CCMR1      (*(volatile uint32_t *)0x40000018)
#define TIM2_CCER       (*(volatile uint32_t *)0x40000020)
#define TIM2_PSC        (*(volatile uint32_t *)0x40000028)
#define TIM2_ARR        (*(volatile uint32_t *)0x4000002C)
#define TIM2_CCR1       (*(volatile uint32_t *)0x40000034)

// ═════════════════════════════════════════
// FUNCTIONS
// ═════════════════════════════════════════

void delay_ms(uint32_t ms) {
    volatile uint32_t count = ms * 4000;
    while (count--);
}

void system_init(void) {
    // ─── Enable Clocks ───
    RCC_AHB1ENR |= (1 << 0);      // GPIOA
    RCC_APB1ENR |= (1 << 0);      // TIM2

    // ─── Configure PA5 as Alternate Function ───
    // For PWM, pin must be AF mode, not regular output
    GPIOA_MODER &= ~(3 << 10);
    GPIOA_MODER |=  (2 << 10);    // PA5 = AF mode (10)

    // ─── Select AF1 for PA5 (TIM2 Channel 1) ───
    GPIOA_AFRL &= ~(0xF << 20);
    GPIOA_AFRL |=  (1 << 20);     // AF1 for PA5 (TIM2_CH1)

    // ─── Configure TIM2 for PWM ───

    // Prescaler: slow down to 1 MHz
    // 16 MHz / (15 + 1) = 1 MHz
    TIM2_PSC = 15;

    // Auto-reload: 1000 counts at 1 MHz = 1 ms period = 1 kHz PWM
    TIM2_ARR = 999;

    // ─── Configure Channel 1 as PWM Mode 1 ───
    // CCMR1 bits 6:4 = OC1M
    // 110 = PWM Mode 1
    TIM2_CCMR1 &= ~(7 << 4);
    TIM2_CCMR1 |=  (6 << 4);

    // Enable output preload
    TIM2_CCMR1 |= (1 << 3);       // OC1PE = 1

    // ─── Enable Channel 1 Output ───
    TIM2_CCER |= (1 << 0);        // CC1E = 1

    // ─── Set initial duty cycle to 0, LED off ───
    TIM2_CCR1 = 0;

    // ─── Enable Counter ───
    TIM2_CR1 |= (1 << 0);         // CEN = 1
}

// ═════════════════════════════════════════
// MAIN PROGRAM
// ═════════════════════════════════════════

int main(void) {
    system_init();

    while (1) {
        // Fade UP: dim to bright
        for (uint32_t brightness = 0; brightness <= 999; brightness++) {
            TIM2_CCR1 = brightness;
            delay_ms(2);
        }

        // Fade DOWN: bright to dim
        for (uint32_t brightness = 999; brightness > 0; brightness--) {
            TIM2_CCR1 = brightness;
            delay_ms(2);
        }
    }
}
