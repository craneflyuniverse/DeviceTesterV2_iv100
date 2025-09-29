/*
 * Copyright (c) 2006-2022, RT-Thread Development Team
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Change Logs:
 * Date           Author       Notes
 * 2022-12-21     RT-Thread    first version
 */

#include <rtthread.h>

#define DBG_TAG "main"
#define DBG_LVL DBG_LOG
#include <rtdbg.h>

#include "x_wtd.h"
#include "x_led.h"
#include <at.h>

int main(void)
{
    int count = 1;
    x_wtd_init();
    x_led_init();
    x_led_red();

    at_server_printfln("+READY");
    at_server_print_result(AT_RESULT_OK);

    while (count++)
    {
        // LOG_D("Hello %d", count);
        rt_thread_mdelay(1000);
        x_wtd_feed();
        // x_led_toggle();
    }

    return RT_EOK;
}
