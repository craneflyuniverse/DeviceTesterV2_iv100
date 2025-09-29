
#include <rtthread.h>
#include "rtdevice.h"
#include "board.h"
#include "string.h"
#include <at.h>

#define PIN_RELAY1 GET_PIN(E,7) // 38
#define PIN_RELAY2 GET_PIN(E,8) // 39
#define PIN_RELAY3 GET_PIN(E,9) // 40


int x_api_relay_init(void)
{
    rt_pin_mode(PIN_RELAY1, PIN_MODE_OUTPUT);
    rt_pin_mode(PIN_RELAY2, PIN_MODE_OUTPUT);
    rt_pin_mode(PIN_RELAY3, PIN_MODE_OUTPUT);

    rt_pin_write(PIN_RELAY1, PIN_LOW);
    rt_pin_write(PIN_RELAY2, PIN_LOW);
    rt_pin_write(PIN_RELAY3, PIN_LOW);

    return RT_EOK;
}

INIT_COMPONENT_EXPORT(x_api_relay_init);

/*==================== AT CMDS =======================*/

static at_result_t at_relay_setup(const char *args)
{
    int value;
    int pin_i;

    if (at_req_parse_args(args, "=%d,%d", &pin_i, &value) > 0) {
        rt_base_t pin;
        switch (pin_i) {
            case 1:
                pin = PIN_RELAY1;
                break;
            case 2:
                pin = PIN_RELAY2;
                break;
            case 3:
                pin = PIN_RELAY3;
                break;
        }

        if (pin) {
            rt_pin_write(pin, value==1? PIN_HIGH : PIN_LOW);
            return AT_RESULT_OK;
        }
    }

    return AT_RESULT_PARSE_FAILE;
}

/* 导出到 at 命令列表 */
AT_CMD_EXPORT("AT+RELAY", "=<pin>,<value>", NULL, NULL, at_relay_setup, NULL);
