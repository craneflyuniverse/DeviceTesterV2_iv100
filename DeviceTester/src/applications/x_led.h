#ifndef X_LED_H
#define X_LED_H

#ifdef __cplusplus
extern "C" {
#endif

#include "board.h"

#define PIN_LED_R GET_PIN(C,9)
#define PIN_LED_G GET_PIN(C,8)

void x_led_both(void);
void x_led_close(void);
void x_led_red(void);
void x_led_toggle(void);
void x_led_init(void);

#ifdef __cplusplus
}
#endif

#endif
