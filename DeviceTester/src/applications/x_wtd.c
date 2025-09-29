#include "board.h"
#include "rtdevice.h"

#define PIN_WDI GET_PIN(C,1)

void x_wtd_feed() {
    rt_pin_write(PIN_WDI, !rt_pin_read(PIN_WDI));
}

void x_wtd_init() {
    rt_pin_mode(PIN_WDI, PIN_MODE_OUTPUT);
}
