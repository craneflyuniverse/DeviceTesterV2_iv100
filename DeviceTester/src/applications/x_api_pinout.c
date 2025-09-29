
#include <rtthread.h>
#include "rtdevice.h"
#include "board.h"
#include "string.h"
#include <at.h>


#define PIN_OUT1 GET_PIN(A,7)
#define PIN_OUT2 GET_PIN(C,4)
#define PIN_OUT3 GET_PIN(C,5)


int x_api_pinout_init(void)
{
    rt_pin_mode(PIN_OUT1, PIN_MODE_OUTPUT);
    rt_pin_mode(PIN_OUT2, PIN_MODE_OUTPUT);
    rt_pin_mode(PIN_OUT3, PIN_MODE_OUTPUT);

    return RT_EOK;
}

INIT_COMPONENT_EXPORT(x_api_pinout_init);

/*==================== AT CMDS =======================*/

static at_result_t at_pinout_setup(const char *args)
{
    int value;
    int pin_i;

    if (at_req_parse_args(args, "=%d,%d", &pin_i, &value) > 0) {
        rt_base_t pin;
        switch (pin_i) {
            case 1:
                pin = PIN_OUT1;
                break;
            case 2:
                pin = PIN_OUT2;
                break;
            case 3:
                pin = PIN_OUT3;
                break;
        }

        if (pin) {
            rt_pin_write(pin, value==1? PIN_HIGH : PIN_LOW);
            return AT_RESULT_OK;
        }
    }

    return AT_RESULT_PARSE_FAILE;
}

static at_result_t at_pinout_exec(void)
{
    int pins[8] = {0};

    pins[0] = rt_pin_read(PIN_OUT1);
    pins[1] = rt_pin_read(PIN_OUT2);
    pins[2] = rt_pin_read(PIN_OUT3);

    at_server_printfln("+PINOUT:%d,%d,%d", pins[0], pins[1], pins[2]);

    return AT_RESULT_OK;
}

/* 导出到 at 命令列表 */
AT_CMD_EXPORT("AT+PINOUT", "=<pin>,<value>", NULL, NULL, at_pinout_setup, at_pinout_exec);
