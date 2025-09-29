
#include "board.h"
#include "rtdevice.h"

#include "x_led.h"

#define PIN_LED_R GET_PIN(C,9)
#define PIN_LED_G GET_PIN(C,8)

void x_led_both() {
    rt_pin_write(PIN_LED_R, PIN_LOW);
    rt_pin_write(PIN_LED_G, PIN_LOW);
}

void x_led_close() {
    rt_pin_write(PIN_LED_R, PIN_HIGH);
    rt_pin_write(PIN_LED_G, PIN_HIGH);
}

void x_led_red() {
    rt_pin_write(PIN_LED_R, PIN_LOW);
    rt_pin_write(PIN_LED_G, PIN_HIGH);
}

void x_led_toggle() {
    rt_pin_write(PIN_LED_R, !rt_pin_read(PIN_LED_R));
    rt_pin_write(PIN_LED_G, !rt_pin_read(PIN_LED_G));
}

void x_led_init() {
    rt_pin_mode(PIN_LED_R, PIN_MODE_OUTPUT);
    rt_pin_mode(PIN_LED_G, PIN_MODE_OUTPUT);

    rt_pin_write(PIN_LED_R, PIN_HIGH);
    rt_pin_write(PIN_LED_G, PIN_HIGH);
}
