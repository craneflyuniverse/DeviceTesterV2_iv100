#include <rtthread.h>
#include "rtdevice.h"
#include "board.h"
#include "string.h"
#include <at.h>

static struct rt_semaphore pinread_sem;     /* 用于接收消息的信号量 */
static rt_thread_t thread;                  /* CAN 接收处理线程 */

#define PIN_IN1 GET_PIN(A,5)
#define PIN_IN2 GET_PIN(A,6)

enum PININ {
    PININ1,
    PININ2,
    PININ_MAX,
};

static int pins[PININ_MAX] = {PIN_HIGH, PIN_HIGH};

/* 接收数据回调函数 */
static rt_err_t gpio_inc(void *args)
{
    /* CAN 接收到数据后产生中断，调用此回调函数，然后发送接收信号量 */
    rt_sem_release(&pinread_sem);

    return RT_EOK;
}

static void dump_pins() {
    pins[PININ1] = rt_pin_read(PIN_IN1);
    pins[PININ2] = rt_pin_read(PIN_IN2);

    at_server_printfln("+PINREAD:%d,%d", pins[PININ1], pins[PININ2]);
}

static void pinread_thread(void *parameter)
{
    rt_thread_mdelay(10);
    /* 绑定中断, 上下降沿模式 */
    rt_pin_attach_irq(PIN_IN1, PIN_IRQ_MODE_RISING_FALLING, gpio_inc, RT_NULL);
    rt_pin_attach_irq(PIN_IN2, PIN_IRQ_MODE_RISING_FALLING, gpio_inc, RT_NULL);
    /* 使能中断 */
    rt_pin_irq_enable(PIN_IN1, PIN_IRQ_ENABLE);
    rt_pin_irq_enable(PIN_IN2, PIN_IRQ_ENABLE);

    while (1)
    {
        /* 阻塞等待接收信号量 */
        rt_sem_take(&pinread_sem, RT_WAITING_FOREVER);

        dump_pins();
        at_server_print_result(AT_RESULT_OK);
    }
}

int x_api_pinread_init() {
    /* 输入模式 */
    rt_pin_mode(PIN_IN1, PIN_MODE_INPUT);
    /* 输入模式 */
    rt_pin_mode(PIN_IN2, PIN_MODE_INPUT);

    /* 初始化 CAN 接收信号量 */
    rt_sem_init(&pinread_sem, "pinread_sem", 0, RT_IPC_FLAG_PRIO);

    /* 创建数据接收线程 */
    if (rt_thread_find("pinread") == RT_NULL) {
        thread = rt_thread_create("pinread", pinread_thread, RT_NULL, 1024, 25, 10);
        if (thread != RT_NULL) {
            rt_thread_startup(thread);
        } else {
            rt_kprintf("[BDG] create pinread thread failed!\n");
        }
    }

    return RT_EOK;
}

INIT_COMPONENT_EXPORT(x_api_pinread_init);

/*==================== AT CMDS =======================*/

static at_result_t at_pinread_exec(void)
{
    dump_pins();
    return AT_RESULT_OK;
}

/* 导出到 at 命令列表 */
AT_CMD_EXPORT("AT+PINREAD", "=<pin>", NULL, NULL, NULL, at_pinread_exec);
