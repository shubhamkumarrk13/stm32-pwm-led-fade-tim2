# Wiring / Connections

No external components are required.

This project uses the onboard LED on the STM32 NUCLEO-F446RE.

## Board

STM32 NUCLEO-F446RE

## Pin Usage

| Function | Pin | Description |
|----------|-----|-------------|
| PWM LED Output | PA5 | Onboard green LED |
| Timer Channel | TIM2_CH1 | PWM output channel |

## Connection

Only one USB cable is required.

1. Connect the NUCLEO-F446RE to the PC using USB.
2. Flash the firmware.
3. The onboard green LED should smoothly fade up and down.

## Notes

PA5 is configured as an alternate function pin.

For PWM output, PA5 is not used as a normal GPIO output.  
Instead, it is connected internally to TIM2 Channel 1 using Alternate Function 1.
