#include <rtthread.h>
#include "rtdevice.h"
#include "board.h"
#include "string.h"
#include <at.h>

#define PIN_PW GET_PIN(A,2)

int x_api_pw_init() {
    /* 输入模式 */
    rt_pin_mode(PIN_PW, PIN_MODE_OUTPUT);
    rt_pin_write(PIN_PW, PIN_LOW);

    return RT_EOK;
}

INIT_COMPONENT_EXPORT(x_api_pw_init);

/*==================== AT CMDS =======================*/

static at_result_t at_pw_setup(const char *args)
{
    int value;
    if (at_req_parse_args(args, "=%d", &value) > 0) {

        rt_pin_write(PIN_PW, value==1? PIN_HIGH : PIN_LOW);
        return AT_RESULT_OK;
    }

    return AT_RESULT_PARSE_FAILE;
}

static at_result_t at_pw_query(void)
{
    return AT_RESULT_OK;
}

/* 导出到 at 命令列表 */
AT_CMD_EXPORT("AT+PW", "=<value>", NULL, at_pw_query, at_pw_setup, NULL);
