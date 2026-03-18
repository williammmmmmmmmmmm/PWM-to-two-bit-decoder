# PWM-to-two-bit-decoder
use an attiny85 set at 8MHz as an PWM decoder to decode the duty cycle as a two bit output.
This code is to decode the duty cycle by percentage,
the code has preset 0-25% to 00, 25-50% to 10, 50-75% to 10, 75-100% to 11
this project was originaly made to control two leds with a single pwm.
## Wiring
| Arduino Pin | Connection        |
|-------------|-------------------|
| Pin PB2       | PWM Input         |
| Pin PB3       | Bit 0 Output      |
| Pin PB4       | Bit 1 Output      |
| Pin PB0       | Power indicator     |
