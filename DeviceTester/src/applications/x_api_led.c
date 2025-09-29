
#include <rtthread.h>
#include "rtdevice.h"
#include "board.h"
#include "x_led.h"

void x_api_led_set(int argc, char *argv[])
{
    int8_t on = 0;

    if (2 == argc) {
        if (!rt_strncmp("CLOSE", argv[1], 5)) {
            x_led_close();
        }
		return;
    } else if (3 != argc) {
        rt_kprintf("ERR\n");
		return;
    }

    if (!rt_strncmp("1", argv[2], 1)) {
        on = 1;
    }

    if (!rt_strncmp("R", argv[1], 1)) {
        rt_pin_write(PIN_LED_R, on==1? PIN_LOW : PIN_HIGH);
    } else if (!rt_strncmp("G", argv[1], 1)) {
        rt_pin_write(PIN_LED_G, on==1? PIN_LOW : PIN_HIGH);
    }
}

MSH_CMD_EXPORT_ALIAS(x_api_led_set, LED, "led set")